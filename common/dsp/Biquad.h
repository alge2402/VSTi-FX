#pragma once

#include "Signal.h"

#include <complex>
#include <utility>

namespace vstifx::dsp {

enum class FilterType { bell, lowShelf, highShelf, notch, highPass, lowPass, bandPass };

struct BiquadCoefficients {
    double b0{1.0}, b1{}, b2{}, a1{}, a2{};

    [[nodiscard]] static BiquadCoefficients design(FilterType type, double rate,
                                                   double frequency, double db, double q) noexcept
    {
        const auto angle = 2.0 * std::numbers::pi * std::clamp(frequency, 1.0, rate * 0.475) / rate;
        const auto cosine = std::cos(angle);
        const auto alpha = std::sin(angle) / (2.0 * q);
        const auto a = std::pow(10.0, db / 40.0);
        const auto normalise = [](double x0, double x1, double x2, double y0, double y1, double y2) {
            return BiquadCoefficients{x0 / y0, x1 / y0, x2 / y0, y1 / y0, y2 / y0};
        };
        switch (type) {
            case FilterType::bell:
                return normalise(1 + alpha * a, -2 * cosine, 1 - alpha * a,
                                 1 + alpha / a, -2 * cosine, 1 - alpha / a);
            case FilterType::notch:
                return normalise(1, -2 * cosine, 1, 1 + alpha, -2 * cosine, 1 - alpha);
            case FilterType::bandPass:
                return normalise(alpha, 0, -alpha, 1 + alpha, -2 * cosine, 1 - alpha);
            case FilterType::highPass: {
                const auto edge = (1 + cosine) * 0.5;
                return normalise(edge, -2 * edge, edge, 1 + alpha, -2 * cosine, 1 - alpha);
            }
            case FilterType::lowPass: {
                const auto edge = (1 - cosine) * 0.5;
                return normalise(edge, 2 * edge, edge, 1 + alpha, -2 * cosine, 1 - alpha);
            }
            case FilterType::lowShelf: {
                const auto plus = a + 1;
                const auto minus = a - 1;
                const auto damping = 2 * std::sqrt(a) * alpha;
                return normalise(a * (plus - minus * cosine + damping), 2 * a * (minus - plus * cosine),
                                 a * (plus - minus * cosine - damping), plus + minus * cosine + damping,
                                 -2 * (minus + plus * cosine), plus + minus * cosine - damping);
            }
            case FilterType::highShelf: {
                const auto plus = a + 1;
                const auto minus = a - 1;
                const auto damping = 2 * std::sqrt(a) * alpha;
                return normalise(a * (plus + minus * cosine + damping), -2 * a * (minus + plus * cosine),
                                 a * (plus + minus * cosine - damping), plus - minus * cosine + damping,
                                 2 * (minus - plus * cosine), plus - minus * cosine - damping);
            }
        }
        return {};
    }

    [[nodiscard]] BiquadCoefficients towards(const BiquadCoefficients& target, double amount) const noexcept
    {
        return {std::lerp(b0, target.b0, amount), std::lerp(b1, target.b1, amount),
                std::lerp(b2, target.b2, amount), std::lerp(a1, target.a1, amount),
                std::lerp(a2, target.a2, amount)};
    }

    [[nodiscard]] std::complex<double> response(double rate, double frequency) const noexcept
    {
        const auto z = std::polar(1.0, -2.0 * std::numbers::pi * frequency / rate);
        return (b0 + z * (b1 + z * b2)) / (1.0 + z * (a1 + z * a2));
    }
};

// Transposed direct form II with double-precision accumulators.
class Biquad {
public:
    void reset() noexcept { first = second = 0.0; }

    [[nodiscard]] double process(double input, const BiquadCoefficients& c) noexcept
    {
        const auto output = finiteSample(c.b0 * input + first);
        first = finiteSample(c.b1 * input - c.a1 * output + second);
        second = finiteSample(c.b2 * input - c.a2 * output);
        return output;
    }

private:
    double first{}, second{};
};

} // namespace vstifx::dsp
