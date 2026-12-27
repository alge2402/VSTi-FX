#pragma once

#include <algorithm>
#include <cmath>

namespace vstifx::saturation {

enum class Shape { tube, tape, transistor, soft, hard, cubic };

[[nodiscard]] inline double shape(Shape mode, double sample) noexcept
{
    switch (mode) {
        case Shape::tube:       return sample >= 0 ? std::tanh(sample) : 0.78 * std::tanh(sample / 0.78);
        case Shape::tape:       return std::atan(1.38 * sample) * 0.724637681;
        case Shape::transistor: return -std::expm1(-(sample >= 0 ? sample : -sample * 1.22)) * (sample >= 0 ? 1 : -0.82);
        case Shape::soft:       return std::tanh(sample);
        case Shape::hard:       return std::clamp(sample, -1.0, 1.0);
        case Shape::cubic: {
            const auto v = std::clamp(sample, -1.0, 1.0);
            return v - (v * v * v) / 3;
        }
    }
    return 0;
}

} // namespace vstifx::saturation
