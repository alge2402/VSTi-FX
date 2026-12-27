#pragma once

#include "dsp/Biquad.h"
#include "dsp/FractionalDelay.h"
#include <array>

namespace vstifx::delay {

struct Settings {
    int routing{1};
    double milliseconds{375}, spread{}, feedback{0.36}, cross{}, lo{20}, hi{20000}, mod{}, rate{0.4}, duck{}, wet{0.22};
    bool tape{}, freeze{}, bypass{};
    bool operator==(const Settings&) const = default;
};

class Engine {
public:
    using Stereo = dsp::Stereo<double>;

    void prepare(double rate, const Settings& initial)
    {
        sampleRate = rate;
        for (auto& channel : channels)
            channel.memory.prepare(static_cast<std::size_t>(std::ceil(8.01 * rate)));
        reset(initial);
    }

    void reset(const Settings& start) noexcept
    {
        for (auto& channel : channels)
            channel.memory.reset();
        initialiseControls(start);
    }

    // Called with empty delay lines when the first block supplies the host tempo.
    void initialiseControls(const Settings& start) noexcept
    {
        for (std::size_t i = 0; i < channels.size(); ++i) {
            auto& channel = channels[i];
            channel.high.reset();
            channel.low.reset();
            const auto time = frames(start, i);
            channel.digital = channel.incoming = time;
            channel.tape.prepare(sampleRate, 0.12, time);
            channel.transition.prepare(sampleRate, 0.025, 1.0);
            channel.position = 1.0;
        }
        mix.prepare(sampleRate, 0.01, start.bypass ? 0.0 : start.wet);
        routing.prepare(sampleRate, 0.02, start.routing == 0 ? 1.0 : 0.0);
        model.prepare(sampleRate, 0.027, start.tape ? 1.0 : 0.0);
        cross.prepare(sampleRate, 0.02, start.routing == 2 ? 1.0 : start.cross);
        ping.prepare(sampleRate, 0.02, start.routing == 2 ? 1.0 : 0.0);
        freeze.prepare(sampleRate, 0.03, start.freeze ? 1.0 : 0.0);
        regeneration.prepare(sampleRate, 0.02, start.feedback);
        modulation.prepare(sampleRate, 0.025, start.mod);
        ducking.prepare(sampleRate, 0.02, start.duck);
        envelope = phase = 0;
        down = -std::expm1(-1.0 / (0.008 * sampleRate));
        up = -std::expm1(-1.0 / (0.13 * sampleRate));
        update(start, true);
        highCurrent = high;
        lowCurrent = low;
        filterFade = 0;
    }

    void update(const Settings& next, bool force = false) noexcept
    {
        if (!force && next == settings)
            return;
        if (force || next.lo != settings.lo || next.hi != settings.hi) {
            high = next.lo <= 20.0 ? dsp::BiquadCoefficients{} : dsp::BiquadCoefficients::design(dsp::FilterType::highPass, sampleRate, next.lo, 0, 0.707106781);
            low = next.hi >= 20000.0 ? dsp::BiquadCoefficients{} : dsp::BiquadCoefficients::design(dsp::FilterType::lowPass, sampleRate, next.hi, 0, 0.707106781);
            filterFade = static_cast<int>(sampleRate * 0.03);
        }
        for (std::size_t i = 0; i < channels.size(); ++i)
            channels[i].tape.setTarget(frames(next, i));
        mix.setTarget(next.bypass ? 0.0 : next.wet);
        routing.setTarget(next.routing == 0 ? 1.0 : 0.0);
        ping.setTarget(next.routing == 2 ? 1.0 : 0.0);
        model.setTarget(next.tape ? 1.0 : 0.0);
        cross.setTarget(next.routing == 2 ? 1.0 : next.cross);
        freeze.setTarget(next.freeze ? 1.0 : 0.0);
        regeneration.setTarget(next.feedback);
        modulation.setTarget(next.mod);
        ducking.setTarget(next.duck);
        settings = next;
    }

