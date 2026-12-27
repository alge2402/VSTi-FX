#include "Parameters.h"
#include "Shapers.h"
#include "dsp/JuceStereo.h"
#include "gui/EffectPresets.h"
#include "gui/ParameterPanel.h"

#include <juce_dsp/juce_dsp.h>

namespace vstifx::saturation {
namespace {

class Processor final : public EffectProcessor {
public:
    Processor()
        : EffectProcessor(BusesProperties().withInput("Input", juce::AudioChannelSet::stereo(), true)
                                           .withOutput("Output", juce::AudioChannelSet::stereo(), true),
                          "VSTi-FX Saturation", "VSTiFXSaturation", parameterSpecs()) {}

    juce::AudioProcessorEditor* createEditor() override
    {
        return new gui::ParameterPanel(*this, state, undo, parameterSpecs(), {
            "Output", 1.0f, [this] { return peak.exchange(0, std::memory_order_relaxed); }, {}, true},
            nullptr, 0, gui::effectPresets(*this, {{"Analog", "Tube Colour", {}},
                {"Analog", "Tape on Drums", {{"model", 1}, {"drive_db", 12}, {"mix_pct", 65}, {"compensate", 1}}},
                {"Clipping", "Hard Peak Shaping", {{"model", 4}, {"oversampling", 3}, {"drive_db", 2}}}}));
    }

    void prepareToPlay(double rate, int blockSize) override
    {
        sampleRate = rate;
        chunkSize = std::clamp(blockSize, 1, 4096);
        scratch.setSize(2, chunkSize);
        dryScratch.setSize(2, chunkSize);
        std::size_t maximumLatency{};
        for (std::size_t i = 1; i < pipes.size(); ++i) {
            auto& pipe = pipes[i];
            pipe.oversampler = std::make_unique<juce::dsp::Oversampling<double>>(2, i,
                juce::dsp::Oversampling<double>::filterHalfBandFIREquiripple, true, true);
            pipe.oversampler->initProcessing(static_cast<std::size_t>(chunkSize));
            pipe.latency = static_cast<std::size_t>(std::llround(pipe.oversampler->getLatencyInSamples()));
            maximumLatency = std::max(maximumLatency, pipe.latency);
        }
        for (auto& pipe : pipes) {
            pipe.padding = maximumLatency - pipe.latency;
            for (auto& channel : pipe.align)
                channel.prepare(pipe.padding);
        }
        dryLatency = maximumLatency;
        for (auto& channel : dryDelay)
            channel.prepare(maximumLatency);
        setLatencySamples(static_cast<int>(maximumLatency));
        reset();
    }

    void reset() override
    {
        for (auto& channel : dryDelay)
            channel.reset();
        for (auto& pipe : pipes)
            pipe.reset();
        channels = {};
        activePipe = static_cast<std::size_t>(value(oversampling));
        const auto selected = static_cast<std::size_t>(value(model));
        for (std::size_t i = 0; i < weights.size(); ++i)
            weights[i].prepare(sampleRate, 0.012, i == selected ? 1.0 : 0.0);
        driveGain.prepare(sampleRate, 0.01, driveLevel());
        offset.prepare(sampleRate, 0.01, value(bias));
        outputGain.prepare(sampleRate, 0.01, dsp::gainFromDb(value(output)));
        makeDown.prepare(sampleRate, 0.015, compensation());
        wet.prepare(sampleRate, 0.01, value(mix) * 0.01);
        cutoff.prepare(sampleRate, 0.014, toneCoefficient());
        blend.prepare(sampleRate, 0.01, on(bypass) ? 0.0 : 1.0);
        lastBlend = on(bypass) ? 0.0 : 1.0;
        dcFactor = std::exp(-2 * std::numbers::pi * 8 / sampleRate);
    }

    void processBlock(juce::AudioBuffer<float>& buffer, juce::MidiBuffer&) override { render(buffer, false); }
    void processBlock(juce::AudioBuffer<double>& buffer, juce::MidiBuffer&) override { render(buffer, false); }
    void processBlockBypassed(juce::AudioBuffer<float>& buffer, juce::MidiBuffer&) override { render(buffer, true); }
    void processBlockBypassed(juce::AudioBuffer<double>& buffer, juce::MidiBuffer&) override { render(buffer, true); }

private:
    struct Pipe {
        std::unique_ptr<juce::dsp::Oversampling<double>> oversampler;
        std::array<dsp::DelayLine<double>, 2> align;
        std::size_t latency{}, padding{};
        void reset() noexcept
        {
            if (oversampler)
                oversampler->reset();
            for (auto& channel : align)
                channel.reset();
        }
    };

    struct ToneChannel { double lastInput{}, lastOutput{}, lowPass{}; };

    [[nodiscard]] double driveLevel() const noexcept { return dsp::gainFromDb(value(input) + value(drive)); }
    [[nodiscard]] double compensation() const noexcept { return on(compensate) ? 1 / std::sqrt(std::max(1.0, driveLevel())) : 1.0; }
    [[nodiscard]] double toneCoefficient() const noexcept
    {
        return -std::expm1(-2 * std::numbers::pi * std::min(value(tone), 0.475 * sampleRate) / sampleRate);
    }

