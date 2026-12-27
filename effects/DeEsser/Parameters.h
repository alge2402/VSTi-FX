#pragma once

#include "parameters/Parameters.h"

namespace vstifx::deesser {

enum Index : std::size_t { low, high, threshold, range, attack, release, mode, autoSense, listen, bypass };

[[nodiscard]] inline const std::vector<ParameterSpec>& parameterSpecs()
{
    using enum Scale;
    static const std::vector<ParameterSpec> specs{
        {"low_hz", "Band Low", "High-pass edge of the sibilance detector and split band", "Hz", 1000, 12500, 4500, logarithmic, {}},
        {"high_hz", "Band High", "Low-pass edge of the sibilance detector and split band", "Hz", 1800, 20000, 10500, logarithmic, {}},
        {"threshold_db", "Threshold", "Manual detector threshold or automatic sensitivity offset", "dB", -65, -2, -29, linear, {}},
        {"range_db", "Range", "Maximum gain reduction", "dB", 0, 30, 10, linear, {}},
        {"attack_ms", "Attack", "Gain reduction onset time constant", "ms", 0.15f, 35, 1.5f, logarithmic, {}},
        {"release_ms", "Release", "Gain reduction recovery time constant", "ms", 5, 550, 65, logarithmic, {}},
        {"mode", "Processing", "Reduce the whole signal or only the sibilance band", {}, 0, 1, 1, choice, {"Broadband", "Split Band"}},
        {"auto_sensitivity", "Auto Sensitivity", "Adapt the threshold to recent broadband signal level", {}, 0, 1, 0, toggle, {"Off", "On"}},
        {"listen", "Listen", "Audition the band selected by the detector filters", {}, 0, 1, 0, toggle, {"Off", "On"}},
        {"bypass", "Bypass", "Blend to the input", {}, 0, 1, 0, toggle, {"Off", "On"}}
    };
    return specs;
}

} // namespace vstifx::deesser
