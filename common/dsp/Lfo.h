#pragma once

#include "Signal.h"
#include <array>

namespace vstifx::dsp {

enum class Wave { sine, triangle, up, down, square };
inline constexpr std::array<double, 8> divisionInBeats{0.25, 0.5, 0.75, 1, 1.5, 2, 4, 8};

inline double wrapPhase(double cycle) noexcept
{
    return cycle - std::floor(cycle);
}

inline double lfo(Wave wave, double cycle) noexcept
{
    const auto phase = wrapPhase(cycle);
    switch (wave) {
        case Wave::triangle: return 1 - 4 * std::abs(phase - 0.5);
        case Wave::up: return 2 * phase - 1;
        case Wave::down: return 1 - 2 * phase;
        case Wave::square: return phase < 0.5 ? 1 : -1;
        case Wave::sine: return std::sin(2 * std::numbers::pi * phase);
    }
    return 0;
}

} // namespace vstifx::dsp
