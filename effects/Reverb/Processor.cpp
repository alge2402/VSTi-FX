#include "Parameters.h"
#include "Reverb.h"
#include "dsp/JuceStereo.h"
#include "gui/ParameterPanel.h"
#include "gui/EffectPresets.h"
#include "parameters/EffectProcessor.h"

namespace vstifx::reverb {
namespace {

class Processor final : public EffectProcessor {
public:
    Processor()
        : EffectProcessor(BusesProperties().withInput("Input", juce::AudioChannelSet::stereo(), true)
                                           .withOutput("Output", juce::AudioChannelSet::stereo(), true),
                          "VSTi-FX Reverb", "VSTiFXReverb", parameterSpecs()) {}

    juce::AudioProcessorEditor* createEditor() override
    {
        return new gui::ParameterPanel(*this, state, undo, parameterSpecs(), {
            "Output", 1.0f, [this] { return peak.exchange(0, std::memory_order_relaxed); }, {}, true},
            nullptr, 0, gui::effectPresets(*this, {
                {"Spaces", "Warm Hall", {}},
                {"Spaces", "Small Drum Room", {{"model", 0}, {"decay_s", 0.62f}, {"predelay_ms", 5}, {"early_pct", 45}}},
                {"Spaces", "Lead Plate", {{"model", 2}, {"decay_s", 1.85f}, {"predelay_ms", 32}}},
                {"Ambient", "Long Wash", {{"model", 4}, {"decay_s", 13}, {"mix_pct", 38}}}
            }));
    }

    double getTailLengthSeconds() const override
    {
        return on(freeze) ? std::numeric_limits<double>::infinity() : value(predelay) * 0.001 + 0.35 + value(decay) * 1.5;
    }

    void prepareToPlay(double rate, int) override { engine.prepare(rate, settings()); }
    void reset() override { engine.reset(settings()); }
    void processBlock(juce::AudioBuffer<float>& buffer, juce::MidiBuffer&) override { render(buffer, false); }
    void processBlock(juce::AudioBuffer<double>& buffer, juce::MidiBuffer&) override { render(buffer, false); }
    void processBlockBypassed(juce::AudioBuffer<float>& buffer, juce::MidiBuffer&) override { render(buffer, true); }
    void processBlockBypassed(juce::AudioBuffer<double>& buffer, juce::MidiBuffer&) override { render(buffer, true); }

private:
    [[nodiscard]] Settings settings() const noexcept
    {
        return {static_cast<int>(value(model)), value(predelay), value(decay), value(early) * 0.01,
                value(diffusion) * 0.01, value(damping) * 0.01, value(lowCut), value(highCut),
                value(modulation) * 0.01, value(width) * 0.01, value(mix) * 0.01, on(freeze), on(bypass)};
    }

    template <class T>
    void render(juce::AudioBuffer<T>& buffer, bool hostBypass) noexcept
    {
        auto controls = settings();
        controls.bypass |= hostBypass;
        engine.update(controls);
        dsp::offerPeak(peak, dsp::renderStereo(buffer, getMainBusNumOutputChannels(),
            [this](auto frame) { return engine.process(frame); }));
    }

    Engine engine;
    std::atomic<float> peak{};
};

} // namespace
} // namespace vstifx::reverb

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter() { return new vstifx::reverb::Processor(); }
