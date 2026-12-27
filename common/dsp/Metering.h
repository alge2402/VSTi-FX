#pragma once

#include "Biquad.h"
#include <array>

namespace vstifx::dsp {

// Reconstruct intermediate samples using a normalised, 32-tap Blackman-windowed sinc.
// The measured interval starts 16 input frames behind the newest sample.
class TruePeak {
public:
    static constexpr int latency = 16;

    void reset() noexcept { history = {}; write = 0; }

    [[nodiscard]] double process(double input, int factor = 4) noexcept
    {
        history[write] = history[write + taps] = input;
        write = (write + 1) % taps;
        const auto* samples = history.data() + write;
        auto peak = std::abs(samples[taps - 1 - latency]);
        const int stride = factor == 8 ? 1 : factor == 4 ? 2 : 4;
        for (int p = stride; p < 8; p += stride) {
            double interpolated{};
            for (std::size_t i = 0; i < taps; ++i)
                interpolated += samples[i] * kernels[p - 1][i];
            peak = std::max(peak, std::abs(interpolated));
        }
        return peak;
    }

private:
    static constexpr std::size_t taps = 32;
    static inline const auto kernels = [] {
        std::array<std::array<double, taps>, 7> values{};
        for (std::size_t phase = 0; phase < values.size(); ++phase) {
            const auto part = static_cast<double>(phase + 1) / 8.0;
            double sum{};
            for (std::size_t i = 0; i < taps; ++i) {
                const auto x = static_cast<double>(i) - (taps - 1 - latency) - part;
                const auto angle = std::numbers::pi * x;
                const auto window = 0.42 + 0.5 * std::cos(angle / latency) + 0.08 * std::cos(2 * angle / latency);
                values[phase][i] = std::sin(angle) / angle * window;
                sum += values[phase][i];
            }
            for (auto& coefficient : values[phase])
                coefficient /= sum;
        }
        return values;
    }();
    std::array<double, 2 * taps> history{};
    std::size_t write{};
};

class LoudnessWeighting {
public:
    void prepare(double rate) noexcept
    {
        const auto k = std::tan(std::numbers::pi * 1681.9744509555 / rate);
        const auto vh = std::pow(10.0, 3.99984385397 / 20);
        const auto vb = std::pow(vh, 0.499666774155);
        const auto a0 = 1 + k / 0.707175236955 + k * k;
        shelf = {(vh + vb * k / 0.707175236955 + k * k) / a0, 2 * (k * k - vh) / a0,
                 (vh - vb * k / 0.707175236955 + k * k) / a0, 2 * (k * k - 1) / a0,
                 (1 - k / 0.707175236955 + k * k) / a0};
        const auto h = std::tan(std::numbers::pi * 38.1354708760 / rate);
        const auto d = 1 + h / 0.5003270373239 + h * h;
        dc = {1, -2, 1, 2 * (h * h - 1) / d, (1 - h / 0.5003270373239 + h * h) / d};
        reset();
    }

    void reset() noexcept { gain.reset(); rolloff.reset(); }

    [[nodiscard]] double process(double input) noexcept { return rolloff.process(gain.process(input, shelf), dc); }

private:
    BiquadCoefficients shelf, dc;
    Biquad gain, rolloff;
};

class PowerWindow {
public:
    void prepare(std::size_t frames) { history.assign(std::max(std::size_t{1}, frames), 0.0); reset(); }
    void reset() noexcept { head = count = 0; sum = 0.0; }

    void push(double value) noexcept
    {
        if (count < history.size()) {
            sum += value;
            ++count;
        } else {
            sum += value - history[head];
        }
        history[head] = value;
        if (++head == history.size())
            head = 0;
    }

    [[nodiscard]] double average() const noexcept { return sum / static_cast<double>(history.size()); }
    [[nodiscard]] double mean() const noexcept { return std::max(0.0, average()); }

private:
    std::vector<double> history;
    std::size_t head{}, count{};
    double sum{};
};

[[nodiscard]] inline double loudnessDb(double energy) noexcept
{
    return std::max(-120.0, -0.691 + 10 * std::log10(std::max(1e-12, energy)));
}

} // namespace vstifx::dsp
