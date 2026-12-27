#pragma once

#include "parameters/Parameters.h"

namespace vstifx::saturation {

enum Index : std::size_t { model, input, drive, bias, tone, output, mix, oversampling, compensate, bypass };

[[nodiscard]] inline const std::vector<ParameterSpec>& parameterSpecs()
{
    using enum Scale;
    static const std::vector<ParameterSpec> specs{
        {"model", "Model", "Select the nonlinear transfer curve", {}, 0, 5, 0, choice,
            {"Tube", "Tape", "Transistor", "Soft Clip", "Hard Clip", "Waveshape"}},
        {"input_db", "Input Gain", "Trim before the drive stage", "dB", -24, 24, 0, linear, {}},
        {"drive_db", "Drive", "Level feeding the nonlinear curve", "dB", -6, 36, 6, linear, {}},
        {"bias", "Bias", "Offset the curve and change harmonic symmetry", {}, -0.6f, 0.6f, 0, linear, {}},
        {"tone_hz", "Tone", "Low-pass corner frequency of the coloured path", "Hz", 650, 20000, 17500, logarithmic, {}},
        {"output_db", "Output Gain", "Trim after dry and wet signals are combined", "dB", -24, 24, 0, linear, {}},
        {"mix_pct", "Dry/Wet", "Blend the distorted and latency-aligned dry signals", "%", 0, 100, 100, linear, {}},
        {"oversampling", "Oversampling", "Run the nonlinear processor at a multiple of the host sample rate", {}, 0, 3, 2, choice,
            {"Off", "2x", "4x", "8x"}},
        {"compensate", "Auto Gain", "Apply approximate drive-dependent make-down gain", {}, 0, 1, 0, toggle, {"Off", "On"}},
        {"bypass", "Bypass", "Pass latency-aligned input audio", {}, 0, 1, 0, toggle, {"Off", "On"}}
    };
    return specs;
}

} // namespace vstifx::saturation
