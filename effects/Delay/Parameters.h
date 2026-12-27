#pragma once

#include "parameters/Parameters.h"
#include <array>

namespace vstifx::delay {

enum Index : std::size_t { routing, model, sync, time, division, spread, feedback, cross, lowCut, highCut,
                          modulation, rate, ducking, mix, freeze, bypass };
constexpr std::array<double, 8> beatDivisions{0.125, 0.25, 1.0 / 3, 0.5, 0.75, 1, 2, 4};

[[nodiscard]] inline const std::vector<ParameterSpec>& parameterSpecs()
{
    using enum Scale;
    static const std::vector<ParameterSpec> specs{
        {"routing", "Routing", "Route repeats through mono, stereo or alternating channels", {}, 0, 2, 1, choice, {"Mono", "Stereo", "Ping-Pong"}},
        {"model", "Model", "Crossfade digital delay heads or glide a tape-style head", {}, 0, 1, 0, choice, {"Digital", "Tape"}},
        {"sync", "Tempo Sync", "Calculate repeat time using the host tempo", {}, 0, 1, 0, toggle, {"Off", "On"}},
        {"time_ms", "Time", "Delay time when tempo sync is disabled", "ms", 1, 4000, 375, logarithmic, {}},
        {"division", "Division", "Host tempo division of the repeats", {}, 0, 7, 5, choice,
            {"1/32", "1/16", "1/8 Triplet", "1/8", "1/8 Dotted", "1/4", "1/2", "1/1"}},
        {"spread_pct", "Time Spread", "Offset right delay time relative to left in stereo mode", "%", -50, 50, 0, linear, {}},
        {"feedback_pct", "Feedback", "Amount of signal sent round the delay loop", "%", 0, 96, 36, linear, {}},
        {"cross_pct", "Cross-Feedback", "Fraction of feedback routed to the other channel", "%", 0, 100, 0, linear, {}},
        {"low_cut_hz", "Low Cut", "High-pass filter in the delay feedback", "Hz", 20, 2000, 20, logarithmic, {}},
        {"high_cut_hz", "High Cut", "Low-pass filter in the delay feedback", "Hz", 300, 20000, 20000, logarithmic, {}},
        {"modulation_pct", "Modulation", "Delay time modulation depth", "%", 0, 100, 0, linear, {}},
        {"mod_rate_hz", "Mod Rate", "Delay modulation frequency", "Hz", 0.05f, 5, 0.4f, logarithmic, {}},
        {"ducking_db", "Ducking", "Attenuate repeats during the dry signal", "dB", 0, 24, 0, linear, {}},
        {"mix_pct", "Dry/Wet", "Blend dry signal with repeats", "%", 0, 100, 22, linear, {}},
        {"freeze", "Freeze", "Mute new input and recirculate the stored echoes", {}, 0, 1, 0, toggle, {"Off", "On"}},
        {"bypass", "Bypass", "Pass dry audio with a short crossfade", {}, 0, 1, 0, toggle, {"Off", "On"}}
    };
    return specs;
}

} // namespace vstifx::delay