    [[nodiscard]] Stereo process(Stereo input) noexcept
    {
        if (filterFade > 0) {
            highCurrent = highCurrent.towards(high, 1.0 / filterFade);
            lowCurrent = lowCurrent.towards(low, 1.0 / filterFade);
            --filterFade;
        }
        const auto wet = mix.next(), mono = routing.next(), pinged = ping.next(), tape = model.next(), spread = cross.next();
        const auto frozen = freeze.next(), inputGain = 1 - frozen;
        const auto feedbackGain = std::lerp(regeneration.next(), 0.9997, frozen);
        const auto amount = modulation.next() * sampleRate * (0.003 + tape * 0.002);
        const auto detector = std::max(std::abs(input.first), std::abs(input.second));
        envelope = dsp::finiteSample(std::lerp(envelope, detector, detector > envelope ? down : up));
        const auto depth = ducking.next();
        const auto duck = depth > 0 ? dsp::gainFromDb(-depth * std::clamp(envelope * 2.5, 0.0, 1.0)) : 1.0;
        const auto inputMid = 0.5 * (input.first + input.second);
        std::array<double, 2> read{}, feedback{};
        for (std::size_t i = 0; i < channels.size(); ++i) {
            auto& channel = channels[i];
            const auto target = frames(settings, i);
            if (channel.position >= 1.0 && std::abs(target - channel.digital) > 0.01) {
                channel.incoming = target;
                channel.transition.reset(0.0);
                channel.transition.setTarget(1.0);
            }
            const auto mod = amount * std::sin(2 * std::numbers::pi * (phase + i * 0.27));
            channel.position = channel.transition.next();
            const auto a = channel.memory.at(channel.digital + mod - 1);
            const auto b = channel.memory.at(channel.incoming + mod - 1);
            const auto analogue = channel.memory.at(channel.tape.next() + mod - 1);
            read[i] = std::lerp(std::lerp(a, b, channel.position), analogue, tape);
            if (channel.position >= 1.0)
                channel.digital = channel.incoming;
            const auto shaped = channel.low.process(channel.high.process(read[i], highCurrent), lowCurrent);
            const auto saturated = tape > 0 ? std::lerp(shaped, std::tanh(shaped * 1.12) / 1.12, tape) : shaped;
            feedback[i] = std::lerp(saturated, read[i], frozen);
        }
        const auto a = std::lerp(input.first, inputMid, std::max(mono, pinged));
        const auto b = std::lerp(std::lerp(input.second, inputMid, mono), 0.0, pinged);
        channels[0].memory.push(std::clamp(a * inputGain + feedbackGain * std::lerp(feedback[0], feedback[1], spread), -32.0, 32.0));
        channels[1].memory.push(std::clamp(b * inputGain + feedbackGain * std::lerp(feedback[1], feedback[0], spread), -32.0, 32.0));
        phase += settings.rate / sampleRate;
        if (phase >= 1)
            phase -= 1;
        const auto wetMid = 0.5 * (read[0] + read[1]);
        return {std::lerp(input.first, std::lerp(read[0], wetMid, mono) * duck, wet),
                std::lerp(input.second, std::lerp(read[1], wetMid, mono) * duck, wet)};
    }

private:
    struct Channel {
        dsp::FractionalDelay memory;
        dsp::Biquad high, low;
        dsp::LinearSmoother<double> tape, transition;
        double digital{}, incoming{}, position{1};
    };

    [[nodiscard]] double frames(const Settings& next, std::size_t channel) const noexcept
    {
        const auto offset = channel == 1 && next.routing == 1 ? 1.0 + next.spread : 1.0;
        return std::clamp(next.milliseconds * 0.001 * offset, 0.001, 8.0) * sampleRate;
    }

    Settings settings;
    std::array<Channel, 2> channels;
    dsp::LinearSmoother<double> mix, routing, ping, model, cross, freeze, regeneration, modulation, ducking;
    dsp::BiquadCoefficients high, low, highCurrent, lowCurrent;
    double sampleRate{48000}, phase{}, envelope{}, down{}, up{};
    int filterFade{};
};

} // namespace vstifx::delay
