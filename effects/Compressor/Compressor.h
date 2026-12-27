#pragma once

#include "dsp/Biquad.h"
#include <array>

namespace vstifx::compressor {

struct Settings {
    double threshold{-18}, ratio{4}, attack{10}, release{110}, knee{6}, makeup{}, lookahead{2},
        parallel{1}, link{1}, highPass{20}, lowPass{20000};
    bool autoRelease{}, rms{}, feedback{}, external{}, listen{}, bypass{};

    bool operator==(const Settings&) const = default;
};

[[nodiscard]] inline double reductionDb(double level, double threshold, double slope, double knee) noexcept
{
    const auto over = level - threshold;
    if (knee > 0 && std::abs(over) < knee * 0.5) {
        const auto soft = over + knee * 0.5;
        return slope * soft * soft / (2 * knee);
    }
    return slope * std::max(0.0, over);
}

class Engine {
public:
    using Stereo = dsp::Stereo<double>;

    void prepare(double rate, const Settings& initial)
    {
        sampleRate = rate;
        latencySamples = static_cast<std::size_t>(std::ceil(0.02 * rate));
        for (auto& channel : channels) {
            channel.main.prepare(latencySamples);
            channel.internal.prepare(latencySamples);
            channel.external.prepare(latencySamples);
        }
        detectorSmoothing = coefficient(25);
        filterSmoothing = coefficient(5);
        prepareSmoothers(initial);
        reset(initial);
    }

    void reset(const Settings& initial) noexcept
    {
        for (auto& channel : channels) {
            channel.main.reset();
            channel.internal.reset();
            channel.external.reset();
            channel.filters = {};
            channel.feedbackFilters = {};
            channel.previous = channel.average = channel.reduction = 0;
        }
        prepareSmoothers(initial);
        update(initial, true);
        highCurrent = high;
        lowCurrent = low;
        filterFrames = 0;
        lastReduction = 0;
    }

    [[nodiscard]] std::size_t latency() const noexcept { return latencySamples; }
    [[nodiscard]] double gainReductionDb() const noexcept { return lastReduction; }

    void update(const Settings& next, bool force = false) noexcept
    {
        if (!force && next == settings)
            return;
        const auto highMoved = force || next.highPass != settings.highPass;
        const auto lowMoved = force || next.lowPass != settings.lowPass;
        if (highMoved)
            high = next.highPass <= 20 ? dsp::BiquadCoefficients{}
                : dsp::BiquadCoefficients::design(dsp::FilterType::highPass, sampleRate, next.highPass, 0, 0.707106781);
        if (lowMoved)
            low = next.lowPass >= 20000 ? dsp::BiquadCoefficients{}
                : dsp::BiquadCoefficients::design(dsp::FilterType::lowPass, sampleRate, next.lowPass, 0, 0.707106781);
        if (force || next.attack != settings.attack || next.feedback != settings.feedback)
            attackCoefficient = coefficient(std::max(next.feedback ? 0.6 : 0.1, next.attack));
        if (force || next.release != settings.release) {
            manualRelease = coefficient(next.release);
            quickRelease = coefficient(std::max(10.0, next.release * 0.3));
            slowRelease = coefficient(next.release * 2.8);
        }
        settings = next;
        threshold.setTarget(next.threshold);
        ratio.setTarget(next.ratio);
        knee.setTarget(next.knee);
        makeup.setTarget(dsp::gainFromDb(next.makeup));
        dryWet.setTarget(next.parallel);
        linked.setTarget(next.link);
        listen.setTarget(next.listen ? 1.0 : 0.0);
        active.setTarget(next.bypass ? 0.0 : 1.0);
        source.setTarget(next.external ? 1.0 : 0.0);
        mode.setTarget(next.feedback && !next.external ? 1.0 : 0.0);
        detector.setTarget(next.rms ? 1.0 : 0.0);
        look.setTarget(next.lookahead * sampleRate / 1000);
        if (highMoved || lowMoved)
            filterFrames = static_cast<std::size_t>(0.04 * sampleRate);
    }

