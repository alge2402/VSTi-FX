#pragma once

#include "dsp/Metering.h"

namespace vstifx::limiter {

struct Settings {
    double ceiling{-1.0}, input{}, lookahead{5.0}, release{110.0}, link{1.0};
    int factor{4};
    bool truePeak{true}, autoRelease{}, bypass{};

    bool operator==(const Settings&) const = default;
};

class Engine {
public:
    using Stereo = dsp::Stereo<double>;

    void prepare(double rate, const Settings& initial)
    {
        sampleRate = rate;
        maximumLead = static_cast<std::size_t>(std::ceil(0.02 * rate));
        for (auto& channel : channels) {
            channel.dry.prepare(latency());
            channel.driven.prepare(latency());
            channel.samplePeak.prepare(dsp::TruePeak::latency);
            channel.history.prepare(maximumLead);
            channel.alignedPeak.prepare(maximumLead);
            channel.loudness.prepare(rate);
        }
        energy.prepare(static_cast<std::size_t>(std::llround(0.4 * rate)));
        reset(initial);
    }

    void reset(const Settings& initial) noexcept
    {
        for (auto& channel : channels) {
            channel.dry.reset();
            channel.driven.reset();
            channel.samplePeak.reset();
            channel.history.reset();
            channel.alignedPeak.reset();
            channel.detector.reset();
            channel.outputMeter.reset();
            channel.loudness.reset();
            channel.gain = 1.0;
        }
        energy.reset();
        lastGain = 1.0;
        lastTruePeak = 0.0;
        gain.prepare(sampleRate, 0.008, dsp::gainFromDb(initial.input));
        ceiling.prepare(sampleRate, 0.008, dsp::gainFromDb(initial.ceiling));
        link.prepare(sampleRate, 0.008, initial.link);
        active.prepare(sampleRate, 0.008, initial.bypass ? 0.0 : 1.0);
        look.prepare(sampleRate, 0.02, initial.lookahead * sampleRate / 1000.0);
        update(initial, true);
    }

    void update(const Settings& next, bool force = false) noexcept
    {
        if (!force && next == settings)
            return;
        if (force || next.release != settings.release) {
            hold = releaseCoefficient(next.release);
            fast = releaseCoefficient(std::max(10.0, next.release * 0.25));
            slow = releaseCoefficient(next.release * 2.4);
        }
        gain.setTarget(dsp::gainFromDb(next.input));
        ceiling.setTarget(dsp::gainFromDb(next.ceiling));
        link.setTarget(next.link);
        active.setTarget(next.bypass ? 0.0 : 1.0);
        look.setTarget(next.lookahead * sampleRate / 1000.0);
        settings = next;
    }

    [[nodiscard]] std::size_t latency() const noexcept { return maximumLead + dsp::TruePeak::latency; }
    [[nodiscard]] double gainReductionDb() const noexcept { return -20 * std::log10(std::max(1e-12, lastGain)); }
    [[nodiscard]] double appliedGain() const noexcept { return lastGain; }
    [[nodiscard]] double momentaryLufs() const noexcept { return dsp::loudnessDb(energy.mean()); }
    [[nodiscard]] double truePeak() const noexcept { return lastTruePeak; }

    [[nodiscard]] Stereo process(Stereo input, bool mono) noexcept
    {
        const auto drive = gain.next(), cap = ceiling.next(), blend = active.next(), stereoLink = link.next();
        // Small tolerance for interpolation error and changing gain envelopes.
        const auto detectionCeiling = cap * (settings.truePeak ? 0.9885530947 : 1.0);
        const auto lookahead = std::min(maximumLead, static_cast<std::size_t>(std::llround(look.next())));
        const std::array<double, 2> inputs{input.first, input.second};
        std::array<double, 2> dry{}, driven{}, peaks{}, aligned{}, output{};
        const auto channelCount = mono ? 1u : 2u;
        for (std::size_t i = 0; i < channelCount; ++i) {
            auto& channel = channels[i];
            const auto v = inputs[i] * drive;
            dry[i] = channel.dry.process(inputs[i], latency());
            driven[i] = channel.driven.process(v, latency());
            const auto samplePeak = channel.samplePeak.process(std::abs(v), dsp::TruePeak::latency);
            const auto reconstructed = channel.detector.process(v, settings.factor);
            peaks[i] = channel.history.process(settings.truePeak ? reconstructed : samplePeak, maximumLead - lookahead);
            // The interval aligned to the current output enforces a ceiling even with zero lookahead.
            const auto alignedPeak = channel.alignedPeak.process(settings.truePeak ? reconstructed : samplePeak, maximumLead);
            aligned[i] = std::max(alignedPeak, std::abs(driven[i]));
        }
        const auto linkedPeak = std::max(peaks[0], peaks[1]);
        const auto linkedAligned = std::max(aligned[0], aligned[1]);
        double weighted{};
        lastGain = 1.0;
        lastTruePeak = 0;
        for (std::size_t i = 0; i < channelCount; ++i) {
            auto& channel = channels[i];
            const auto peak = std::max(std::lerp(peaks[i], linkedPeak, stereoLink),
                                       std::lerp(aligned[i], linkedAligned, stereoLink));
            const auto target = detectionCeiling / std::max(peak, detectionCeiling);
            const auto recovery = settings.autoRelease
                ? std::lerp(fast, slow, std::clamp((1.0 - channel.gain) * 2.0, 0.0, 1.0)) : hold;
            channel.gain = std::min(std::lerp(channel.gain, 1.0, recovery), target);
            lastGain = std::min(lastGain, channel.gain);
            const auto limited = std::clamp(driven[i] * channel.gain, -cap, cap);
            output[i] = std::lerp(dry[i], limited, blend);
            lastTruePeak = std::max(lastTruePeak, channel.outputMeter.process(output[i]));
            const auto emphasis = channel.loudness.process(output[i]);
            weighted += emphasis * emphasis;
        }
        energy.push(weighted);
        return {output[0], mono ? output[0] : output[1]};
    }

private:
    struct Channel {
        dsp::DelayLine<double> dry, driven, samplePeak, history, alignedPeak;
        dsp::TruePeak detector, outputMeter;
        dsp::LoudnessWeighting loudness;
        double gain{1.0};
    };

    [[nodiscard]] double releaseCoefficient(double ms) const noexcept { return -std::expm1(-1000 / (ms * sampleRate)); }

    Settings settings;
    std::array<Channel, 2> channels;
    dsp::PowerWindow energy;
    dsp::LinearSmoother<double> gain, ceiling, link, active, look;
    double sampleRate{48000}, hold{}, fast{}, slow{}, lastGain{1.0}, lastTruePeak{};
    std::size_t maximumLead{};
};

} // namespace vstifx::limiter
