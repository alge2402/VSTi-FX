#include "DeEsser.h"
#include "Parameters.h"
#include "dsp/JuceStereo.h"
#include "gui/EffectPresets.h"
#include "gui/ParameterPanel.h"

namespace vstifx::deesser {
namespace {

class Processor final : public EffectProcessor {
public:
    Processor()
        : EffectProcessor(BusesProperties().withInput("Input", juce::AudioChannelSet::stereo(), true)
                                           .withOutput("Output", juce::AudioChannelSet::stereo(), true),
                          "VSTi-FX DeEsser", "VSTiFXDeEsser", parameterSpecs()) {}

    juce::AudioProcessorEditor* createEditor() override
    {
        return new gui::ParameterPanel(*this, state, undo, parameterSpecs(),
            {"Gain reduction", 30.0f, [this] { return reduction.exchange(0, std::memory_order_relaxed); }, {}},
            nullptr, 0, gui::effectPresets(*this, {{"Vocals", "Split Presence", {}},
                {"Vocals", "Adaptive Voice", {{"mode", 0}, {"auto_sensitivity", 1}, {"range_db", 7}}},
                {"Mixing", "Fine Treble", {{"low_hz", 7500}, {"high_hz", 14500}, {"range_db", 4}}}}));
    }

    void prepareToPlay(double rateValue, int) override { sampleRate = rateValue; reset(); }
    void reset() override { engine.prepare(sampleRate, settings(false)); }
    void processBlock(juce::AudioBuffer<float>& buffer, juce::MidiBuffer&) override { render(buffer, false); }
    void processBlock(juce::AudioBuffer<double>& buffer, juce::MidiBuffer&) override { render(buffer, false); }
    void processBlockBypassed(juce::AudioBuffer<float>& buffer, juce::MidiBuffer&) override { render(buffer, true); }
    void processBlockBypassed(juce::AudioBuffer<double>& buffer, juce::MidiBuffer&) override { render(buffer, true); }

private:
    [[nodiscard]] Settings settings(bool hostBypass) const noexcept
    {
        return {value(low), value(high), value(threshold), value(range), value(attack), value(release),
            on(mode), on(autoSense), on(listen), hostBypass || on(bypass)};
    }

    template <class T>
    void render(juce::AudioBuffer<T>& buffer, bool hostBypass) noexcept
    {
        engine.update(settings(hostBypass));
        auto attenuation = 0.0;
        static_cast<void>(dsp::renderStereo(buffer, getMainBusNumOutputChannels(), [&](auto frame) {
            const auto output = engine.process(frame);
            attenuation = std::max(attenuation, engine.reduction());
            return output;
        }));
        dsp::offerPeak(reduction, hostBypass || on(bypass) ? 0.0f : static_cast<float>(attenuation));
    }

    Engine engine;
    double sampleRate{48000};
    std::atomic<float> reduction{};
};

} // namespace
} // namespace vstifx::deesser

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter() { return new vstifx::deesser::Processor(); }