    [[nodiscard]] Stereo process(Stereo input, Stereo side) noexcept
    {
        if (filterFrames != 0) {
            highCurrent = highCurrent.towards(high, filterSmoothing);
            lowCurrent = lowCurrent.towards(low, filterSmoothing);
            if (--filterFrames == 0) {
                highCurrent = high;
                lowCurrent = low;
            }
        }
        const auto ahead = static_cast<std::size_t>(std::round(look.next()));
        const auto detectionDelay = latencySamples - std::min(latencySamples, ahead);
        const auto useExternal = source.next(), useFeedback = mode.next(), useRms = detector.next();
        const auto channelLink = linked.next();
        const auto cutoff = threshold.next(), compressionRatio = ratio.next(), kneeWidth = knee.next();
        const auto slope = std::lerp(1 - 1 / compressionRatio, compressionRatio - 1, useFeedback);
        const auto make = makeup.next(), parallel = dryWet.next(), monitor = listen.next(), engage = active.next();
        const std::array<double, 2> main{input.first, input.second}, aux{side.first, side.second};
        std::array<double, 2> delayed{}, filtered{}, levels{}, result{};
        for (std::size_t i = 0; i < channels.size(); ++i) {
            auto& channel = channels[i];
            delayed[i] = channel.main.process(main[i], latencySamples);
            const auto internal = channel.internal.process(main[i], detectionDelay);
            const auto external = channel.external.process(aux[i], detectionDelay);
            filtered[i] = filter(std::lerp(internal, external, useExternal), channel.filters);
            const auto postGain = filter(channel.previous, channel.feedbackFilters);
            const auto magnitude = std::abs(std::lerp(filtered[i], postGain, useFeedback));
            channel.average = std::lerp(channel.average, magnitude * magnitude, detectorSmoothing);
            levels[i] = std::lerp(magnitude, std::sqrt(channel.average), useRms);
        }
        const auto peak = std::max(levels[0], levels[1]);
        lastReduction = 0;
        for (std::size_t i = 0; i < channels.size(); ++i) {
            auto& channel = channels[i];
            const auto level = 20 * std::log10(std::max(1e-12, std::lerp(levels[i], peak, channelLink)));
            const auto target = std::min(80.0, reductionDb(level, cutoff, slope, kneeWidth));
            const auto release = settings.autoRelease
                ? std::lerp(quickRelease, slowRelease, std::clamp(channel.reduction / 15, 0.0, 1.0))
                : manualRelease;
            channel.reduction = std::lerp(channel.reduction, target, target > channel.reduction ? attackCoefficient : release);
            lastReduction = std::max(lastReduction, channel.reduction);
            channel.previous = dsp::finiteSample(delayed[i] * dsp::gainFromDb(-channel.reduction));
            const auto mixed = std::lerp(delayed[i], channel.previous * make, parallel);
            result[i] = std::lerp(delayed[i], std::lerp(mixed, filtered[i], monitor), engage);
        }
        return {result[0], result[1]};
    }

private:
    struct Channel {
        dsp::DelayLine<double> main, internal, external;
        std::array<dsp::Biquad, 2> filters, feedbackFilters;
        double previous{}, average{}, reduction{};
    };

    [[nodiscard]] double coefficient(double milliseconds) const noexcept
    {
        return -std::expm1(-1000 / (sampleRate * milliseconds));
    }

    [[nodiscard]] double filter(double value, std::array<dsp::Biquad, 2>& memory) const noexcept
    {
        return memory[1].process(memory[0].process(value, highCurrent), lowCurrent);
    }

    void prepareSmoothers(const Settings& start) noexcept
    {
        threshold.prepare(sampleRate, 0.012, start.threshold);
        ratio.prepare(sampleRate, 0.012, start.ratio);
        knee.prepare(sampleRate, 0.012, start.knee);
        makeup.prepare(sampleRate, 0.012, dsp::gainFromDb(start.makeup));
        dryWet.prepare(sampleRate, 0.012, start.parallel);
        linked.prepare(sampleRate, 0.012, start.link);
        listen.prepare(sampleRate, 0.008, start.listen ? 1.0 : 0.0);
        active.prepare(sampleRate, 0.008, start.bypass ? 0.0 : 1.0);
        source.prepare(sampleRate, 0.008, start.external ? 1.0 : 0.0);
        mode.prepare(sampleRate, 0.012, start.feedback && !start.external ? 1.0 : 0.0);
        detector.prepare(sampleRate, 0.012, start.rms ? 1.0 : 0.0);
        look.prepare(sampleRate, 0.035, start.lookahead * sampleRate / 1000);
    }

    std::array<Channel, 2> channels;
    Settings settings;
    dsp::BiquadCoefficients high, low, highCurrent, lowCurrent;
    dsp::LinearSmoother<double> threshold, ratio, knee, makeup, dryWet, linked, listen, active, source, mode, detector, look;
    double sampleRate{48000}, attackCoefficient{}, manualRelease{}, quickRelease{}, slowRelease{}, detectorSmoothing{},
        filterSmoothing{}, lastReduction{};
    std::size_t latencySamples{}, filterFrames{};
};

} // namespace vstifx::compressor
