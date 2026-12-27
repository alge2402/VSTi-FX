#pragma once

#include "dsp/Biquad.h"
#include <array>

namespace vstifx::deesser {

struct Settings {
    double low{4500}, high{10500}, threshold{-29}, range{10}, attack{1.5}, release{65};
    bool split{true}, automatic{}, listen{}, bypass{};
};

class Engine {
public:
    void prepare(double rate, Settings controls) noexcept
    {
        sampleRate = rate;
        filters = {};
        bandLevel = broadLevel = attenuation = 0;
        rise = pole(3);
        fall = pole(18);
        broadPole = pole(120);
        split.prepare(rate, 0.012, controls.split ? 1.0 : 0.0);
        listen.prepare(rate, 0.012, controls.listen ? 1.0 : 0.0);
        active.prepare(rate, 0.012, controls.bypass ? 0.0 : 1.0);
        update(controls);
        highPass = highPassTarget;
        lowPass = lowPassTarget;
    }

    void update(Settings controls) noexcept
    {
        const auto min = std::min(controls.low, sampleRate * 0.41);
        const auto max = std::max(min * 1.12, std::min(controls.high, sampleRate * 0.46));
        highPassTarget = dsp::BiquadCoefficients::design(dsp::FilterType::highPass, sampleRate, min, 0, 0.70710678);
        lowPassTarget = dsp::BiquadCoefficients::design(dsp::FilterType::lowPass, sampleRate, max, 0, 0.70710678);
        attackPole = pole(controls.attack);
        releasePole = pole(controls.release);
        threshold = controls.threshold;
        maximum = controls.range;
        automatic = controls.automatic;
        split.setTarget(controls.split ? 1.0 : 0.0);
        listen.setTarget(controls.listen ? 1.0 : 0.0);
        active.setTarget(controls.bypass ? 0.0 : 1.0);
    }

    [[nodiscard]] dsp::Stereo<double> process(dsp::Stereo<double> frame) noexcept
    {
        highPass = highPass.towards(highPassTarget, 0.008);
        lowPass = lowPass.towards(lowPassTarget, 0.008);
        const auto keyL = filtered(frame.first, 0), keyR = filtered(frame.second, 1);
        const auto key = std::max(std::abs(keyL), std::abs(keyR));
        const auto full = std::max(std::abs(frame.first), std::abs(frame.second));
        bandLevel = std::lerp(bandLevel, key, key > bandLevel ? rise : fall);
        broadLevel = std::lerp(broadLevel, full, broadPole);
        const auto keyDb = 20 * std::log10(std::max(1e-8, bandLevel));
        auto relativeThreshold = threshold;
        if (automatic) {
            const auto broadDb = 20 * std::log10(std::max(1e-8, broadLevel));
            relativeThreshold = std::max(threshold - 18, std::min(threshold + 14, broadDb - 10 + (threshold + 29) * 0.45));
        }
        const auto desired = std::clamp((keyDb - relativeThreshold) * 0.73, 0.0, maximum);
        attenuation = std::lerp(attenuation, desired, desired > attenuation ? attackPole : releasePole);
        const auto removed = 1 - dsp::gainFromDb(-attenuation);
        const auto bandMix = split.next(), monitor = listen.next(), engage = active.next();
        const auto reduce = [&](double input, double band) {
            const auto affected = input - std::lerp(input, band, bandMix) * removed;
            return std::lerp(input, std::lerp(affected, band, monitor), engage);
        };
        return {reduce(frame.first, keyL), reduce(frame.second, keyR)};
    }

    [[nodiscard]] double reduction() const noexcept { return attenuation; }

private:
    [[nodiscard]] double pole(double ms) const noexcept { return -std::expm1(-1000 / (ms * sampleRate)); }

    double filtered(double input, std::size_t channel) noexcept
    {
        return filters[channel][1].process(filters[channel][0].process(input, highPass), lowPass);
    }

    std::array<std::array<dsp::Biquad, 2>, 2> filters;
    dsp::BiquadCoefficients highPass, lowPass, highPassTarget, lowPassTarget;
    dsp::LinearSmoother<double> split, listen, active;
    double sampleRate{48000}, rise{}, fall{}, broadPole{}, attackPole{}, releasePole{};
    double bandLevel{}, broadLevel{}, attenuation{}, threshold{}, maximum{};
    bool automatic{};
};

} // namespace vstifx::deesser
