#pragma once

#include "dsp/Biquad.h"
#include "dsp/FractionalDelay.h"
#include <array>

namespace vstifx::reverb {

struct Settings {
    int model{1};
    double predelay{22}, decay{2.4}, early{0.25}, diffusion{0.7}, damping{0.45}, lowCut{70}, highCut{11500},
           modulation{0.28}, width{1}, mix{0.22};
    bool freeze{}, bypass{};
    bool operator==(const Settings&) const = default;
};

class Engine {
public:
    using Stereo = dsp::Stereo<double>;

    void prepare(double rate, const Settings& initial)
    {
        sampleRate = rate;
        const auto capacity = [rate](double seconds) { return static_cast<std::size_t>(std::ceil(rate * seconds)); };
        for (auto& channel : channels) {
            channel.pre.prepare(capacity(0.26));
            channel.reflections.prepare(capacity(0.2));
            for (auto& ap : channel.smear)
                ap.prepare(capacity(0.024));
        }
        for (auto& line : lines)
            line.delay.prepare(capacity(0.33));
        reset(initial);
    }

    void reset(const Settings& start) noexcept
    {
        for (auto& channel : channels) {
            channel.pre.reset();
            channel.reflections.reset();
            for (auto& ap : channel.smear)
                ap.reset();
            channel.high.reset();
            channel.low.reset();
        }
        for (std::size_t i = 0; i < lines.size(); ++i) {
            lines[i].delay.reset();
            lines[i].damped = 0;
            lines[i].phase = static_cast<double>(i) / lines.size();
            lines[i].frames.prepare(sampleRate, 0.08, delayFrames(start.model, i));
            lines[i].feedback.prepare(sampleRate, 0.035, feedback(start, i));
        }
        pre.prepare(sampleRate, 0.05, start.predelay * 0.001 * sampleRate);
        wet.prepare(sampleRate, 0.012, start.bypass ? 0.0 : start.mix);
        stereo.prepare(sampleRate, 0.02, start.width);
        reflections.prepare(sampleRate, 0.02, start.early);
        diffusion.prepare(sampleRate, 0.02, start.diffusion * geometry[start.model].diffusion);
        size.prepare(sampleRate, 0.08, geometry[start.model].size);
        movement.prepare(sampleRate, 0.02, start.modulation);
        lock.prepare(sampleRate, 0.05, start.freeze ? 1.0 : 0.0);
        coefficientRamp.prepare(sampleRate, 0.02, damping(start.damping));
        update(start, true);
        highCurrent = high;
        lowCurrent = low;
        filterFade = 0;
    }

    void update(const Settings& settings, bool force = false) noexcept
    {
        if (!force && settings == configured)
            return;
        if (force || settings.model != configured.model || settings.decay != configured.decay) {
            for (std::size_t i = 0; i < lines.size(); ++i) {
                lines[i].frames.setTarget(delayFrames(settings.model, i));
                lines[i].feedback.setTarget(feedback(settings, i));
            }
        }
        if (force || settings.lowCut != configured.lowCut || settings.highCut != configured.highCut) {
            high = dsp::BiquadCoefficients::design(dsp::FilterType::highPass, sampleRate, settings.lowCut, 0, 0.707106781);
            low = dsp::BiquadCoefficients::design(dsp::FilterType::lowPass, sampleRate, settings.highCut, 0, 0.707106781);
            filterFade = static_cast<int>(sampleRate * 0.024);
        }
        pre.setTarget(settings.predelay * 0.001 * sampleRate);
        wet.setTarget(settings.bypass ? 0.0 : settings.mix);
        stereo.setTarget(settings.width);
        reflections.setTarget(settings.early);
        diffusion.setTarget(settings.diffusion * geometry[settings.model].diffusion);
        size.setTarget(geometry[settings.model].size);
        movement.setTarget(settings.modulation);
        lock.setTarget(settings.freeze ? 1.0 : 0.0);
        if (force || settings.damping != configured.damping)
            coefficientRamp.setTarget(damping(settings.damping));
        configured = settings;
    }

