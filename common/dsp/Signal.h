#pragma once

#include <algorithm>
#include <cmath>
#include <concepts>
#include <cstddef>
#include <numbers>
#include <vector>

namespace vstifx::dsp {

template <std::floating_point T>
[[nodiscard]] T finiteSample(T value) noexcept
{
    return std::isfinite(value) && std::abs(value) >= T{1e-30} ? value : T{};
}

template <std::floating_point T>
[[nodiscard]] T gainFromDb(T decibels) noexcept
{
    return std::pow(T{10}, decibels / T{20});
}

template <std::floating_point T>
struct Stereo {
    T first{};
    T second{};

    [[nodiscard]] Stereo sumAndDifference() const noexcept
    {
        constexpr auto factor = std::numbers::sqrt2_v<T> / T{2};
        return {(first + second) * factor, (first - second) * factor};
    }
};

template <std::floating_point T>
class LinearSmoother {
public:
    void prepare(double sampleRate, double seconds, T initial) noexcept
    {
        length = static_cast<std::size_t>(std::max(1.0, std::round(sampleRate * seconds)));
        reset(initial);
    }

    void reset(T value) noexcept
    {
        current = target = value;
        remaining = 0;
    }

    void setTarget(T value) noexcept
    {
        if (value == target || !std::isfinite(value))
            return;
        target = value;
        remaining = length;
        step = (target - current) / static_cast<T>(length);
    }

    [[nodiscard]] T next() noexcept
    {
        if (remaining > 0) {
            current += step;
            if (--remaining == 0)
                current = target;
        }
        return current;
    }

private:
    std::size_t length{1}, remaining{};
    T current{}, target{}, step{};
};

template <std::floating_point T>
class DelayLine {
public:
    void prepare(std::size_t maximumDelay) { samples.assign(maximumDelay + 1, T{}); write = 0; }
    void reset() noexcept { std::fill(samples.begin(), samples.end(), T{}); write = 0; }

    // At delay zero, return the current input. prepare() must precede processing.
    [[nodiscard]] T process(T input, std::size_t delay) noexcept
    {
        if (samples.empty())
            return input;
        delay = std::min(delay, samples.size() - 1);
        samples[write] = input;
        const auto output = samples[(write + samples.size() - delay) % samples.size()];
        if (++write == samples.size())
            write = 0;
        return output;
    }

private:
    std::vector<T> samples;
    std::size_t write{};
};

} // namespace vstifx::dsp
