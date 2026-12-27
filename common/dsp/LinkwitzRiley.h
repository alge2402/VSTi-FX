#pragma once

#include "Biquad.h"
#include <array>

namespace vstifx::dsp {

class LinkwitzRiley {
public:
    struct Coefficients {
        BiquadCoefficients low, high, alignment;

        [[nodiscard]] static Coefficients design(double rate, double crossover) noexcept
        {
            constexpr double butterworthQ = 0.7071067811865476;
            const auto low = BiquadCoefficients::design(FilterType::lowPass, rate, crossover, 0, butterworthQ);
            const auto high = BiquadCoefficients::design(FilterType::highPass, rate, crossover, 0, butterworthQ);
            return {low, high, {low.a2, low.a1, 1, low.a1, low.a2}};
        }

        [[nodiscard]] Coefficients towards(const Coefficients& target, double amount) const noexcept
        {
            return {low.towards(target.low, amount), high.towards(target.high, amount), alignment.towards(target.alignment, amount)};
        }
    };

    [[nodiscard]] std::array<double, 2> process(double input, const Coefficients& c) noexcept
    {
        return {low[1].process(low[0].process(input, c.low), c.low),
                high[1].process(high[0].process(input, c.high), c.high)};
    }

private:
    std::array<Biquad, 2> low, high;
};

} // namespace vstifx::dsp
