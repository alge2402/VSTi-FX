#pragma once

#include "parameters/Parameters.h"

namespace vstifx::limiter {

enum Index : std::size_t { ceiling, input, lookahead, release, mode, oversampling, autoRelease, link, bypass };

[[nodiscard]] inline const std::vector<ParameterSpec>& parameterSpecs()
{
    using enum Scale;
    static const std::vector<ParameterSpec> specs{
        {"ceiling_db", "Ceiling", "Output limit relative to full scale", "dB", -24, 0, -1, linear, {}},
        {"input_db", "Input Gain", "Drive into the limiting detector", "dB", -24, 36, 0, linear, {}},
        {"lookahead_ms", "Lookahead", "How far the detector looks ahead within the fixed delay budget", "ms", 0, 20, 5, linear, {}},
        {"release_ms", "Release", "Gain recovery time constant", "ms", 10, 1000, 110, logarithmic, {}},
        {"mode", "Mode", "Use sample peaks or intersample estimates", {}, 0, 1, 1, choice, {"Sample Peak", "True Peak"}},
        {"oversampling", "Oversampling", "Polyphase interpolation factor of the true-peak detector", {}, 0, 2, 1, choice, {"2x", "4x", "8x"}},
        {"auto_release", "Auto Release", "Vary release according to gain reduction", {}, 0, 1, 0, toggle, {"Off", "On"}},
        {"stereo_link_pct", "Stereo Link", "Share attenuation across stereo channels", "%", 0, 100, 100, linear, {}},
        {"bypass", "Bypass", "Pass latency-aligned dry audio", {}, 0, 1, 0, toggle, {"Off", "On"}}
    };
    return specs;
}

} // namespace vstifx::limiter
