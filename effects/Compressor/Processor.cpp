#include "Compressor.h"
#include "Parameters.h"
#include "gui/ParameterPanel.h"
#include "gui/EffectPresets.h"

namespace vstifx::compressor {
namespace {

class Processor final : public EffectProcessor {
public:
    Processor()
        : EffectProcessor(BusesProperties().withInput("Input", juce::AudioChannelSet::stereo(), true)
                                         .withOutput("Output", juce::AudioChannelSet::stereo(), true)
                                         .withInput("Sidechain", juce::AudioChannelSet::stereo(), false),
                          "VSTi-FX Compressor", "VSTiFXCompressor", parameterSpecs()) {}

    juce::AudioProcessorEditor* createEditor() override
    {
        return new gui::ParameterPanel(*this, state, undo, parameterSpecs(), {
            "Gain reduction", 36.0f, [this] { return reduction.exchange(0, std::memory_order_relaxed); }, {}},
            nullptr, 0, gui::effectPresets(*this, {
                {"Mixing", "General Purpose", {}},
                {"Dynamics", "Drum Punch", {{"attack_ms", 24}, {"release_ms", 75}, {"ratio", 5}, {"mix_pct", 75}}},
                {"Dynamics", "Vocal Control", {{"detector", 1}, {"knee_db", 12}, {"auto_release", 1}, {"ratio", 3}}}
            }));
    }

    bool isBusesLayoutSupported(const BusesLayout& layout) const override
    {
        const auto mono = juce::AudioChannelSet::mono(), stereo = juce::AudioChannelSet::stereo();
        const auto output = layout.getMainOutputChannelSet();
        if (layout.getMainInputChannelSet() != output || (output != mono && output != stereo))
            return false;
        if (layout.inputBuses.size() <= 1)
            return true;
        const auto sidechain = layout.inputBuses.getReference(1);
        return sidechain.isDisabled() || sidechain == mono || sidechain == stereo;
    }

    void prepareToPlay(double sampleRate, int) override
    {
        engine.prepare(sampleRate, readSettings());
        setLatencySamples(static_cast<int>(engine.latency()));
    }

    void reset() override { engine.reset(readSettings()); }

    void processBlock(juce::AudioBuffer<float>& buffer, juce::MidiBuffer&) override { render(buffer, false); }
    void processBlock(juce::AudioBuffer<double>& buffer, juce::MidiBuffer&) override { render(buffer, false); }
    void processBlockBypassed(juce::AudioBuffer<float>& buffer, juce::MidiBuffer&) override { render(buffer, true); }
    void processBlockBypassed(juce::AudioBuffer<double>& buffer, juce::MidiBuffer&) override { render(buffer, true); }

private:
    [[nodiscard]] Settings readSettings() const noexcept
    {
        return {value(threshold), value(ratio), value(attack), value(release), value(knee), value(makeup), value(lookahead),
                value(mix) * 0.01, value(stereoLink) * 0.01, value(sideHighPass), value(sideLowPass),
                on(autoRelease), on(detectorMode), on(topology), on(source) && getChannelCountOfBus(true, 1) > 0,
                on(listen), on(bypass)};
    }

    template <class T>
    void render(juce::AudioBuffer<T>& buffer, bool hostBypass) noexcept
    {
        juce::ScopedNoDenormals noDenormals;
        const auto main = getBusBuffer(buffer, true, 0);
        auto output = getBusBuffer(buffer, false, 0);
        if (main.getNumChannels() == 0 || output.getNumChannels() == 0)
            return;
        const auto side = getBusBuffer(buffer, true, 1);
        auto settings = readSettings();
        settings.bypass |= hostBypass;
        settings.external &= side.getNumChannels() > 0;
        engine.update(settings);
        const auto get = [](const juce::AudioBuffer<T>& audio, int channel, int sample) {
            const auto value = static_cast<double>(audio.getSample(channel, sample));
            return std::clamp(dsp::finiteSample(value), -1e12, 1e12);
        };
        float gr{};
        for (int i = 0; i < output.getNumSamples(); ++i) {
            const auto primary = dsp::Stereo<double>{get(main, 0, i), get(main, main.getNumChannels() - 1, i)};
            const auto aux = side.getNumChannels() == 0 ? Engine::Stereo{}
                : Engine::Stereo{get(side, 0, i), get(side, side.getNumChannels() - 1, i)};
            const auto processed = engine.process(primary, aux);
            output.setSample(0, i, static_cast<T>(dsp::finiteSample(processed.first)));
            if (output.getNumChannels() > 1)
                output.setSample(1, i, static_cast<T>(dsp::finiteSample(processed.second)));
            gr = std::max(gr, static_cast<float>(engine.gainReductionDb()));
        }
        auto previous = reduction.load(std::memory_order_relaxed);
        if (gr > previous)
            reduction.compare_exchange_strong(previous, gr, std::memory_order_relaxed);
    }

    Engine engine;
    std::atomic<float> reduction{};
};

} // namespace
} // namespace vstifx::compressor

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter() { return new vstifx::compressor::Processor(); }
