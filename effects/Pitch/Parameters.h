#pragma once

#include "parameters/Parameters.h"

namespace vstifx::pitch {

enum Index : std::size_t { scale, root, strength, retune, humanize, transpose, formants, quality, mix, bypass };

inline const std::vector<ParameterSpec>& parameterSpecs()
{
    using enum Scale;
    static const std::vector<ParameterSpec> specs{
        {"scale", "Scale", "Allowed target intervals for automatic correction", {}, 0, 4, 0, choice,
            {"Chromatic", "Major", "Natural Minor", "Major Pentatonic", "Minor Pentatonic"}},
        {"root", "Key", "Root note of the chosen scale", {}, 0, 11, 0, choice,
            {"C", "C#", "D", "D#", "E", "F", "F#", "G", "G#", "A", "A#", "B"}},
        {"strength_pct", "Correction", "Blend pitch correction relative to the target note", "%", 0, 100, 100, linear, {}},
        {"retune_ms", "Retune Speed", "Time constant for correction", "ms", 2, 450, 45, logarithmic, {}},
        {"humanize_pct", "Humanize", "Retain more variation on stable notes", "%", 0, 100, 25, linear, {}},
        {"shift_st", "Pitch Shift", "Transpose the corrected or uncorrected signal", "st", -12, 12, 0, linear, {}},
        {"formants_pct", "Preserve Formants", "Keep more of the spectral envelope in its original frequency region", "%", 0, 100, 70, linear, {}},
        {"quality", "Quality", "Select by host render mode or force realtime / high quality", {}, 0, 2, 0, choice,
            {"Host Auto", "Realtime", "High Quality"}, false},
        {"mix_pct", "Mix", "Blend timing-aligned direct and shifted paths", "%", 0, 100, 100, linear, {}},
        {"bypass", "Bypass", "Blend to latency-compensated input", {}, 0, 1, 0, toggle, {"Off", "On"}}
    };
    return specs;
}

} // namespace vstifx::pitch
