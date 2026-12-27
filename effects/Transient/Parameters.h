#pragma once

#include "parameters/Parameters.h"

namespace vstifx::transient {

enum Index : std::size_t { attack, sustain, sensitivity, split, crossover, output, mix, bypass };

[[nodiscard]] inline const std::vector<ParameterSpec>& parameterSpecs()
{
    using enum Scale;
    static const std::vector<ParameterSpec> specs{
        {"attack_db", "Attack", "Boost or soften the onset of a sound", "dB", -18, 18, 0, linear, {}},
        {"sustain_db", "Sustain", "Raise or lower the part after the onset", "dB", -18, 18, 0, linear, {}},
        {"sensitivity_pct", "Sensitivity", "Weigh smaller and quieter onsets more strongly", "%", 0, 100, 60, linear, {}},
        {"split", "Multiband", "Detect and shape the low and high bands independently", {}, 0, 1, 0, toggle, {"Off", "On"}},
        {"crossover_hz", "Crossover", "Two-band split point", "Hz", 100, 8000, 850, logarithmic, {}},
        {"output_db", "Output", "Apply output gain to the processed path", "dB", -18, 12, 0, linear, {}},
        {"mix_pct", "Mix", "Blend processed and input signals", "%", 0, 100, 100, linear, {}},
        {"bypass", "Bypass", "Blend to the input", {}, 0, 1, 0, toggle, {"Off", "On"}}
    };
    return specs;
}

} // namespace vstifx::transient
