#include "Parameters.h"
#include "Stereo.h"
#include "dsp/JuceStereo.h"
#include "gui/EffectPresets.h"
#include "gui/ParameterPanel.h"
#include "utilities/SpscQueue.h"

namespace vstifx::stereo {
namespace {

using Positions = std::array<dsp::Stereo<float>, 64>;
using Queue = SpscQueue<Positions, 64>;

class Goniometer final : public juce::Component, private juce::Timer {
public:
    Goniometer(Queue& source, std::atomic<bool>& active) : data(source), capture(active)
    {
        setTitle("Stereo goniometer");
        capture.store(true, std::memory_order_relaxed);
        startTimerHz(30);
    }

    ~Goniometer() override
    {
        stopTimer();
        capture.store(false, std::memory_order_relaxed);
    }

    void paint(juce::Graphics& g) override
    {
        const auto bounds = getLocalBounds().toFloat();
        g.setColour(palette.panel);
        g.fillRoundedRectangle(bounds, 6);
        const auto center = bounds.getCentre();
        const auto radius = 0.44f * std::min(bounds.getWidth(), bounds.getHeight());
        g.setColour(palette.grid);
        g.drawLine(center.x - radius, center.y, center.x + radius, center.y);
        g.drawLine(center.x, center.y - radius, center.x, center.y + radius);
        g.drawLine(center.x - radius * 0.7f, center.y - radius * 0.7f, center.x + radius * 0.7f, center.y + radius * 0.7f);
        g.drawLine(center.x + radius * 0.7f, center.y - radius * 0.7f, center.x - radius * 0.7f, center.y + radius * 0.7f);
        g.setColour(palette.text.withAlpha(0.65f));
        g.drawText("Mid", bounds.reduced(12).removeFromTop(20), juce::Justification::centredTop);
        g.drawText("Side", bounds.reduced(12).removeFromLeft(60), juce::Justification::centredLeft);
        g.setColour(palette.accent.withAlpha(0.55f));
        for (const auto& pair : recent) {
            const auto v = pair.sumAndDifference();
            const auto x = center.x + radius * std::clamp(v.second, -1.0f, 1.0f);
            const auto y = center.y - radius * std::clamp(v.first, -1.0f, 1.0f);
            g.fillEllipse(x - 0.8f, y - 0.8f, 1.6f, 1.6f);
        }
    }

private:
    void timerCallback() override
    {
        Positions packet;
        while (data.pop(packet)) {
            for (const auto& point : packet) {
                recent[head] = point;
                head = (head + 1) % recent.size();
            }
        }
        repaint();
    }

    Queue& data;
    std::atomic<bool>& capture;
    gui::Palette palette;
    std::array<dsp::Stereo<float>, 1024> recent{};
    std::size_t head{};
};

class Processor final : public EffectProcessor {
public:
    Processor()
        : EffectProcessor(BusesProperties().withInput("Input", juce::AudioChannelSet::stereo(), true)
                                           .withOutput("Output", juce::AudioChannelSet::stereo(), true),
                          "VSTi-FX Stereo", "VSTiFXStereo", parameterSpecs()) {}

    juce::AudioProcessorEditor* createEditor() override
    {
        return new gui::ParameterPanel(*this, state, undo, parameterSpecs(), {
            "Output", 1.0f, [this] {
                for (std::size_t i = 0; i < meters.size(); ++i)
                    displayed[i] = std::max(meters[i].exchange(0, std::memory_order_relaxed), displayed[i] * 0.86f);
                return std::max(displayed[0], displayed[1]);
            },
            [this] {
                return "L " + juce::String(juce::Decibels::gainToDecibels(displayed[0], -120.0f), 1)
                    + "  R " + juce::String(juce::Decibels::gainToDecibels(displayed[1], -120.0f), 1)
                    + "  Corr. " + juce::String(correlation.load(std::memory_order_relaxed), 2);
            }, true}, std::make_unique<Goniometer>(trace, traceActive), 0,
            gui::effectPresets(*this, {{"Monitoring", "Flat Stereo", {}},
                {"Monitoring", "Mono Check", {{"audit", 1}}},
                {"Mixing", "Focused Low End", {{"bass_mono", 1}, {"bass_crossover_hz", 155}, {"width_pct", 118}}}}));
    }

    void prepareToPlay(double rate, int) override { sampleRate = rate; reset(); }
    void reset() override { engine.prepare(sampleRate, settings()); cursor = decimation = 0; }
    void processBlock(juce::AudioBuffer<float>& buffer, juce::MidiBuffer&) override { render(buffer, false); }
    void processBlock(juce::AudioBuffer<double>& buffer, juce::MidiBuffer&) override { render(buffer, false); }
    void processBlockBypassed(juce::AudioBuffer<float>& buffer, juce::MidiBuffer&) override { render(buffer, true); }
    void processBlockBypassed(juce::AudioBuffer<double>& buffer, juce::MidiBuffer&) override { render(buffer, true); }

private:
    [[nodiscard]] Settings settings() const noexcept
    {
        return {value(width) * 0.01, value(balance) * 0.01, value(mid), value(side), value(crossover),
                static_cast<int>(value(audition)), on(bassMono), on(swap), on(polarityL), on(polarityR), on(bypass)};
    }

    template <class T>
    void render(juce::AudioBuffer<T>& buffer, bool hostBypass) noexcept
    {
        auto controls = settings();
        controls.bypass |= hostBypass;
        engine.update(controls);
        const auto capture = traceActive.load(std::memory_order_relaxed);
        if (!capture)
            cursor = decimation = 0;
        std::array<float, 2> peak{};
        static_cast<void>(dsp::renderStereo(buffer, getMainBusNumOutputChannels(), [&](auto frame) {
            const auto output = engine.process(frame);
            peak[0] = std::max(peak[0], static_cast<float>(std::abs(output.first)));
            peak[1] = std::max(peak[1], static_cast<float>(std::abs(output.second)));
            if (capture && (++decimation % 4 == 0)) {
                packet[cursor++] = {static_cast<float>(output.first), static_cast<float>(output.second)};
                if (cursor == packet.size()) {
                    static_cast<void>(trace.push(packet));
                    cursor = 0;
                }
            }
            return output;
        }));
        correlation.store(static_cast<float>(engine.correlation()), std::memory_order_relaxed);
        for (std::size_t i = 0; i < meters.size(); ++i)
            dsp::offerPeak(meters[i], peak[i]);
    }

    Engine engine;
    double sampleRate{48000};
    Queue trace;
    Positions packet{};
    std::size_t cursor{}, decimation{};
    std::atomic<bool> traceActive{};
    std::atomic<float> correlation{};
    std::array<std::atomic<float>, 2> meters{};
    std::array<float, 2> displayed{};
};

} // namespace
} // namespace vstifx::stereo

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter() { return new vstifx::stereo::Processor(); }
