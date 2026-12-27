#include "Parameters.h"
#include "Pitch.h"
#include "dsp/JuceStereo.h"
#include "gui/EffectPresets.h"
#include "gui/ParameterPanel.h"
#include "utilities/SpscQueue.h"

namespace vstifx::pitch {
namespace {

using History = SpscQueue<Reading, 128>;

juce::String noteName(int key)
{
    constexpr std::array names{"C", "C#", "D", "D#", "E", "F", "F#", "G", "G#", "A", "A#", "B"};
    return juce::String(names[static_cast<std::size_t>(key % 12)]) + juce::String(key / 12 - 1);
}

class PitchHistory final : public juce::Component, private juce::Timer {
public:
    PitchHistory(History& history, std::atomic<bool>& active) : data(history), capture(active)
    {
        setTitle("Input and target note history");
        capture.store(true, std::memory_order_relaxed);
        startTimerHz(30);
    }

    ~PitchHistory() override { stopTimer(); capture.store(false, std::memory_order_relaxed); }

    void paint(juce::Graphics& g) override
    {
        const auto bounds = getLocalBounds().toFloat();
        g.setColour(colours.panel);
        g.fillRoundedRectangle(bounds, 6);
        const auto heading = bounds.reduced(12).removeFromTop(20);
        const auto area = bounds.reduced(12).withTrimmedTop(24).withTrimmedLeft(38);
        const auto& newest = readings[(cursor + readings.size() - 1) % readings.size()];
        const auto center = newest.target >= 0 ? static_cast<int>(newest.target) : lastNote;
        const auto yAt = [&](float midi) { return area.getCentreY() - (midi - static_cast<float>(center))
            * area.getHeight() / 14; };
        g.setFont(juce::FontOptions(11.0f));
        for (auto semitone = -6; semitone <= 6; ++semitone) {
            const auto pitch = center + semitone;
            const auto y = yAt(static_cast<float>(pitch));
            g.setColour(colours.grid.withAlpha(pitch % 12 == 0 ? 1.0f : 0.6f));
            g.drawHorizontalLine(static_cast<int>(y), area.getX(), area.getRight());
            if (semitone % 2 == 0) {
                g.setColour(colours.text.withAlpha(0.65f));
                g.drawText(noteName(pitch), juce::Rectangle<float>(bounds.getX() + 8, y - 7, 33, 14), juce::Justification::centredRight);
            }
        }
        const auto draw = [&](bool target, juce::Colour colour) {
            juce::Path path;
            bool started = false;
            for (std::size_t i = 0; i < readings.size(); ++i) {
                const auto& sample = readings[(cursor + i) % readings.size()];
                const auto pitch = target ? sample.target : sample.pitch;
                if (pitch < 0 || std::abs(pitch - static_cast<float>(center)) > 7) {
                    started = false;
                    continue;
                }
                const auto x = area.getX() + area.getWidth() * static_cast<float>(i) / static_cast<float>(readings.size() - 1);
                if (!std::exchange(started, true)) path.startNewSubPath(x, yAt(pitch));
                else path.lineTo(x, yAt(pitch));
            }
            g.setColour(colour);
            g.strokePath(path, juce::PathStrokeType(target ? 1.1f : 1.8f));
            g.drawText(target ? "Target" : "Detected", heading.withTrimmedLeft(target ? 55.0f : 0.0f), juce::Justification::centredLeft);
        };
        draw(true, juce::Colour(0xffaeb9fc));
        draw(false, colours.accent);
        g.setColour(colours.text);
        const auto status = newest.pitch < 0 ? juce::String("Unvoiced") : noteName(static_cast<int>(newest.target))
            + "   " + juce::String(newest.applied, 1) + " cents";
        g.drawText(status, heading, juce::Justification::centredRight);
    }

private:
    void timerCallback() override
    {
        Reading reading;
        while (data.pop(reading)) {
            if (reading.target >= 0)
                lastNote = static_cast<int>(reading.target);
            readings[cursor] = reading;
            cursor = (cursor + 1) % readings.size();
        }
        repaint();
    }

    History& data;
    std::atomic<bool>& capture;
    gui::Palette colours;
    std::array<Reading, 140> readings{};
    std::size_t cursor{};
    int lastNote{60};
};

class Processor final : public EffectProcessor {
public:
    Processor()
        : EffectProcessor(BusesProperties().withInput("Input", juce::AudioChannelSet::stereo(), true)
                                           .withOutput("Output", juce::AudioChannelSet::stereo(), true),
                          "VSTi-FX Pitch", "VSTiFXPitch", parameterSpecs()) {}

    juce::AudioProcessorEditor* createEditor() override
    {
        return new gui::ParameterPanel(*this, state, undo, parameterSpecs(),
            {"Output", 1.0f, [this] { return peak.exchange(0, std::memory_order_relaxed); }, {}, true},
            std::make_unique<PitchHistory>(history, historyActive), 0,
            gui::effectPresets(*this, {{"Vocals", "Natural Chromatic", {}},
                {"Vocals", "Fast Correction", {{"retune_ms", 6}, {"humanize_pct", 0}}},
                {"Creative", "Fifth Up", {{"shift_st", 7}, {"strength_pct", 0}, {"formants_pct", 50}}}}));
    }

    double getTailLengthSeconds() const override
    {
        return static_cast<double>(Engine::latencyFor(sampleRate)) / sampleRate;
    }

    void prepareToPlay(double rateValue, int) override
    {
        sampleRate = rateValue;
        engine.prepare(sampleRate, settings(false));
        setLatencySamples(static_cast<int>(Engine::latencyFor(rateValue)));
        plotTimer = 0;
    }

    void reset() override { engine.reset(settings(false)); plotTimer = 0; }
    void processBlock(juce::AudioBuffer<float>& buffer, juce::MidiBuffer&) override { render(buffer, false); }
    void processBlock(juce::AudioBuffer<double>& buffer, juce::MidiBuffer&) override { render(buffer, false); }
    void processBlockBypassed(juce::AudioBuffer<float>& buffer, juce::MidiBuffer&) override { render(buffer, true); }
    void processBlockBypassed(juce::AudioBuffer<double>& buffer, juce::MidiBuffer&) override { render(buffer, true); }

private:
    [[nodiscard]] Settings settings(bool hostBypass) const noexcept
    {
        const auto mode = static_cast<int>(value(quality));
        return {static_cast<ScaleMode>(static_cast<int>(value(scale))), static_cast<int>(value(root)), value(strength) * 0.01,
            value(retune), value(humanize) * 0.01, value(transpose), value(formants) * 0.01, value(mix) * 0.01,
            mode == 2 || (mode == 0 && isNonRealtime()), hostBypass || on(bypass)};
    }

    template <class T>
    void render(juce::AudioBuffer<T>& buffer, bool hostBypass) noexcept
    {
        engine.update(settings(hostBypass));
        const auto draw = historyActive.load(std::memory_order_relaxed);
        const auto interval = std::max(1, static_cast<int>(sampleRate * 0.025));
        const auto result = dsp::renderStereo(buffer, getMainBusNumOutputChannels(), [&](auto frame) {
            const auto shifted = engine.process(frame);
            if (draw && ++plotTimer >= interval) {
                plotTimer = 0;
                static_cast<void>(history.push(engine.current()));
            }
            return shifted;
        });
        dsp::offerPeak(peak, result);
    }

    Engine engine;
    History history;
    int plotTimer{};
    double sampleRate{48000};
    std::atomic<float> peak{};
    std::atomic<bool> historyActive{};
};

} // namespace
} // namespace vstifx::pitch

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter() { return new vstifx::pitch::Processor(); }