    [[nodiscard]] Stereo process(Stereo input) noexcept
    {
        if (filterFade > 0) {
            highCurrent = highCurrent.towards(high, 1.0 / filterFade);
            lowCurrent = lowCurrent.towards(low, 1.0 / filterFade);
            --filterFade;
        }
        const auto delay = pre.next(), brightness = coefficientRamp.next(), freeze = lock.next();
        const auto mod = movement.next() * sampleRate * 0.0017;
        const auto early = reflections.next(), scatter = diffusion.next(), geometrySize = size.next();
        const auto spread = stereo.next(), wetMix = wet.next();
        std::array<double, 2> injections{}, firstTaps{}, diffuse{};
        const std::array<double, 2> source{input.first, input.second};
        constexpr std::array earlyTaps{0.007, 0.013, 0.019, 0.029, 0.044, 0.061};
        for (std::size_t i = 0; i < channels.size(); ++i) {
            auto& channel = channels[i];
            channel.pre.push(source[i] * (1 - freeze));
            auto v = channel.pre.at(delay);
            channel.reflections.push(v);
            for (std::size_t j = 0; j < earlyTaps.size(); ++j) {
                const auto tap = (earlyTaps[j] + i * 0.0018) * geometrySize * sampleRate;
                firstTaps[i] += channel.reflections.at(tap) * (0.50 / static_cast<double>(j + 1));
            }
            for (std::size_t j = 0; j < channel.smear.size(); ++j) {
                auto& stage = channel.smear[j];
                const auto delayed = stage.at(sampleRate * (0.0044 + j * 0.0031 + i * 0.0007) - 1.0);
                const auto result = delayed - scatter * v;
                stage.push(v + scatter * result);
                v = result;
            }
            injections[i] = v;
        }
        std::array<double, 8> states{};
        double sum{};
        for (std::size_t i = 0; i < lines.size(); ++i) {
            auto& line = lines[i];
            const auto modulated = line.frames.next() + mod * std::sin(2 * std::numbers::pi * line.phase);
            line.phase += (0.18 + i * 0.034) / sampleRate;
            if (line.phase >= 1.0)
                line.phase -= 1.0;
            const auto echo = line.delay.at(modulated - 1);
            line.damped = dsp::finiteSample(std::lerp(line.damped, echo, std::lerp(brightness, 1.0, freeze)));
            states[i] = line.damped;
            sum += states[i];
            diffuse[i % 2] += states[i] * (i < 4 ? 0.39 : -0.39);
        }
        for (std::size_t i = 0; i < lines.size(); ++i) {
            const auto matrix = states[i] - 0.25 * sum;
            const auto inject = injections[i % 2] * (i < 4 ? 0.34 : -0.34);
            auto& line = lines[i];
            const auto decay = std::lerp(line.feedback.next(), 0.99998, freeze);
            line.delay.push(dsp::finiteSample(std::clamp(inject + matrix * decay, -32.0, 32.0)));
        }
        std::array<double, 2> field{};
        for (std::size_t i = 0; i < channels.size(); ++i) {
            auto& channel = channels[i];
            const auto combined = std::lerp(diffuse[i], firstTaps[i], early);
            field[i] = channel.low.process(channel.high.process(combined, highCurrent), lowCurrent);
        }
        const auto mid = 0.5 * (field[0] + field[1]);
        const auto side = 0.5 * (field[0] - field[1]) * spread;
        return {std::lerp(input.first, mid + side, wetMix), std::lerp(input.second, mid - side, wetMix)};
    }

private:
    struct Geometry { double size, diffusion; };
    static constexpr std::array<Geometry, 5> geometry{{{0.68, 0.54}, {1.30, 0.67}, {0.92, 0.73}, {1.02, 0.62}, {2.15, 0.60}}};
    static constexpr std::array lineTimes{0.0297, 0.0371, 0.0411, 0.0437, 0.0531, 0.0593, 0.0677, 0.0719};
    struct Line { dsp::FractionalDelay delay; dsp::LinearSmoother<double> frames, feedback; double phase{}, damped{}; };
    struct Channel { dsp::FractionalDelay pre, reflections; std::array<dsp::FractionalDelay, 2> smear; dsp::Biquad high, low; };

    [[nodiscard]] double delayFrames(int model, std::size_t i) const noexcept { return lineTimes[i] * geometry[model].size * sampleRate; }
    [[nodiscard]] double feedback(const Settings& s, std::size_t i) const noexcept
    {
        return std::pow(10.0, -3.0 * lineTimes[i] * geometry[s.model].size / s.decay);
    }
    [[nodiscard]] double damping(double amount) const noexcept
    {
        const auto frequency = 18000 * std::pow(650.0 / 18000, amount);
        return -std::expm1(-2 * std::numbers::pi * frequency / sampleRate);
    }

    Settings configured;
    std::array<Line, 8> lines;
    std::array<Channel, 2> channels;
    dsp::LinearSmoother<double> pre, wet, stereo, reflections, diffusion, size, movement, lock, coefficientRamp;
    dsp::BiquadCoefficients high, low, highCurrent, lowCurrent;
    double sampleRate{48000};
    int filterFade{};
};

} // namespace vstifx::reverb
