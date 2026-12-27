#include "Parameters.h"
#include "dsp/JuceStereo.h"
#include "gui/EffectPresets.h"
#include "gui/ParameterPanel.h"

namespace vstifx::gate {
namespace {

class Processor final : public EffectProcessor {
public:
    Processor()
        : EffectProcessor(BusesProperties().withInput("Input", juce::AudioChannelSet::stereo(), true)
                                           .withOutput("Output", juce::AudioChannelSet::stereo(), true)
                                           .withInput("Sidechain", juce::AudioChannelSet::stereo(), false),
                          "VSTi-FX Gate", "VSTiFXGate", parameterSpecs()) {}

    juce::AudioProcessorEditor* createEditor() override
    {
        return new gui::ParameterPanel(*this, state, undo, parameterSpecs(), {
            "Attenuation", 60.0f, [this] { return meter.exchange(0, std::memory_order_relaxed); }, {}},
            nullptr, 0, gui::effectPresets(*this, {{"Dynamics", "Noise Gate", {}},
                {"Dynamics", "Floor Expander", {{"mode", 1}, {"threshold_db", -38}, {"range_db", 28}, {"ratio", 2.4}}},
                {"Rhythm", "Four on the Floor", {{"mode", 2}, {"attack_ms", 1.5}, {"release_ms", 22}, {"range_db", 90}}}}));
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
        auto controls = Settings{static_cast<Mode>(static_cast<int>(value(mode))), value(threshold), value(attack),
            value(hold), value(release), value(hysteresis), value(range), value(ratio), value(hpf), value(lpf),
            initialPattern, on(source) && getChannelCountOfBus(true, 1) > 0, on(bypass)};
        for (std::size_t i = 0; i < controls.pattern.size(); ++i)
            controls.pattern[i] = on(patternStart + i);
        return controls;
    }

    void prepareBlock(const Settings& controls) noexcept
    {
        double position{}, bpm = 120, quarterNotesPerBar = 4;
        bool synced = false, playing = true;
        if (controls.mode == Mode::rhythm) {
            if (const auto* host = getPlayHead()) {
                if (const auto info = host->getPosition()) {
                    if (const auto tempo = info->getBpm(); tempo && std::isfinite(*tempo) && *tempo > 0)
                        bpm = *tempo;
                    if (const auto ppq = info->getPpqPosition(); ppq && std::isfinite(*ppq)) {
                        synced = true;
                        position = *ppq;
                        playing = info->getIsPlaying();
                    }
                    if (const auto signature = info->getTimeSignature(); signature && signature->numerator > 0 && signature->denominator > 0)
                        quarterNotesPerBar = 4.0 * signature->numerator / signature->denominator;
                }
            }
        }
        const auto duration = quarterNotesPerBar * 0.5 * (1 << static_cast<int>(value(division)));
        engine.startBlock(controls, position / duration, playing ? bpm / (60 * duration * sampleRate) : 0, synced);
    }

    template <class T>
    void render(juce::AudioBuffer<T>& buffer, bool hostBypass) noexcept
    {
        juce::ScopedNoDenormals noDenormals;
        auto controls = settings();
        controls.bypass |= hostBypass;
        prepareBlock(controls);
        auto output = getBusBuffer(buffer, false, 0);
        const auto key = getBusBuffer(buffer, true, controls.external ? 1 : 0);
        if (key.getNumChannels() == 0)
            return;
        double minimumGain{1};
        for (int i = 0; i < output.getNumSamples(); ++i) {
            const auto first = dsp::finiteSample(static_cast<double>(key.getSample(0, i)));
            const auto last = dsp::finiteSample(static_cast<double>(key.getSample(key.getNumChannels() - 1, i)));
            const auto factor = engine.process({first, last});
            minimumGain = std::min(factor, minimumGain);
            for (int c = 0; c < output.getNumChannels(); ++c)
                output.setSample(c, i, dsp::finiteSample(output.getSample(c, i)) * static_cast<T>(factor));
        }
        dsp::offerPeak(meter, static_cast<float>(-20 * std::log10(std::max(1e-6, minimumGain))));
    }

    Engine engine;
    std::atomic<float> meter{};
    double sampleRate{48000};
};

} // namespace
} // namespace vstifx::gate

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter() { return new vstifx::gate::Processor(); }
