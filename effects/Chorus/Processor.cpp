#include "Chorus.h"
#include "Parameters.h"
#include "dsp/JuceStereo.h"
#include "gui/EffectPresets.h"
#include "gui/ParameterPanel.h"

namespace vstifx::chorus {
namespace {

class Processor final : public EffectProcessor {
public:
    Processor()
        : EffectProcessor(BusesProperties().withInput("Input", juce::AudioChannelSet::stereo(), true)
                                           .withOutput("Output", juce::AudioChannelSet::stereo(), true),
                          "VSTi-FX Chorus", "VSTiFXChorus", parameterSpecs()) {}

    juce::AudioProcessorEditor* createEditor() override
    {
        return new gui::ParameterPanel(*this, state, undo, parameterSpecs(),
            {"Output", 1.0f, [this] { return peak.exchange(0, std::memory_order_relaxed); }, {}, true},
            nullptr, 0, gui::effectPresets(*this, {{"Modulation", "Wide Chorus", {}},
                {"Modulation", "Slow Tape Flange", {{"mode", 2}, {"rate_hz", 0.15}, {"feedback_pct", -55}, {"mix_pct", 75}}},
                {"Rhythm", "Quarter Note Pan", {{"mode", 6}, {"sync", 1}, {"depth_pct", 92}, {"mix_pct", 100}}}}));
    }

    double getTailLengthSeconds() const override { return 0.5; }
    void prepareToPlay(double rateValue, int) override { engine.prepare(rateValue, settings(false)); }
    void reset() override { engine.reset(settings(false)); }
    void processBlock(juce::AudioBuffer<float>& buffer, juce::MidiBuffer&) override { render(buffer, false); }
    void processBlock(juce::AudioBuffer<double>& buffer, juce::MidiBuffer&) override { render(buffer, false); }
    void processBlockBypassed(juce::AudioBuffer<float>& buffer, juce::MidiBuffer&) override { render(buffer, true); }
    void processBlockBypassed(juce::AudioBuffer<double>& buffer, juce::MidiBuffer&) override { render(buffer, true); }

private:
    [[nodiscard]] Settings settings(bool hostBypass) const noexcept
    {
        double frequency = value(rate);
        if (on(sync)) {
            double bpm = 120;
            if (const auto* host = getPlayHead())
                if (const auto info = host->getPosition())
                    if (const auto tempo = info->getBpm(); tempo && std::isfinite(*tempo) && *tempo > 0)
                        bpm = *tempo;
            frequency = bpm / (60 * dsp::divisionInBeats[static_cast<std::size_t>(value(division))]);
        }
        return {static_cast<Mode>(static_cast<int>(value(mode))), static_cast<dsp::Wave>(static_cast<int>(value(wave))),
            frequency, value(depth) * 0.01, value(feedback) * 0.01, value(stereoPhase) / 360.0,
            hostBypass || on(bypass) ? 0.0 : value(mix) * 0.01};
    }

    template <class T>
    void render(juce::AudioBuffer<T>& buffer, bool hostBypass) noexcept
    {
        engine.update(settings(hostBypass));
        const auto output = dsp::renderStereo(buffer, getMainBusNumOutputChannels(), [this](auto frame) { return engine.process(frame); });
        dsp::offerPeak(peak, output);
    }

    Engine engine;
    std::atomic<float> peak{};
};

} // namespace
} // namespace vstifx::chorus

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter() { return new vstifx::chorus::Processor(); }
