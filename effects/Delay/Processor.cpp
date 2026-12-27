#include "Delay.h"
#include "Parameters.h"
#include "dsp/JuceStereo.h"
#include "gui/ParameterPanel.h"
#include "gui/EffectPresets.h"
#include "parameters/EffectProcessor.h"

#include <utility>

namespace vstifx::delay {
namespace {

juce::NormalisableRange<float> delayRange(const ParameterSpec& spec)
{
    if (spec.scale != Scale::logarithmic)
        return makeRange(spec);

    // Keep the existing log law and physical state format. Float intermediate
    // rounding in the inverse/forward conversion can move the fractional tap
    // when APVTS restores a saved physical value.
    return {spec.minimum, spec.maximum,
            [](float min, float max, float normalized) {
                const double low = min;
                return static_cast<float>(low * std::pow(max / low, normalized));
            },
            [](float min, float max, float value) {
                const double low = min;
                return static_cast<float>(std::log(value / low) / std::log(max / low));
            }};
}

class Processor final : public EffectProcessor {
public:
    Processor()
        : EffectProcessor(BusesProperties().withInput("Input", juce::AudioChannelSet::stereo(), true)
                                           .withOutput("Output", juce::AudioChannelSet::stereo(), true),
                          "VSTi-FX Delay", "VSTiFXDelay", parameterSpecs(),
                          makeLayout(parameterSpecs(), delayRange)) {}

    juce::AudioProcessorEditor* createEditor() override
    {
        return new gui::ParameterPanel(*this, state, undo, parameterSpecs(), {
            "Output", 1.0f, [this] { return peak.exchange(0, std::memory_order_relaxed); }, {}, true},
            nullptr, 0, gui::effectPresets(*this, {
                {"Digital", "Flat Stereo", {}},
                {"Digital", "Dotted Ping-Pong", {{"routing", 2}, {"sync", 1}, {"division", 4}, {"feedback_pct", 45}}},
                {"Tape", "Warm Slap", {{"model", 1}, {"routing", 0}, {"time_ms", 120}, {"feedback_pct", 16}, {"high_cut_hz", 4200}}}
            }));
    }

    double getTailLengthSeconds() const override
    {
        if (on(freeze))
            return std::numeric_limits<double>::infinity();
        const auto period = timeSeconds.load(std::memory_order_relaxed);
        const auto repeats = std::ceil(std::log(0.001) / std::log(std::max(0.001, value(feedback) * 0.01)));
        return period * (1 + repeats);
    }

    void prepareToPlay(double rate, int) override
    {
        engine.prepare(rate, settings());
        startPending = true;
    }

    void reset() override
    {
        engine.reset(settings());
        startPending = true;
    }
    void processBlock(juce::AudioBuffer<float>& buffer, juce::MidiBuffer&) override { render(buffer, false); }
    void processBlock(juce::AudioBuffer<double>& buffer, juce::MidiBuffer&) override { render(buffer, false); }
    void processBlockBypassed(juce::AudioBuffer<float>& buffer, juce::MidiBuffer&) override { render(buffer, true); }
    void processBlockBypassed(juce::AudioBuffer<double>& buffer, juce::MidiBuffer&) override { render(buffer, true); }

private:
    [[nodiscard]] Settings settings() const noexcept
    {
        auto milliseconds = value(time);
        if (on(sync)) {
            double bpm = 120;
            if (const auto* host = getPlayHead()) {
                if (const auto position = host->getPosition()) {
                    if (const auto tempo = position->getBpm(); tempo && std::isfinite(*tempo) && *tempo > 0)
                        bpm = *tempo;
                }
            }
            milliseconds = std::clamp(60000 * beatDivisions[static_cast<std::size_t>(value(division))] / bpm, 1.0, 8000.0);
        }
        return {static_cast<int>(value(routing)), milliseconds, value(spread) * 0.01, value(feedback) * 0.01,
                value(cross) * 0.01, value(lowCut), value(highCut), value(modulation) * 0.01, value(rate),
                value(ducking), value(mix) * 0.01, on(model), on(freeze), on(bypass)};
    }

    template <class T>
    void render(juce::AudioBuffer<T>& buffer, bool hostBypass) noexcept
    {
        auto controls = settings();
        controls.bypass |= hostBypass;
        if (std::exchange(startPending, false))
            engine.initialiseControls(controls);
        else
            engine.update(controls);
        timeSeconds.store(std::min(8.0, controls.milliseconds * 0.001 * (1 + std::max(0.0, controls.spread))),
                          std::memory_order_relaxed);
        dsp::offerPeak(peak, dsp::renderStereo(buffer, getMainBusNumOutputChannels(),
            [this](auto frame) { return engine.process(frame); }));
    }

    Engine engine;
    bool startPending{true};
    std::atomic<float> peak{};
    std::atomic<double> timeSeconds{0.375};
};

} // namespace
} // namespace vstifx::delay

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter() { return new vstifx::delay::Processor(); }
