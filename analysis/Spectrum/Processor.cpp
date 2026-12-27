#include "Parameters.h"
#include "Spectrum.h"
#include "dsp/JuceStereo.h"
#include "gui/EffectPresets.h"
#include "gui/ParameterPanel.h"
#include "utilities/SpscQueue.h"

namespace vstifx::spectrum {
namespace {

struct Packet {
    std::array<dsp::Stereo<float>, 256> frames{};
    double rate{48000};
};
using Queue = SpscQueue<Packet, 128>;

class Plot final : public juce::Component, private juce::Timer {
public:
    using Read = std::function<float(Index)>;
    Plot(Queue& data, std::atomic<bool>& active, Read read)
        : packets(data), capture(active), controls(std::move(read))
    {
        setTitle("Stereo frequency spectrum");
        capture.store(true, std::memory_order_relaxed);
        startTimerHz(30);
    }

    ~Plot() override { stopTimer(); capture.store(false, std::memory_order_relaxed); }

    void paint(juce::Graphics& g) override
    {
        const auto bounds = getLocalBounds().toFloat();
        g.setColour(colours.panel);
        g.fillRoundedRectangle(bounds, 6);
        const auto area = bounds.reduced(12, 8).withTrimmedTop(19).withTrimmedBottom(17);
        const auto highest = std::min(rate * 0.5, 20000.0);
        const auto topLevel = controls(top), height = controls(range);
        const auto xAt = [&](double hz) { return area.getX() + area.getWidth()
            * static_cast<float>(std::log(hz / 20) / std::log(highest / 20)); };
        const auto yAt = [&](double db) { return area.getY() + area.getHeight()
            * static_cast<float>(std::clamp((topLevel - db) / height, 0.0, 1.0)); };
        g.setFont(juce::FontOptions(11.0f));
        for (auto hz : {20, 50, 100, 200, 500, 1000, 2000, 5000, 10000, 20000}) {
            if (hz > highest)
                break;
            const auto x = xAt(hz);
            g.setColour(colours.grid);
            g.drawVerticalLine(static_cast<int>(x), area.getY(), area.getBottom());
            g.setColour(colours.text.withAlpha(0.7f));
            const auto label = hz < 1000 ? juce::String(hz) : juce::String(hz / 1000) + "k";
            g.drawText(label, juce::Rectangle<float>(x - 14, area.getBottom(), 28, 17), juce::Justification::centred);
        }
        for (int line = 0; line <= 3; ++line) {
            const auto db = topLevel - height * static_cast<float>(line) / 3;
            const auto y = yAt(db);
            g.setColour(colours.grid);
            g.drawHorizontalLine(static_cast<int>(y), area.getX(), area.getRight());
            g.setColour(colours.text.withAlpha(0.72f));
            g.drawText(juce::String(db, 0), juce::Rectangle<float>(area.getX() + 3, y - 14, 35, 14), juce::Justification::centredLeft);
        }
        const auto second = juce::Colour(0xffaeb9fc);
        const auto heading = bounds.reduced(12, 4).removeFromTop(20);
        g.setColour(colours.accent);
        g.drawText(channelMode == Channels::stereo ? "Left" : "Mid", heading, juce::Justification::centredLeft);
        if (channelMode != Channels::mid) {
            g.setColour(second);
            g.drawText(channelMode == Channels::stereo ? "Right" : "Side", heading.withTrimmedLeft(45), juce::Justification::centredLeft);
        }
        const auto count = channelMode == Channels::mid ? 1u : 2u;
        const auto pixels = std::max(2, static_cast<int>(area.getWidth()));
        for (std::size_t channel = 0; channel < count && currentSize >= 2; ++channel) {
            const auto colour = channel == 0 ? colours.accent : second;
            const auto trace = [&](const std::vector<double>& values, float opacity) {
                juce::Path path;
                for (int pixel = 0; pixel <= pixels; ++pixel) {
                    const auto hz = [&](double x) { return 20 * std::pow(highest / 20, x / pixels); };
                    const auto toBin = [&](double f) { return f * static_cast<double>(currentSize) / rate; };
                    const auto lower = std::min(values.size() - 1, static_cast<std::size_t>(std::max(1.0, std::ceil(toBin(hz(pixel - 0.5))))));
                    const auto upper = std::min(values.size() - 1, static_cast<std::size_t>(std::max(1.0, std::floor(toBin(hz(pixel + 0.5))))));
                    auto power = 0.0;
                    if (lower <= upper) {
                        for (auto bin = lower; bin <= upper; ++bin)
                            power = std::max(power, values[bin]);
                    } else {
                        const auto exact = toBin(hz(pixel));
                        const auto first = std::min(values.size() - 2, static_cast<std::size_t>(exact));
                        power = std::lerp(values[first], values[first + 1], std::clamp(exact - static_cast<double>(first), 0.0, 1.0));
                    }
                    const auto x = area.getX() + area.getWidth() * static_cast<float>(pixel) / static_cast<float>(pixels);
                    const auto y = yAt(10 * std::log10(std::max(1e-14, power)));
                    if (pixel == 0) path.startNewSubPath(x, y);
                    else path.lineTo(x, y);
                }
                g.setColour(colour.withAlpha(opacity));
                g.strokePath(path, juce::PathStrokeType(1.1f));
            };
            if (controls(hold) >= 0.5f)
                trace(held[channel], 0.35f);
            trace(averaged[channel], 0.9f);
        }
    }

private:
    void timerCallback() override
    {
        Packet packet;
        bool fresh = false, reset = false;
        while (packets.pop(packet)) {
            fresh = true;
            if (packet.rate != rate) {
                rate = packet.rate;
                fill = head = 0;
                reset = true;
            }
            for (const auto& frame : packet.frames) {
                ring[head] = frame;
                head = (head + 1) % ring.size();
            }
            fill = std::min(ring.size(), fill + packet.frames.size());
        }
        const auto requested = static_cast<std::size_t>(512) << static_cast<int>(controls(size));
        const auto mode = static_cast<Channels>(static_cast<int>(controls(channels)));
        const auto sizeChanged = requested != currentSize;
        if (sizeChanged) {
            currentSize = requested;
            analyzer.prepare(currentSize);
        }
        reset |= sizeChanged || mode != channelMode;
        if (reset) {
            channelMode = mode;
            for (std::size_t ch = 0; ch < averaged.size(); ++ch) {
                averaged[ch].assign(currentSize / 2 + 1, 0);
                held[ch] = averaged[ch];
                remaining[ch] = averaged[ch];
            }
        }
        const auto now = juce::Time::getMillisecondCounterHiRes();
        const auto elapsed = std::clamp((now - previous) * 0.001, 0.001, 0.2);
        previous = now;
        if ((fresh || reset) && fill >= currentSize) {
            analyzer.analyze(ring, head, channelMode);
            const auto change = reset ? 1.0 : -std::expm1(-elapsed * 1000 / std::max(1.0f, controls(smoothing)));
            const auto& power = analyzer.getPower();
            const auto decay = std::pow(10.0, -elapsed * 1.25);
            for (std::size_t ch = 0; ch < power.size(); ++ch)
                for (std::size_t bin = 0; bin < power[ch].size(); ++bin) {
                    auto& peak = held[ch][bin];
                    auto& time = remaining[ch][bin];
                    averaged[ch][bin] = std::lerp(averaged[ch][bin], power[ch][bin], change);
                    if (power[ch][bin] >= peak) {
                        peak = power[ch][bin];
                        time = 0.9;
                    } else if ((time -= elapsed) <= 0) {
                        peak = std::max(power[ch][bin], peak * decay);
                    }
                }
        }
        repaint();
    }

