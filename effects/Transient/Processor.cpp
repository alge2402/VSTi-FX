#include "Parameters.h"
#include "Transient.h"
#include "dsp/JuceStereo.h"
#include "gui/EffectPresets.h"
#include "gui/ParameterPanel.h"
#include "utilities/SpscQueue.h"

namespace vstifx::transient {
namespace {

struct PlotPoint { float peak{}, onset{}; };
using PlotQueue = SpscQueue<PlotPoint, 256>;

class OnsetHistory final : public juce::Component, private juce::Timer {
public:
    OnsetHistory(PlotQueue& input, std::atomic<bool>& active) : queue(input), capture(active)
    {
        setTitle("Input and transient history");
        capture.store(true, std::memory_order_relaxed);
        startTimerHz(30);
    }

    ~OnsetHistory() override { stopTimer(); capture.store(false, std::memory_order_relaxed); }

    void paint(juce::Graphics& g) override
    {
        const auto bounds = getLocalBounds().toFloat();
        g.setColour(colours.panel);
        g.fillRoundedRectangle(bounds, 6);
        const auto area = bounds.reduced(12).withTrimmedTop(25);
        g.setColour(colours.grid);
        for (int i = 0; i < 4; ++i) {
            const auto y = area.getY() + area.getHeight() * static_cast<float>(i) / 3;
            g.drawHorizontalLine(static_cast<int>(y), area.getX(), area.getRight());
        }
        juce::Path envelope, hits;
        for (std::size_t i = 0; i < history.size(); ++i) {
            const auto point = history[(cursor + i) % history.size()];
            const auto x = area.getX() + area.getWidth() * static_cast<float>(i) / static_cast<float>(history.size() - 1);
            const auto y = area.getBottom() - std::clamp(point.peak, 0.0f, 1.0f) * area.getHeight();
            const auto activityY = area.getBottom() - point.onset * area.getHeight();
            if (i == 0) {
                envelope.startNewSubPath(x, y);
                hits.startNewSubPath(x, activityY);
            } else {
                envelope.lineTo(x, y);
                hits.lineTo(x, activityY);
            }
        }
        g.setColour(colours.text.withAlpha(0.58f));
        g.strokePath(envelope, juce::PathStrokeType(1.0f));
        g.drawText("Input peak", bounds.reduced(12).removeFromTop(20), juce::Justification::centredLeft);
        g.setColour(colours.accent);
        g.strokePath(hits, juce::PathStrokeType(1.5f));
        g.drawText("Transient activity", bounds.reduced(12).removeFromTop(20), juce::Justification::centredRight);
    }

private:
    void timerCallback() override
    {
        PlotPoint point;
        while (queue.pop(point)) {
            history[cursor] = point;
            cursor = (cursor + 1) % history.size();
        }
        repaint();
    }

    PlotQueue& queue;
    std::atomic<bool>& capture;
    gui::Palette colours;
    std::array<PlotPoint, 240> history{};
    std::size_t cursor{};
};

class Processor final : public EffectProcessor {
public:
    Processor()
        : EffectProcessor(BusesProperties().withInput("Input", juce::AudioChannelSet::stereo(), true)
                                           .withOutput("Output", juce::AudioChannelSet::stereo(), true),
                          "VSTi-FX Transient", "VSTiFXTransient", parameterSpecs()) {}

    juce::AudioProcessorEditor* createEditor() override
    {
        return new gui::ParameterPanel(*this, state, undo, parameterSpecs(),
            {"Output", 1.0f, [this] { return peak.exchange(0, std::memory_order_relaxed); }, {}, true},
            std::make_unique<OnsetHistory>(history, historyActive), 0,
            gui::effectPresets(*this, {{"Dynamics", "Neutral", {}},
                {"Drums", "Tight Kit", {{"attack_db", 5}, {"sustain_db", -7}, {"split", 1}}},
                {"Dynamics", "Soften Picks", {{"attack_db", -7}, {"sustain_db", 2}, {"sensitivity_pct", 74}}}}));
    }

    void prepareToPlay(double rateValue, int) override { sampleRate = rateValue; reset(); }
    void reset() override { engine.prepare(sampleRate, settings(false)); counter = 0; point = {}; }
    void processBlock(juce::AudioBuffer<float>& buffer, juce::MidiBuffer&) override { render(buffer, false); }
    void processBlock(juce::AudioBuffer<double>& buffer, juce::MidiBuffer&) override { render(buffer, false); }
    void processBlockBypassed(juce::AudioBuffer<float>& buffer, juce::MidiBuffer&) override { render(buffer, true); }
    void processBlockBypassed(juce::AudioBuffer<double>& buffer, juce::MidiBuffer&) override { render(buffer, true); }

private:
    [[nodiscard]] Settings settings(bool hostBypass) const noexcept
    {
        return {value(attack), value(sustain), value(sensitivity) * 0.01, value(crossover), value(output),
            hostBypass || on(bypass) ? 0.0 : value(mix) * 0.01, on(split)};
    }

    template <class T>
    void render(juce::AudioBuffer<T>& buffer, bool hostBypass) noexcept
    {
        engine.update(settings(hostBypass));
        const auto draw = historyActive.load(std::memory_order_relaxed);
        const auto interval = std::max(1, static_cast<int>(sampleRate * 0.005));
        const auto amplitude = dsp::renderStereo(buffer, getMainBusNumOutputChannels(), [&](auto frame) {
            const auto processed = engine.process(frame);
            if (draw) {
                point.peak = std::max(point.peak, static_cast<float>(std::max(std::abs(frame.first), std::abs(frame.second))));
                point.onset = std::max(point.onset, static_cast<float>(processed.activity));
                if (++counter >= interval) {
                    static_cast<void>(history.push(point));
                    point = {};
                    counter = 0;
                }
            }
            return processed.audio;
        });
        dsp::offerPeak(peak, amplitude);
    }

    Engine engine;
    PlotQueue history;
    PlotPoint point;
    int counter{};
    double sampleRate{48000};
    std::atomic<float> peak{};
    std::atomic<bool> historyActive{};
};

} // namespace
} // namespace vstifx::transient

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter() { return new vstifx::transient::Processor(); }
