#pragma once

#include "dsp/Biquad.h"
#include <array>

namespace vstifx::gate {

enum class Mode { gate, expander, rhythm };
constexpr std::size_t stepCount = 16;
constexpr std::array<bool, stepCount> initialPattern{true, false, false, false, true, false, false, false,
    true, false, false, false, true, false, false, false};

struct Settings {
    Mode mode{};
    double threshold{-32}, attack{1.5}, hold{35}, release{90}, hysteresis{4}, range{60}, ratio{2}, hpf{20}, lpf{20000};
    std::array<bool, stepCount> pattern = initialPattern;
    bool external{}, bypass{};
    bool operator==(const Settings&) const = default;
};

class Engine {
public:
    void prepare(double rate, const Settings& initial) noexcept
    {
        sampleRate = rate;
        filters = {};
        holdFrames = 0;
        isOpen = false;
        phase = 0;
        gain = dsp::gainFromDb(-initial.range);
        mix.prepare(rate, 0.008, initial.bypass ? 0.0 : 1.0);
        settings = {};
        startBlock(initial, 0, 0, false, true);
    }

    void startBlock(const Settings& next, double position, double increment, bool synced, bool force = false) noexcept
    {
        if (force || next.hpf != settings.hpf || next.lpf != settings.lpf) {
            highPass = next.hpf <= 20 ? dsp::BiquadCoefficients{} : dsp::BiquadCoefficients::design(dsp::FilterType::highPass, sampleRate, next.hpf, 0, 0.707106781);
            lowPass = next.lpf >= 20000 ? dsp::BiquadCoefficients{} : dsp::BiquadCoefficients::design(dsp::FilterType::lowPass, sampleRate, next.lpf, 0, 0.707106781);
        }
        if (force || next.attack != settings.attack || next.release != settings.release) {
            attack = -std::expm1(-1000 / (sampleRate * next.attack));
            release = -std::expm1(-1000 / (sampleRate * next.release));
        }
        if (force || next.threshold != settings.threshold || next.hysteresis != settings.hysteresis) {
            openAt = dsp::gainFromDb(next.threshold);
            closeAt = dsp::gainFromDb(next.threshold - next.hysteresis);
        }
        if (force || next.range != settings.range)
            minimum = dsp::gainFromDb(-next.range);
        if (force || next.hold != settings.hold)
            holdSetting = static_cast<std::size_t>(std::llround(sampleRate * next.hold * 0.001));
        settings = next;
        mix.setTarget(next.bypass ? 0.0 : 1.0);
        if (synced)
            phase = position - std::floor(position);
        step = increment;
    }

    [[nodiscard]] double process(dsp::Stereo<double> detector) noexcept
    {
        double target{};
        if (settings.mode == Mode::rhythm) {
            target = settings.pattern[std::min(stepCount - 1, static_cast<std::size_t>(phase * stepCount))] ? 1 : minimum;
            phase += step;
            phase -= std::floor(phase);
        } else {
            const auto peak = std::max(std::abs(filtered(detector.first, 0)), std::abs(filtered(detector.second, 1)));
            if (peak >= (isOpen ? closeAt : openAt)) {
                isOpen = true;
                holdFrames = holdSetting;
            } else if (holdFrames > 0) {
                --holdFrames;
            } else {
                isOpen = false;
            }
            if (settings.mode == Mode::gate) {
                target = isOpen ? 1 : minimum;
            } else {
                const auto level = 20 * std::log10(std::max(1e-12, peak));
                const auto attenuation = std::min(settings.range, std::max(0.0, settings.threshold - level) * (settings.ratio - 1));
                target = isOpen ? 1 : dsp::gainFromDb(-attenuation);
            }
        }
        gain = std::lerp(gain, target, target > gain ? attack : release);
        return std::lerp(1.0, gain, mix.next());
    }

private:
    [[nodiscard]] double filtered(double sample, std::size_t channel) noexcept
    {
        return filters[channel][1].process(filters[channel][0].process(sample, highPass), lowPass);
    }

    Settings settings;
    std::array<std::array<dsp::Biquad, 2>, 2> filters;
    dsp::BiquadCoefficients highPass, lowPass;
    dsp::LinearSmoother<double> mix;
    double sampleRate{48000}, gain{1}, phase{}, step{}, attack{}, release{}, openAt{}, closeAt{}, minimum{};
    std::size_t holdFrames{}, holdSetting{};
    bool isOpen{};
};

} // namespace vstifx::gate
