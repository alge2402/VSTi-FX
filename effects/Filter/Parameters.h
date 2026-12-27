#pragma once

#include "parameters/Parameters.h"

namespace vstifx::filter {

enum Index : std::size_t { mode, model, slope, cutoff, q, drive, wave, rate, sync, division, lfoDepth, envDepth, attack, release, mix, bypass };

inline const std::vector<ParameterSpec>& parameterSpecs()
{
    using enum Scale;
    static const std::vector<ParameterSpec> specs{
        {"mode", "Mode", "Filter topology", {}, 0, 4, 0, choice, {"Low-Pass", "High-Pass", "Band-Pass", "Notch", "Comb"}},
        {"model", "Model", "Select clean, soft saturation or stronger inter-stage saturation", {}, 0, 2, 0, choice, {"Clean", "Warm", "Driven"}},
        {"stages", "Slope", "Number of cascaded sections outside Comb mode", {}, 0, 3, 0, choice, {"1 × 12 dB", "2 × 12 dB", "3 × 12 dB", "4 × 12 dB"}},
        {"cutoff_hz", "Cutoff", "Corner, center or comb-notch spacing", "Hz", 20, 20000, 1800, logarithmic, {}},
        {"q", "Resonance", "Filter Q or comb notch depth", {}, 0.25f, 9, 0.70710678f, logarithmic, {}},
        {"drive_db", "Drive", "Gain before the filter circuit", "dB", 0, 24, 0, linear, {}},
        {"wave", "LFO Shape", "Shape of the cutoff oscillator", {}, 0, 4, 0, choice, {"Sine", "Triangle", "Ramp Up", "Ramp Down", "Square"}},
        {"rate_hz", "LFO Rate", "Free-running modulation rate", "Hz", 0.03f, 20, 0.7f, logarithmic, {}},
        {"sync", "Tempo Sync", "Derive LFO rate from the host tempo", {}, 0, 1, 0, toggle, {"Off", "On"}},
        {"division", "LFO Period", "Musical period used in Tempo Sync", {}, 0, 7, 3, choice,
            {"1/16", "1/8", "1/8 Dotted", "1/4", "1/4 Dotted", "1/2", "1 Bar (4/4)", "2 Bars (4/4)"}},
        {"lfo_oct", "LFO Depth", "Bipolar cutoff shift", "oct", 0, 4, 0, linear, {}},
        {"env_oct", "Envelope Depth", "Cutoff shift at a loud input level", "oct", -4, 4, 0, linear, {}},
        {"attack_ms", "Env Attack", "Envelope follower attack", "ms", 0.3f, 250, 5, logarithmic, {}},
        {"release_ms", "Env Release", "Envelope follower release", "ms", 4, 2000, 90, logarithmic, {}},
        {"mix_pct", "Mix", "Blend filtered and direct signal", "%", 0, 100, 100, linear, {}},
        {"bypass", "Bypass", "Blend to the input", {}, 0, 1, 0, toggle, {"Off", "On"}}
    };
    return specs;
}

} // namespace vstifx::filter