    Queue& packets;
    std::atomic<bool>& capture;
    Read controls;
    gui::Palette colours;
    Analyzer analyzer;
    std::array<dsp::Stereo<float>, 8192> ring{};
    std::array<std::vector<double>, 2> averaged, held, remaining;
    double rate{48000}, previous{};
    std::size_t head{}, fill{}, currentSize{};
    Channels channelMode{};
};

class Processor final : public EffectProcessor {
public:
    Processor()
        : EffectProcessor(BusesProperties().withInput("Input", juce::AudioChannelSet::stereo(), true)
                                           .withOutput("Output", juce::AudioChannelSet::stereo(), true),
                          "VSTi-FX Spectrum", "VSTiFXSpectrum", parameterSpecs()) {}

    juce::AudioProcessorEditor* createEditor() override
    {
        return new gui::ParameterPanel(*this, state, undo, parameterSpecs(), {},
            std::make_unique<Plot>(data, capture, [this](Index index) { return static_cast<float>(value(index)); }), 0,
            gui::effectPresets(*this, {{"Monitoring", "Stereo Spectrum", {}},
                {"Monitoring", "Mid Side Detail", {{"channels", 1}, {"fft_size", 4}, {"smoothing_ms", 280}}}}));
    }

    void prepareToPlay(double rateValue, int) override { packet.rate = rateValue; reset(); }
    void reset() override { position = 0; }
    void processBlock(juce::AudioBuffer<float>& buffer, juce::MidiBuffer&) override { captureAudio(buffer); }
    void processBlock(juce::AudioBuffer<double>& buffer, juce::MidiBuffer&) override { captureAudio(buffer); }

private:
    template <class T>
    void captureAudio(const juce::AudioBuffer<T>& buffer) noexcept
    {
        if (!capture.load(std::memory_order_relaxed) || buffer.getNumChannels() == 0) {
            position = 0;
            return;
        }
        const auto* left = buffer.getReadPointer(0);
        const auto* right = buffer.getReadPointer(std::min(1, buffer.getNumChannels() - 1));
        const auto sample = [](T value) { return static_cast<float>(std::clamp(dsp::finiteSample(value), T(-1e6), T(1e6))); };
        for (int i = 0; i < buffer.getNumSamples(); ++i) {
            packet.frames[position++] = {sample(left[i]), sample(right[i])};
            if (position == packet.frames.size()) {
                static_cast<void>(data.push(packet));
                position = 0;
            }
        }
    }

    Queue data;
    Packet packet;
    std::size_t position{};
    std::atomic<bool> capture{};
};

} // namespace
} // namespace vstifx::spectrum

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter() { return new vstifx::spectrum::Processor(); }
