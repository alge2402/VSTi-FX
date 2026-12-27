#pragma once

#include "parameters/Parameters.h"

namespace vstifx::reverb {

enum Index : std::size_t { model, predelay, decay, early, diffusion, damping, lowCut, highCut, modulation, width, mix, freeze, bypass };

[[nodiscard]] inline const std::vector<ParameterSpec>& parameterSpecs()
{
    using enum Scale;
    static const std::vector<ParameterSpec> specs{
        {"model", "Algorithm", "Choose the room geometry and density", {}, 0, 4, 1, choice, {"Room", "Hall", "Plate", "Chamber", "Ambient"}},
        {"predelay_ms", "Pre-Delay", "Time before the first reverb input", "ms", 0, 250, 22, linear, {}},
        {"decay_s", "Decay", "Approximate mid-band reverberation time to lose 60 dB", "s", 0.1f, 35, 2.4f, logarithmic, {}},
        {"early_pct", "Early Reflections", "Mix early reflections with the diffuse reverb field", "%", 0, 100, 25, linear, {}},
        {"diffusion_pct", "Diffusion", "Controls density of the input diffusion network", "%", 0, 100, 70, linear, {}},
        {"damping_pct", "Damping", "Absorb high frequencies in the recirculating field", "%", 0, 100, 45, linear, {}},
        {"low_cut_hz", "Low Cut", "High-pass filter on the wet output", "Hz", 20, 2000, 70, logarithmic, {}},
        {"high_cut_hz", "High Cut", "Low-pass filter on the wet output", "Hz", 300, 20000, 11500, logarithmic, {}},
        {"modulation_pct", "Modulation", "Modulate delay taps to reduce stationary resonances", "%", 0, 100, 28, linear, {}},
        {"width_pct", "Stereo Width", "Scale the side component of the wet signal", "%", 0, 200, 100, linear, {}},
        {"mix_pct", "Dry/Wet", "Blend dry and reverberated audio", "%", 0, 100, 22, linear, {}},
        {"freeze", "Freeze", "Hold the field and fade out new input", {}, 0, 1, 0, toggle, {"Off", "On"}},
        {"bypass", "Bypass", "Pass dry audio with a short crossfade", {}, 0, 1, 0, toggle, {"Off", "On"}}
    };
    return specs;
}

} // namespace vstifx::reverb
