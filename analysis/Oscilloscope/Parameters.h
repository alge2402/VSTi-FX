#pragma once

#include "parameters/Parameters.h"

namespace vstifx::scope {

enum Index : std::size_t { duration, channels, trigger, source, edge, level, gain, freeze };

inline const std::vector<ParameterSpec>& parameterSpecs()
{
    using enum Scale;
    static const std::vector<ParameterSpec> specs{
        {"duration_ms", "Time Basis", "Duration across the plot", "ms", 0.5f, 500, 20, logarithmic, {}},
        {"channels", "Channels", "Overlay, compare, or isolate channels", {}, 0, 4, 0, choice,
            {"Stereo Overlay", "Stereo Stacked", "Mid / Side", "Left", "Right"}},
        {"trigger", "Trigger", "Free running, trigger with fallback, or trigger only", {}, 0, 2, 1, choice, {"Free", "Auto", "Normal"}},
        {"trigger_source", "Trigger Source", "Channel used for edge detection", {}, 0, 2, 0, choice, {"Left", "Right", "Mid"}},
        {"trigger_edge", "Trigger Edge", "Crossing direction", {}, 0, 1, 0, choice, {"Rising", "Falling"}},
        {"trigger_level", "Trigger Level", "Amplitude threshold for edge detection", {}, -1, 1, 0, linear, {}},
        {"display_gain_db", "Display Gain", "Scale the waveform on screen", "dB", -18, 30, 0, linear, {}},
        {"freeze", "Freeze", "Hold the most recent complete trace", {}, 0, 1, 0, toggle, {"Off", "On"}}
    };
    return specs;
}

} // namespace vstifx::scope
