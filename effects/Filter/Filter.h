#pragma once

#include "dsp/Biquad.h"
#include "dsp/FractionalDelay.h"
#include "dsp/Lfo.h"

namespace vstifx::filter {

enum class Mode { low, high, band, notch, comb };
enum class Model { clean, warm, driven };

struct Settings {
    Mode mode{Mode::low};
    Model model{Model::clean};
    dsp::Wave wave{dsp::Wave::sine};
    int stages{1};
    double cutoff{1800}, resonance{0.707}, drive{}, rate{0.7}, lfoDepth{}, envelopeDepth{}, attack{5}, release{90}, mix{1};
};

inline double stageQ(Settings controls, int stage) noexcept
{
    const auto stages = static_cast<double>(controls.stages);
    const auto angle = std::numbers::pi * (2 * stage + 1) / (4 * stages);
    const auto factor = controls.model == Model::warm ? 0.78 : 1.0;
    return std::clamp(factor * std::pow(controls.resonance / 0.70710678, 1 / stages)
        / (2 * std::cos(angle)), 0.12, 14.0);
}

inline dsp::BiquadCoefficients design(Settings controls, double sampleRate, double cutoff, int stage) noexcept
{
    constexpr std::array types{dsp::FilterType::lowPass, dsp::FilterType::highPass, dsp::FilterType::bandPass,
                               dsp::FilterType::notch, dsp::FilterType::notch};
    return dsp::BiquadCoefficients::design(types[static_cast<std::size_t>(controls.mode)], sampleRate, cutoff, 0, stageQ(controls, stage));
}

inline double combAmount(double resonance) noexcept { return std::clamp(resonance / 5.5, 0.10, 0.96); }

inline double response(Settings controls, double rate, double cutoff, double frequency)
{
    auto result = std::complex<double>{1};
    if (controls.mode == Mode::comb) {
        const auto depth = combAmount(controls.resonance);
        const auto phase = std::polar(depth, -2.0 * std::numbers::pi * frequency / cutoff);
        result = (1.0 - phase) / (1.0 + depth);
    } else {
        for (int i = 0; i < controls.stages; ++i)
            result *= design(controls, rate, cutoff, i).response(rate, frequency);
    }
    return std::abs(1 - controls.mix + controls.mix * result);
}

class Engine {
public:
    void prepare(double rate, Settings controls)
    {
        sampleRate = rate;
        for (auto& channel : channels)
            channel.delay.prepare(static_cast<std::size_t>(std::ceil(rate / 20)));
        reset(controls);
    }

    void reset(Settings controls) noexcept
    {
        for (auto& channel : channels) {
            channel.delay.reset();
            channel.stages = {};
        }
        oscillator = envelope = 0;
        tick = 0;
        lastMix = controls.mix;
        liveCutoff = controls.cutoff;
        cutoff.prepare(sampleRate, 0.012, std::log2(controls.cutoff));
        wet.prepare(sampleRate, 0.014, controls.mix);
        drive.prepare(sampleRate, 0.012, dsp::gainFromDb(controls.drive));
        active = controls;
        update(controls);
        for (int i = 0; i < 4; ++i)
            coefficients[static_cast<std::size_t>(i)] = targets[static_cast<std::size_t>(i)] = design(controls, sampleRate, liveCutoff, i);
    }

    void update(Settings controls) noexcept
    {
        requested = controls;
        cutoff.setTarget(std::log2(controls.cutoff));
        drive.setTarget(dsp::gainFromDb(controls.drive));
        attackPole = -std::expm1(-1000 / (controls.attack * sampleRate));
        releasePole = -std::expm1(-1000 / (controls.release * sampleRate));
        if (changedModel() && lastMix == 0) {
            active = requested;
            for (auto& channel : channels)
                channel.stages = {};
            for (int i = 0; i < 4; ++i)
                coefficients[static_cast<std::size_t>(i)] = targets[static_cast<std::size_t>(i)] = design(active, sampleRate, liveCutoff, i);
        }
        wet.setTarget(changedModel() ? 0.0 : requested.mix);
        active.resonance = requested.resonance;
    }

    [[nodiscard]] dsp::Stereo<double> process(dsp::Stereo<double> frame) noexcept
    {
        const auto level = std::max(std::abs(frame.first), std::abs(frame.second));
        envelope = std::lerp(envelope, level, level > envelope ? attackPole : releasePole);
        const auto octaves = cutoff.next() + requested.lfoDepth * dsp::lfo(requested.wave, oscillator)
            + requested.envelopeDepth * std::clamp(envelope * 2, 0.0, 1.0);
        oscillator = dsp::wrapPhase(oscillator + requested.rate / sampleRate);
        if ((++tick & 15u) == 1) {
            liveCutoff = std::clamp(std::exp2(octaves), 20.0, 0.465 * sampleRate);
            if (active.mode != Mode::comb)
                for (int i = 0; i < active.stages; ++i)
                    targets[static_cast<std::size_t>(i)] = design(active, sampleRate, liveCutoff, i);
        }
        if (active.mode != Mode::comb)
            for (int i = 0; i < active.stages; ++i) {
                const auto stage = static_cast<std::size_t>(i);
                coefficients[stage] = coefficients[stage].towards(targets[stage], 0.08);
            }
        const auto inputDrive = drive.next();
        lastMix = wet.next();
        return {std::lerp(frame.first, render(channels[0], frame.first, inputDrive), lastMix),
                std::lerp(frame.second, render(channels[1], frame.second, inputDrive), lastMix)};
    }

    [[nodiscard]] double frequency() const noexcept { return liveCutoff; }

private:
    struct Channel {
        std::array<dsp::Biquad, 4> stages;
        dsp::FractionalDelay delay;
    };

    [[nodiscard]] bool changedModel() const noexcept
    {
        return active.mode != requested.mode || active.model != requested.model || active.stages != requested.stages;
    }

    double render(Channel& state, double value, double inputGain) const noexcept
    {
        auto x = value * inputGain;
        if (active.model == Model::warm)
            x = std::tanh(x);
        if (active.model == Model::driven)
            x /= 1 + std::abs(x);
        state.delay.push(x);
        if (active.mode == Mode::comb) {
            const auto ringing = combAmount(active.resonance);
            return (x - ringing * state.delay.at(sampleRate / liveCutoff)) / (1 + ringing);
        }
        for (int i = 0; i < active.stages; ++i) {
            const auto stage = static_cast<std::size_t>(i);
            x = state.stages[stage].process(x, coefficients[stage]);
            if (active.model == Model::driven)
                x = 2 * std::tanh(x * 0.5);
        }
        return x;
    }

    std::array<Channel, 2> channels;
    std::array<dsp::BiquadCoefficients, 4> coefficients, targets;
    dsp::LinearSmoother<double> cutoff, drive, wet;
    Settings active, requested;
    double sampleRate{48000}, envelope{}, oscillator{}, liveCutoff{1800}, attackPole{}, releasePole{}, lastMix{};
    unsigned tick{};
};

} // namespace vstifx::filter
