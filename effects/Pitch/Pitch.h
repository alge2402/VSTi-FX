#pragma once

#include "Detection.h"
#include "Shift.h"

namespace vstifx::pitch {

struct Settings {
    ScaleMode scale{ScaleMode::chromatic};
    int root{};
    double strength{1}, retuneMs{45}, humanize{0.25}, shift{}, formants{0.7}, mix{1};
    bool offline{}, bypass{};
};

struct Reading { float pitch{-1}, target{-1}, applied{}; };

class Engine {
public:
    [[nodiscard]] static std::size_t latencyFor(double rate) noexcept
    {
        return std::bit_ceil(static_cast<std::size_t>(std::max(1024.0, std::round(rate / 12))));
    }

    void prepare(double rate, Settings initial)
    {
        sampleRate = rate;
        latency = latencyFor(rate);
        realtime.prepare(rate, latency / 2, 4, latency);
        offline.prepare(rate, latency, 8, latency);
        detector.prepare(rate);
        for (auto& delay : dry)
            delay.prepare(latency);
        reset(initial);
    }

    void reset(Settings initial) noexcept
    {
        for (auto& delay : dry)
            delay.reset();
        realtime.reset();
        offline.reset();
        detector.reset();
        settings = initial;
        reading = {};
        cents = stable = 0;
        previousPitch = -1;
        activeOffline = initial.offline;
        modeBlend.prepare(sampleRate, 0.015, 1);
        modeWeight = 1;
        warmup = 0;
        transpose.prepare(sampleRate, 0.02, initial.shift);
        mix.prepare(sampleRate, 0.015, initial.bypass ? 0.0 : initial.mix);
        correction.prepare(sampleRate, detector.hopSeconds(), 0);
    }

    void update(Settings requested) noexcept
    {
        settings = requested;
        transpose.setTarget(settings.shift);
        mix.setTarget(settings.bypass ? 0.0 : settings.mix);
        if (settings.offline != activeOffline && modeWeight == 0) {
            activeOffline = settings.offline;
            machine().reset();
            warmup = latency;
        }
        modeBlend.setTarget(settings.offline != activeOffline || warmup > 0 ? 0.0 : 1.0);
    }

    [[nodiscard]] dsp::Stereo<double> process(dsp::Stereo<double> input) noexcept
    {
        const auto mid = (input.first + input.second) * 0.5;
        const auto antiPhase = std::abs(mid) < 0.1 * std::min(std::abs(input.first), std::abs(input.second));
        if (detector.feed(antiPhase ? input.first : mid))
            retune();
        const auto shift = transpose.next() + correction.next() * 0.01;
        const auto shifted = machine().process(input, std::exp2(shift / 12), settings.formants);
        const auto blend = std::clamp(std::abs(shift) * 10, 0.0, 1.0);
        if (warmup > 0)
            --warmup;
        modeWeight = modeBlend.next();
        const auto wet = mix.next() * modeWeight * blend;
        return {std::lerp(dry[0].process(input.first, latency), shifted.first, wet),
                std::lerp(dry[1].process(input.second, latency), shifted.second, wet)};
    }

    [[nodiscard]] Reading current() const noexcept { return reading; }

private:
    Shifter& machine() noexcept { return activeOffline ? offline : realtime; }

    void retune() noexcept
    {
        const auto estimate = detector.estimate();
        if (estimate.frequency <= 0) {
            previousPitch = -1;
            stable = 0;
            cents *= 0.55;
            correction.setTarget(cents);
            reading = {-1, -1, static_cast<float>(cents + 100 * settings.shift)};
            return;
        }
        const auto midi = midiNote(estimate.frequency);
        const auto note = nearestNote(midi, settings.root, settings.scale);
        const auto steady = previousPitch >= 0 && std::abs(midi - previousPitch) < 0.16;
        const auto seconds = detector.hopSeconds();
        stable = steady ? std::min(1.0, stable + seconds * 2.2) : 0;
        previousPitch = midi;
        const auto human = settings.humanize * stable;
        const auto desired = std::clamp(100 * (note - midi), -350.0, 350.0) * settings.strength * (1 - 0.7 * human);
        const auto time = 0.001 * settings.retuneMs * (1 + 3 * human);
        cents = std::lerp(cents, desired, -std::expm1(-seconds / time));
        correction.setTarget(cents);
        reading = {static_cast<float>(midi), static_cast<float>(note), static_cast<float>(cents + 100 * settings.shift)};
    }

    Detector detector;
    Shifter realtime, offline;
    std::array<dsp::DelayLine<double>, 2> dry;
    dsp::LinearSmoother<double> transpose, mix, modeBlend, correction;
    Settings settings;
    Reading reading;
    std::size_t latency{}, warmup{};
    double sampleRate{48000}, cents{}, stable{}, previousPitch{-1}, modeWeight{};
    bool activeOffline{};
};

} // namespace vstifx::pitch
