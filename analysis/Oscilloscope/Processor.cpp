#include "Parameters.h"
#include "Scope.h"
#include "dsp/JuceStereo.h"
#include "gui/EffectPresets.h"
#include "gui/ParameterPanel.h"
#include "utilities/SpscQueue.h"

namespace vstifx::scope {
namespace {

using Queue = SpscQueue<Trace, 16>;

class Plot final : public juce::Component, private juce::Timer {
public:
    using Read = std::function<float(Index)>;
    Plot(Queue& data, std::atomic<bool>& active, Read read)
        : packets(data), capture(active), controls(std::move(read))
    {
        setTitle("Stereo oscilloscope");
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
        const auto multiplier = dsp::gainFromDb(controls(gain));
        const auto isFrozen = controls(freeze) >= 0.5f;
        const auto durationMs = trace.count > 0 ? 1000.0 * trace.sampleCount / trace.rate : controls(duration);
        g.setFont(juce::FontOptions(11.0f));
        for (int line = 0; line < 6; ++line) {
            const auto x = area.getX() + area.getWidth() * static_cast<float>(line) / 5;
            g.setColour(colours.grid);
            g.drawVerticalLine(static_cast<int>(x), area.getY(), area.getBottom());
            g.setColour(colours.text.withAlpha(0.65f));
            const auto label = juce::String(durationMs * line / 5, durationMs < 8 ? 2 : 1);
            const auto labelX = std::clamp(x - 16, area.getX(), area.getRight() - 37);
            g.drawText(label, juce::Rectangle<float>(labelX, area.getBottom(), 37, 17), juce::Justification::centred);
        }
        const auto channelMode = trace.count > 0 ? trace.channels : static_cast<Channels>(static_cast<int>(controls(channels)));
        const auto lanes = channelMode == Channels::stacked || channelMode == Channels::midSide;
        const auto second = juce::Colour(0xffaeb9fc);
        const auto center = area.getCentreY(), quarterHeight = area.getHeight() * 0.25f;
        const auto heading = bounds.reduced(12, 4).removeFromTop(20);
        const auto draw = [&](bool right) {
            const auto yCenter = center + (lanes ? (right ? quarterHeight : -quarterHeight) : 0);
            const auto halfHeight = lanes ? quarterHeight : quarterHeight * 2;
            g.setColour(colours.grid);
            g.drawHorizontalLine(static_cast<int>(yCenter), area.getX(), area.getRight());
            const auto yAt = [&](float value) { return yCenter - std::clamp(value * multiplier, -1.0f, 1.0f) * halfHeight; };
            const auto colour = right ? second : colours.accent;
            g.setColour(colour.withAlpha(0.65f));
            juce::Path points;
            for (int i = 0; i < trace.count; ++i) {
                const auto x = area.getX() + area.getWidth() * static_cast<float>(i) / static_cast<float>(std::max(1, trace.count - 1));
                const auto& bucket = trace.buckets[static_cast<std::size_t>(i)];
                const auto from = yAt(right ? bucket.lo.second : bucket.lo.first);
                const auto to = yAt(right ? bucket.hi.second : bucket.hi.first);
                const auto average = (from + to) * 0.5f;
                g.drawLine(x, from, x, to, 0.9f);
                if (i == 0) points.startNewSubPath(x, average);
                else points.lineTo(x, average);
            }
            g.setColour(colour);
            g.strokePath(points, juce::PathStrokeType(1.0f));
            const auto caption = channelMode == Channels::midSide ? (right ? "Side" : "Mid") : (right ? "Right" : "Left");
            g.drawText(caption, heading.withTrimmedLeft(right && channelMode != Channels::right ? 43.0f : 0.0f), juce::Justification::centredLeft);
        };
        if (channelMode != Channels::right)
            draw(false);
        if (channelMode != Channels::left)
            draw(true);
        g.setColour(colours.text.withAlpha(0.8f));
        const auto status = isFrozen ? "Frozen" : trace.triggered ? "Triggered" : "Time (ms)";
        g.drawText(status, heading, juce::Justification::centredRight);
    }

private:
    void timerCallback() override
    {
        Trace next;
        while (packets.pop(next))
            trace = next;
        repaint();
    }

    Queue& packets;
    std::atomic<bool>& capture;
    Read controls;
    gui::Palette colours;
    Trace trace{};
};

class Processor final : public EffectProcessor {
public:
    Processor()
        : EffectProcessor(BusesProperties().withInput("Input", juce::AudioChannelSet::stereo(), true)
                                           .withOutput("Output", juce::AudioChannelSet::stereo(), true),
                          "VSTi-FX Oscilloscope", "VSTiFXOscilloscope", parameterSpecs()) {}

    juce::AudioProcessorEditor* createEditor() override
    {
        return new gui::ParameterPanel(*this, state, undo, parameterSpecs(), {},
            std::make_unique<Plot>(data, visible, [this](Index index) { return static_cast<float>(value(index)); }), 0,
            gui::effectPresets(*this, {{"Monitoring", "Stereo Triggered", {}},
                {"Monitoring", "Mid Side Comparison", {{"channels", 2}, {"duration_ms", 50}, {"trigger_source", 2}}}}));
    }

    void prepareToPlay(double rateValue, int) override { sampleRate = rateValue; reset(); }
    void reset() override { capture.reset(sampleRate); }
    void processBlock(juce::AudioBuffer<float>& buffer, juce::MidiBuffer&) override { captureAudio(buffer); }
    void processBlock(juce::AudioBuffer<double>& buffer, juce::MidiBuffer&) override { captureAudio(buffer); }

private:
    template <class T>
    void captureAudio(const juce::AudioBuffer<T>& buffer) noexcept
    {
        if (!visible.load(std::memory_order_relaxed) || buffer.getNumChannels() == 0)
            return;
        capture.update({std::clamp(static_cast<int>(std::lround(sampleRate * value(duration) * 0.001)), 2, 512000),
            static_cast<Trigger>(static_cast<int>(value(trigger))), static_cast<Channels>(static_cast<int>(value(channels))),
            static_cast<int>(value(source)), static_cast<float>(value(level)), on(edge), on(freeze)});
        const auto* left = buffer.getReadPointer(0);
        const auto* right = buffer.getReadPointer(std::min(1, buffer.getNumChannels() - 1));
        const auto sample = [](T value) { return static_cast<float>(std::clamp(dsp::finiteSample(value), T(-1e6), T(1e6))); };
        for (int i = 0; i < buffer.getNumSamples(); ++i)
            if (capture.capture({sample(left[i]), sample(right[i])}))
                static_cast<void>(data.push(capture.get()));
    }

    Queue data;
    Capture capture;
    double sampleRate{48000};
    std::atomic<bool> visible{};
};

} // namespace
} // namespace vstifx::scope

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter() { return new vstifx::scope::Processor(); }
