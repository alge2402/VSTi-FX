#pragma once

#include "Gate.h"
#include "parameters/Parameters.h"

namespace vstifx::gate {

enum Index : std::size_t { mode, threshold, attack, hold, release, hysteresis, range, ratio, hpf, lpf, source, division, bypass, patternStart };

[[nodiscard]] inline const std::vector<ParameterSpec>& parameterSpecs()
{
    using enum Scale;
    static const auto specs = [] {
        std::vector<ParameterSpec> result{
            {"mode", "Mode", "Select a noise gate, downward expander or rhythmic gate", {}, 0, 2, 0, choice, {"Gate", "Expander", "Rhythm"}},
            {"threshold_db", "Threshold", "Detector level required to open the gate", "dB", -78, 0, -32, linear, {}},
            {"attack_ms", "Attack", "Gain recovery time when opening the gate", "ms", 0.1f, 150, 1.5f, logarithmic, {}},
            {"hold_ms", "Hold", "Keep the gate open after signal falls below the threshold", "ms", 0, 500, 35, linear, {}},
            {"release_ms", "Release", "Fade-out time when closing the gate", "ms", 2, 2000, 90, logarithmic, {}},
            {"hysteresis_db", "Hysteresis", "How far the closing threshold lies below the opening threshold", "dB", 0, 24, 4, linear, {}},
            {"range_db", "Range", "Maximum attenuation when the gate closes", "dB", 0, 90, 60, linear, {}},
            {"ratio", "Expansion Ratio", "Downward expansion ratio below threshold", ":1", 1, 8, 2, linear, {}},
            {"sc_hpf_hz", "SC Low Cut", "High-pass filter in the detector path", "Hz", 20, 2000, 20, logarithmic, {}},
            {"sc_lpf_hz", "SC High Cut", "Low-pass filter in the detector path", "Hz", 300, 20000, 20000, logarithmic, {}},
            {"source", "Detector Source", "Route the host auxiliary input into detection", {}, 0, 1, 0, choice, {"Internal", "External"}},
            {"division", "Pattern Length", "Duration of the 16-step cycle at host tempo", {}, 0, 3, 1, choice,
                {"Half Bar", "1 Bar", "2 Bars", "4 Bars"}},
            {"bypass", "Bypass", "Pass dry audio with a crossfade", {}, 0, 1, 0, toggle, {"Off", "On"}}
        };
        for (std::size_t i = 0; i < stepCount; ++i) {
            const auto number = std::to_string(i + 1);
            result.push_back({"step" + number, "Step " + number, "Open the gate during this rhythmic step", {}, 0, 1,
                initialPattern[i] ? 1.0f : 0.0f, toggle, {"Off", "On"}});
        }
        return result;
    }();
    return specs;
}

} // namespace vstifx::gate
