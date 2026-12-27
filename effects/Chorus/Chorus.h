#pragma once

#include "dsp/FractionalDelay.h"
#include "dsp/Lfo.h"

namespace vstifx::chorus {

enum class Mode { chorus, ensemble, flanger, phaser, vibrato, tremolo, autoPan };

struct Settings {
    Mode mode{Mode::chorus};
    dsp::Wave wave{dsp::Wave::sine};
    double rate{0.65}, depth{0.45}, feedback{}, phase{0.25}, mix{0.5};
};

class Engine {
public:
    void prepare(double rate, const Settings& initial)
    {
        sampleRate = rate;
        for (auto& channel : channels)
            channel.delay.prepare(static_cast<std::size_t>(std::ceil(0.06 * rate)));
        reset(initial);
    }

    void reset(const Settings& initial)
    {
        for (auto& channel : channels) {
            channel.delay.reset();
            channel.allpass = {};
            channel.feedback = channel.phaserFeedback = channel.modulation = 0;
        }
        oscillator = 0;
        depth.prepare(sampleRate, 0.012, initial.depth);
        feedback.prepare(sampleRate, 0.012, initial.feedback);
        phase.prepare(sampleRate, 0.012, initial.phase);
        wet.prepare(sampleRate, 0.012, initial.mix);
        for (std::size_t i = 0; i < gains.size(); ++i)
            gains[i].prepare(sampleRate, 0.015, i == static_cast<std::size_t>(initial.mode) ? 1.0 : 0.0);
    }

    void update(Settings settings) noexcept
    {
        wave = settings.wave;
        increment = settings.rate / sampleRate;
        oscillatorPole = -std::expm1(-2 * std::numbers::pi * 450 / sampleRate);
        depth.setTarget(settings.depth);
        feedback.setTarget(settings.feedback);
        phase.setTarget(settings.phase);
        wet.setTarget(settings.mix);
        for (std::size_t i = 0; i < gains.size(); ++i)
            gains[i].setTarget(i == static_cast<std::size_t>(settings.mode) ? 1.0 : 0.0);
    }

    [[nodiscard]] dsp::Stereo<double> process(dsp::Stereo<double> dry) noexcept
    {
        const auto amount = depth.next(), regeneration = feedback.next(), offset = phase.next(), mix = wet.next();
        std::array<double, 7> weights{};
        for (std::size_t i = 0; i < gains.size(); ++i)
            weights[i] = gains[i].next();
        const auto pan = amount * dsp::lfo(wave, oscillator);
        const auto left = processChannel(channels[0], dry.first, oscillator, amount, regeneration, pan, weights);
        const auto right = processChannel(channels[1], dry.second, oscillator + offset, amount, regeneration, -pan, weights);
        oscillator = dsp::wrapPhase(oscillator + increment);
        return {std::lerp(dry.first, left, mix), std::lerp(dry.second, right, mix)};
    }

private:
    struct Channel {
        dsp::FractionalDelay delay;
        std::array<double, 6> allpass{};
        double feedback{}, phaserFeedback{}, modulation{};
    };

    double processChannel(Channel& state, double input, double cycle, double amount,
                          double regen, double pan, const std::array<double, 7>& weight) const noexcept
    {
        state.modulation = std::lerp(state.modulation, dsp::lfo(wave, cycle), oscillatorPole);
        const auto movement = state.modulation;
        const auto tap = [&](double ms) { return state.delay.at(ms * sampleRate * 0.001); };
        state.delay.push(input + state.feedback * regen * weight[2]);
        const auto flanged = tap(2.6 + amount * 2.4 * movement);
        state.feedback = flanged;
        auto phased = input;
        if (weight[3] > 0) {
            auto frequency = 850 * std::exp2(2.7 * amount * movement);
            phased += std::clamp(state.phaserFeedback * regen * 0.4, -4.0, 4.0);
            for (auto& stage : state.allpass) {
                const auto pole = std::tan(std::numbers::pi * std::min(frequency / sampleRate, 0.43));
                const auto coefficient = (pole - 1) / (pole + 1);
                const auto output = coefficient * phased + stage;
                stage = phased - coefficient * output;
                phased = output;
                frequency *= 1.23;
            }
            state.phaserFeedback = phased;
        }
        const auto ensemble = weight[1] > 0 ? (tap(13 + 5.5 * amount * movement)
            + tap(22 + 7 * amount * dsp::lfo(dsp::Wave::sine, cycle + 0.33333))
            + tap(31 + 8.5 * amount * dsp::lfo(dsp::Wave::sine, cycle + 0.66667))) / 3 : 0.0;
        const auto panGain = std::sqrt(std::max(0.0, 1.0 - pan));
        return weight[0] * tap(15 + 7 * amount * movement) + weight[1] * ensemble
            + weight[2] * (input + flanged) * 0.5 + weight[3] * (input + phased) * 0.5
            + weight[4] * tap(8 + 5 * amount * movement)
            + weight[5] * input * (1 - 0.5 * amount * (1 + movement)) + weight[6] * input * panGain;
    }

    std::array<Channel, 2> channels;
    std::array<dsp::LinearSmoother<double>, 7> gains;
    dsp::LinearSmoother<double> depth, feedback, phase, wet;
    dsp::Wave wave{dsp::Wave::sine};
    double sampleRate{48000}, oscillator{}, increment{}, oscillatorPole{};
};

} // namespace vstifx::chorus
