#include "Limiter.h"
#include "Parameters.h"
#include "gui/ParameterPanel.h"
#include "gui/EffectPresets.h"
#include "parameters/EffectProcessor.h"

namespace vstifx::limiter {
namespace {

class Processor final : public EffectProcessor {
public:
    Processor()
        : EffectProcessor(BusesProperties().withInput("Input", juce::AudioChannelSet::stereo(), true)
                                           .withOutput("Output", juce::AudioChannelSet::stereo(), true),
                          "VSTi-FX Limiter", "VSTiFXLimiter", parameterSpecs()) {}

    juce::AudioProcessorEditor* createEditor() override
    {
        return new gui::ParameterPanel(*this, state, undo, parameterSpecs(), {
            "Gain reduction", 36.0f,
            [this] { return reduction.exchange(0, std::memory_order_relaxed); },
            [this] {
                const auto db = juce::Decibels::gainToDecibels(truePeak.exchange(0, std::memory_order_relaxed), -120.0f);
                return juce::String(db, 1) + " dBTP    "
                    + juce::String(lufs.load(std::memory_order_relaxed), 1) + " LUFS-M";
            }}, nullptr, 0, gui::effectPresets(*this, {
                {"Mastering", "True Peak -1 dB", {}},
                {"Mastering", "Broadcast Headroom", {{"ceiling_db", -2}, {"oversampling", 2}, {"auto_release", 1}}},
                {"Mixing", "Sample Peak Safety", {{"mode", 0}, {"release_ms", 70}, {"lookahead_ms", 4}}}
            }));
    }

    void prepareToPlay(double rate, int) override
    {
        engine.prepare(rate, settings());
        setLatencySamples(static_cast<int>(engine.latency()));
    }

    void reset() override { engine.reset(settings()); }
    void processBlock(juce::AudioBuffer<float>& buffer, juce::MidiBuffer&) override { render(buffer, false); }
    void processBlock(juce::AudioBuffer<double>& buffer, juce::MidiBuffer&) override { render(buffer, false); }
    void processBlockBypassed(juce::AudioBuffer<float>& buffer, juce::MidiBuffer&) override { render(buffer, true); }
    void processBlockBypassed(juce::AudioBuffer<double>& buffer, juce::MidiBuffer&) override { render(buffer, true); }

private:
    [[nodiscard]] Settings settings() const noexcept
    {
        return {value(ceiling), value(input), value(lookahead), value(release), value(link) * 0.01,
                2 << static_cast<int>(value(oversampling)), on(mode), on(autoRelease), on(bypass)};
    }

    template <class T>
    void render(juce::AudioBuffer<T>& buffer, bool hostBypass) noexcept
    {
        if (buffer.getNumChannels() == 0)
            return;
        juce::ScopedNoDenormals noDenormals;
        auto controls = settings();
        controls.bypass |= hostBypass;
        engine.update(controls);
        const auto clean = [](T sample) { return std::clamp(dsp::finiteSample(static_cast<double>(sample)), -1e12, 1e12); };
        const auto mono = getMainBusNumOutputChannels() == 1 || buffer.getNumChannels() == 1;
        auto* left = buffer.getWritePointer(0);
        auto* right = mono ? nullptr : buffer.getWritePointer(1);
        double peak{}, minimumGain{1.0};
        for (int i = 0; i < buffer.getNumSamples(); ++i) {
            const auto v = clean(left[i]);
            const auto frame = engine.process({v, right ? clean(right[i]) : v}, mono);
            left[i] = static_cast<T>(dsp::finiteSample(frame.first));
            if (right)
                right[i] = static_cast<T>(dsp::finiteSample(frame.second));
            peak = std::max(peak, engine.truePeak());
            minimumGain = std::min(minimumGain, engine.appliedGain());
        }
        const auto updateMaximum = [](std::atomic<float>& meter, float reading) {
            auto previous = meter.load(std::memory_order_relaxed);
            if (reading > previous)
                meter.compare_exchange_strong(previous, reading, std::memory_order_relaxed);
        };
        updateMaximum(reduction, static_cast<float>(-20 * std::log10(std::max(1e-12, minimumGain))));
        updateMaximum(truePeak, static_cast<float>(peak));
        lufs.store(static_cast<float>(engine.momentaryLufs()), std::memory_order_relaxed);
    }

    Engine engine;
    std::atomic<float> reduction{}, truePeak{}, lufs{-120.0f};
};

} // namespace
} // namespace vstifx::limiter

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter() { return new vstifx::limiter::Processor(); }