    void saturate(juce::dsp::AudioBlock<double> block, std::size_t factor) noexcept
    {
        double inputGain{}, biasValue{}, baseline{};
        std::array<double, 6> weightsNow{};
        for (std::size_t i = 0; i < block.getNumSamples(); ++i) {
            if (i % factor == 0) {
                inputGain = driveGain.next();
                biasValue = offset.next();
                baseline = 0;
                for (std::size_t mode = 0; mode < weights.size(); ++mode) {
                    weightsNow[mode] = weights[mode].next();
                    if (weightsNow[mode] > 0)
                        baseline += weightsNow[mode] * shape(static_cast<Shape>(mode), biasValue);
                }
            }
            for (std::size_t channel = 0; channel < 2; ++channel) {
                auto* samples = block.getChannelPointer(channel);
                const auto driven = std::clamp(samples[i] * inputGain + biasValue, -1e12, 1e12);
                double result{};
                for (std::size_t mode = 0; mode < weightsNow.size(); ++mode)
                    if (weightsNow[mode] > 0)
                        result += weightsNow[mode] * shape(static_cast<Shape>(mode), driven);
                samples[i] = dsp::finiteSample(result - baseline);
            }
        }
    }

    double colour(double sample, std::size_t channel, double pole) noexcept
    {
        auto& state = channels[channel];
        const auto dc = dsp::finiteSample(sample - state.lastInput + dcFactor * state.lastOutput);
        state.lastInput = sample;
        state.lastOutput = dc;
        state.lowPass = dsp::finiteSample(std::lerp(state.lowPass, dc, pole));
        return state.lowPass;
    }

    template <class T>
    void render(juce::AudioBuffer<T>& buffer, bool hostBypass) noexcept
    {
        if (buffer.getNumChannels() == 0 || chunkSize == 0)
            return;
        juce::ScopedNoDenormals noDenormals;
        const auto selected = static_cast<std::size_t>(value(model));
        const auto requested = static_cast<std::size_t>(value(oversampling));
        driveGain.setTarget(driveLevel());
        offset.setTarget(value(bias));
        outputGain.setTarget(dsp::gainFromDb(value(output)));
        makeDown.setTarget(compensation());
        wet.setTarget(value(mix) * 0.01);
        cutoff.setTarget(toneCoefficient());
        for (std::size_t i = 0; i < weights.size(); ++i)
            weights[i].setTarget(i == selected ? 1.0 : 0.0);
        const auto bypassed = hostBypass || on(bypass);
        const auto mono = getMainBusNumOutputChannels() == 1 || buffer.getNumChannels() == 1;
        float maxPeak{};
        for (int start = 0; start < buffer.getNumSamples(); start += chunkSize) {
            if (requested != activePipe && lastBlend == 0.0) {
                activePipe = requested;
                pipes[activePipe].reset();
                channels = {};
            }
            blend.setTarget(bypassed || requested != activePipe ? 0.0 : 1.0);
            const auto count = std::min(chunkSize, buffer.getNumSamples() - start);
            auto block = juce::dsp::AudioBlock<double>(scratch).getSubBlock(0, static_cast<std::size_t>(count));
            for (std::size_t channel = 0; channel < 2; ++channel) {
                const auto source = mono ? 0 : static_cast<int>(channel);
                auto* samples = block.getChannelPointer(channel);
                auto* dry = dryScratch.getWritePointer(static_cast<int>(channel));
                for (int i = 0; i < count; ++i) {
                    const auto input = static_cast<double>(buffer.getSample(source, start + i));
                    samples[i] = std::clamp(dsp::finiteSample(input), -1e12, 1e12);
                    dry[i] = dryDelay[channel].process(samples[i], dryLatency);
                }
            }
            auto& pipe = pipes[activePipe];
            if (pipe.oversampler) {
                auto up = pipe.oversampler->processSamplesUp(block);
                saturate(up, pipe.oversampler->getOversamplingFactor());
                pipe.oversampler->processSamplesDown(block);
            } else {
                saturate(block, 1);
            }
            for (int i = 0; i < count; ++i) {
                const auto mixed = wet.next(), trim = outputGain.next(), pole = cutoff.next(), down = makeDown.next();
                lastBlend = blend.next();
                for (std::size_t channel = 0; channel < (mono ? 1u : 2u); ++channel) {
                    const auto delayed = pipe.align[channel].process(block.getSample(static_cast<int>(channel), i), pipe.padding);
                    const auto wetValue = colour(delayed, channel, pole) * down;
                    const auto dry = dryScratch.getSample(static_cast<int>(channel), i);
                    const auto result = std::lerp(dry, std::lerp(dry, wetValue, mixed) * trim, lastBlend);
                    buffer.setSample(static_cast<int>(channel), start + i, static_cast<T>(dsp::finiteSample(result)));
                    maxPeak = std::max(maxPeak, static_cast<float>(std::abs(result)));
                }
            }
        }
        dsp::offerPeak(peak, maxPeak);
    }

    juce::AudioBuffer<double> scratch, dryScratch;
    std::array<Pipe, 4> pipes;
    std::array<dsp::DelayLine<double>, 2> dryDelay;
    std::array<ToneChannel, 2> channels;
    std::array<dsp::LinearSmoother<double>, 6> weights;
    dsp::LinearSmoother<double> driveGain, offset, outputGain, makeDown, wet, cutoff, blend;
    std::size_t activePipe{}, dryLatency{};
    double sampleRate{48000}, dcFactor{}, lastBlend{};
    int chunkSize{};
    std::atomic<float> peak{};
};

} // namespace
} // namespace vstifx::saturation

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter() { return new vstifx::saturation::Processor(); }
