#pragma once

#include "parameters/Parameters.h"

namespace vstifx::stereo {

enum Index : std::size_t { width, balance, mid, side, crossover, audition, bassMono, swap, polarityL, polarityR, bypass };

[[nodiscard]] inline const std::vector<ParameterSpec>& parameterSpecs()
{
    using enum Scale;
    static const std::vector<ParameterSpec> specs{
        {"width_pct", "Width", "Scale the side component while preserving mid gain", "%", 0, 200, 100, linear, {}},
        {"balance_pct", "Balance", "Attenuate left or right to adjust balance", "%", -100, 100, 0, linear, {}},
        {"mid_db", "Mid Gain", "Trim the mid component", "dB", -24, 18, 0, linear, {}},
        {"side_db", "Side Gain", "Trim the side component", "dB", -24, 18, 0, linear, {}},
        {"bass_crossover_hz", "Bass Crossover", "Frequency of the bass mono crossover", "Hz", 30, 600, 125, logarithmic, {}},
        {"audit", "Monitor", "Hear the stereo image, mono sum, or only the side component", {}, 0, 2, 0, choice, {"Stereo", "Mono", "Side"}},
        {"bass_mono", "Bass Mono", "Remove side signal below the crossover", {}, 0, 1, 0, toggle, {"Off", "On"}},
        {"swap", "Swap L/R", "Swap the input channels", {}, 0, 1, 0, toggle, {"Off", "On"}},
        {"invert_left", "Invert Left", "Reverse the polarity of the left channel", {}, 0, 1, 0, toggle, {"Off", "On"}},
        {"invert_right", "Invert Right", "Reverse the polarity of the right channel", {}, 0, 1, 0, toggle, {"Off", "On"}},
        {"bypass", "Bypass", "Pass dry audio with a crossfade", {}, 0, 1, 0, toggle, {"Off", "On"}}
    };
    return specs;
}

} // namespace vstifx::stereo
