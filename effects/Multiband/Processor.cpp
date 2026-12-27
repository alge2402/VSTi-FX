#include "Parameters.h"
#include "dsp/JuceStereo.h"
#include "gui/EffectPresets.h"
#include "gui/ParameterPanel.h"

namespace vstifx::multiband {
namespace {

class Processor final : public EffectProcessor {
public:
    Processor()
        : EffectProcessor(BusesProperties().withInput("Input", juce::AudioChannelSet::stereo(), true)
                                           .withOutput("Output", juce::AudioChannelSet::stereo(), true)
                                           .withInput("Sidechain", juce::AudioChannelSet::stereo(), false),
                          "VSTi-FX Multiband", "VSTiFXMultiband", parameterSpecs()) {}

    juce::AudioProcessorEditor* createEditor() override
    {
        return new gui::ParameterPanel(*this, state, undo, parameterSpecs(), {
            "Gain reduction", 36.0f,
            [this] {
                for (std::size_t i = 0; i < meters.size(); ++i)
                    displayed[i] = std::max(meters[i].exchange(0, std::memory_order_relaxed), displayed[i] * 0.84f);
                return *std::max_element(displayed.begin(), displayed.end());
            },
            [this] {
                juce::String values;
                const auto n = static_cast<std::size_t>(value(bandCount)) + 2;
                for (std::size_t i = 0; i < n; ++i)
                    values += (i > 0 ? "   " : "") + juce::String(static_cast<int>(i + 1)) + "  " + juce::String(displayed[i], 1);
                return values;
            }}, nullptr, 0, gui::effectPresets(*this, {{"Mixing", "Flat Split", {}},
                {"Mixing", "Bass Control", {{"band1_ratio", 3}, {"band1_threshold_db", -25}, {"crossover_1_hz", 155}}},
                {"Mixing", "Wideband Balance", {{"bands", 2}, {"band1_ratio", 2}, {"band2_ratio", 1.8},
                    {"band3_ratio", 1.6}, {"band4_ratio", 2.2}}}}));
    }

    bool isBusesLayoutSupported(const BusesLayout& layout) const override
    {
        if (!monoOrStereo(layout))
            return false;
        const auto sidechain = layout.inputBuses.getReference(1);
        return sidechain.isDisabled() || sidechain == juce::AudioChannelSet::mono() || sidechain == juce::AudioChannelSet::stereo();
    }

    void prepareToPlay(double rate, int) override { sampleRate = rate; reset(); }
    void reset() override { engine.prepare(sampleRate, settings()); }
    void processBlock(juce::AudioBuffer<float>& buffer, juce::MidiBuffer&) override { render(buffer, false); }
    void processBlock(juce::AudioBuffer<double>& buffer, juce::MidiBuffer&) override { render(buffer, false); }
    void processBlockBypassed(juce::AudioBuffer<float>& buffer, juce::MidiBuffer&) override { render(buffer, true); }
    void processBlockBypassed(juce::AudioBuffer<double>& buffer, juce::MidiBuffer&) override { render(buffer, true); }

private:
    [[nodiscard]] Settings settings() const noexcept
    {
        Settings result;
        result.count = static_cast<std::size_t>(value(bandCount)) + 2;
        for (std::size_t i = 0; i < result.crossover.size(); ++i)
            result.crossover[i] = value(crossover1 + i);
        result.link = value(stereoLink) * 0.01;
        result.external = on(source) && getChannelCountOfBus(true, 1) > 0;
        result.bypass = on(bypass);
        for (std::size_t i = 0; i < result.bands.size(); ++i) {
            const auto idx = bandIndex(i, threshold);
            result.bands[i] = {value(idx + threshold), value(idx + ratio), value(idx + attack), value(idx + release),
                value(idx + makeup), value(idx + expansion), on(idx + solo), on(idx + mute)};
        }
        return result;
    }

    template <class T>
    void render(juce::AudioBuffer<T>& buffer, bool hostBypass) noexcept
    {
        juce::ScopedNoDenormals noDenormals;
        auto controls = settings();
        controls.bypass |= hostBypass;
        engine.update(controls);
        const auto main = getBusBuffer(buffer, true, 0);
        const auto sidechain = getBusBuffer(buffer, true, 1);
        auto output = getBusBuffer(buffer, false, 0);
        if (main.getNumChannels() == 0 || output.getNumChannels() == 0)
            return;
        const auto sample = [](T v) { return std::clamp(dsp::finiteSample(static_cast<double>(v)), -1e12, 1e12); };
        std::array<float, maximumBands> reduction{};
        for (int i = 0; i < output.getNumSamples(); ++i) {
            const auto input = Engine::Stereo{sample(main.getSample(0, i)), sample(main.getSample(main.getNumChannels() - 1, i))};
            const auto key = sidechain.getNumChannels() == 0 ? Engine::Stereo{} : Engine::Stereo{
                sample(sidechain.getSample(0, i)), sample(sidechain.getSample(sidechain.getNumChannels() - 1, i))};
            const auto result = engine.process(input, key);
            output.setSample(0, i, static_cast<T>(dsp::finiteSample(result.first)));
            if (output.getNumChannels() > 1)
                output.setSample(1, i, static_cast<T>(dsp::finiteSample(result.second)));
            for (std::size_t band = 0; band < reduction.size(); ++band)
                reduction[band] = std::max(reduction[band], static_cast<float>(engine.readings[band]));
        }
        for (std::size_t i = 0; i < meters.size(); ++i)
            dsp::offerPeak(meters[i], reduction[i]);
    }

    Engine engine;
    double sampleRate{48000};
    std::array<std::atomic<float>, maximumBands> meters{};
    std::array<float, maximumBands> displayed{};
};

} // namespace
} // namespace vstifx::multiband

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter() { return new vstifx::multiband::Processor(); }
