#pragma once

#include "dsp/LinkwitzRiley.h"

namespace vstifx::transient {

struct Settings {
    double attack{}, sustain{}, sensitivity{0.6}, crossover{850}, output{}, mix{1};
    bool split{};
};

struct Result {
    dsp::Stereo<double> audio;
    double activity;
};

class Engine {
public:
    void prepare(double rate, Settings controls) noexcept
    {
        sampleRate = rate;
        detectors = {};
        cross = {};
        coefficients = target = dsp::LinkwitzRiley::Coefficients::design(rate, controls.crossover);
        fastPole = coefficient(0.0015);
        slowPole = coefficient(0.027);
        gainPole = coefficient(0.001);
        memoryPole = coefficient(0.16);
        attack.prepare(rate, 0.012, controls.attack);
        sustain.prepare(rate, 0.012, controls.sustain);
        sensitivity.prepare(rate, 0.012, controls.sensitivity);
        level.prepare(rate, 0.012, dsp::gainFromDb(controls.output));
        wet.prepare(rate, 0.012, controls.mix);
        split.prepare(rate, 0.018, controls.split ? 1.0 : 0.0);
    }

    void update(Settings controls) noexcept
    {
        target = dsp::LinkwitzRiley::Coefficients::design(sampleRate, controls.crossover);
        attack.setTarget(controls.attack);
        sustain.setTarget(controls.sustain);
        sensitivity.setTarget(controls.sensitivity);
        level.setTarget(dsp::gainFromDb(controls.output));
        wet.setTarget(controls.mix);
        split.setTarget(controls.split ? 1.0 : 0.0);
    }

    [[nodiscard]] Result process(dsp::Stereo<double> frame) noexcept
    {
        coefficients = coefficients.towards(target, 0.004);
        const auto left = cross[0].process(frame.first, coefficients), right = cross[1].process(frame.second, coefficients);
        const auto attackGain = attack.next(), sustainGain = sustain.next(), sense = sensitivity.next();
        const auto single = detect(detectors[0], peak(frame.first, frame.second), attackGain, sustainGain, sense);
        const auto low = detect(detectors[1], peak(left[0], right[0]), attackGain, sustainGain, sense);
        const auto high = detect(detectors[2], peak(left[1], right[1]), attackGain, sustainGain, sense);
        const auto blend = split.next(), output = level.next(), mix = wet.next();
        const auto shape = [&](double dry, const auto& bands) {
            const auto broadbandChange = dry * (single.gain - 1);
            const auto splitChange = bands[0] * (low.gain - 1) + bands[1] * (high.gain - 1);
            return std::lerp(dry, (dry + std::lerp(broadbandChange, splitChange, blend)) * output, mix);
        };
        return {{shape(frame.first, left), shape(frame.second, right)},
                std::lerp(single.activity, std::max(low.activity, high.activity), blend)};
    }

private:
    struct Detector { double fast{}, slow{}, memory{}, gainDb{}; };
    struct Gain { double gain, activity; };

    [[nodiscard]] double coefficient(double seconds) const noexcept
    {
        return -std::expm1(-1 / (seconds * sampleRate));
    }

    [[nodiscard]] static double peak(double a, double b) noexcept { return std::max(std::abs(a), std::abs(b)); }

    Gain detect(Detector& detector, double level, double attackDb, double sustainDb, double sense) const noexcept
    {
        const auto power = level * level;
        detector.fast = std::lerp(detector.fast, power, fastPole);
        detector.slow = std::lerp(detector.slow, power, slowPole);
        detector.memory = std::max(detector.fast, detector.memory * (1 - memoryPole));
        const auto noiseFloor = dsp::gainFromDb(-35 - 43 * sense);
        const auto fastLevel = std::sqrt(detector.fast), slowLevel = std::sqrt(detector.slow);
        const auto onset = std::clamp((fastLevel - slowLevel) * (1 + 3 * sense) / (fastLevel + noiseFloor), 0.0, 1.0);
        const auto sustain = (1 - onset) * fastLevel / (std::sqrt(detector.memory) + noiseFloor);
        detector.gainDb = std::lerp(detector.gainDb, onset * attackDb + sustain * sustainDb, gainPole);
        return {dsp::gainFromDb(detector.gainDb), onset};
    }

    std::array<Detector, 3> detectors;
    std::array<dsp::LinkwitzRiley, 2> cross;
    dsp::LinkwitzRiley::Coefficients coefficients, target;
    dsp::LinearSmoother<double> attack, sustain, sensitivity, level, wet, split;
    double sampleRate{48000}, fastPole{}, slowPole{}, gainPole{}, memoryPole{};
};

} // namespace vstifx::transient
