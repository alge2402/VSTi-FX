#pragma once

#include "parameters/Parameters.h"

namespace vstifx::chorus {

enum Index : std::size_t { mode, wave, rate, depth, feedback, stereoPhase, sync, division, mix, bypass };

[[nodiscard]] inline const std::vector<ParameterSpec>& parameterSpecs()
{
    using enum Scale;
    static const std::vector<ParameterSpec> specs{
        {"mode", "Mode", "Select the modulation circuit", {}, 0, 6, 0, choice,
            {"Chorus", "Ensemble", "Flanger", "Phaser", "Vibrato", "Tremolo", "Auto-Pan"}},
        {"wave", "LFO Shape", "Shape of the modulation oscillator", {}, 0, 4, 0, choice, {"Sine", "Triangle", "Ramp Up", "Ramp Down", "Square"}},
        {"rate_hz", "Rate", "Free-running LFO frequency", "Hz", 0.03f, 20, 0.65f, logarithmic, {}},
        {"depth_pct", "Depth", "Modulation excursion", "%", 0, 100, 45, linear, {}},
        {"feedback_pct", "Feedback", "Signed regeneration for flanger and phaser", "%", -85, 85, 0, linear, {}},
        {"phase_deg", "Stereo Phase", "Right channel phase offset", "deg", 0, 180, 90, linear, {}},
        {"sync", "Tempo Sync", "Derive LFO rate from the host tempo", {}, 0, 1, 0, toggle, {"Off", "On"}},
        {"division", "LFO Period", "Musical period used in Tempo Sync", {}, 0, 7, 3, choice,
            {"1/16", "1/8", "1/8 Dotted", "1/4", "1/4 Dotted", "1/2", "1 Bar (4/4)", "2 Bars (4/4)"}},
        {"mix_pct", "Mix", "Blend the effect against the input", "%", 0, 100, 50, linear, {}},
        {"bypass", "Bypass", "Blend to the input", {}, 0, 1, 0, toggle, {"Off", "On"}}
    };
    return specs;
}

} // namespace vstifx::chorus
