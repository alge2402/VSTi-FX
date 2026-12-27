#pragma once

#include "Ducking.h"
#include "parameters/Parameters.h"

namespace vstifx::ducking {

enum Index : std::size_t { mode, division, modifier, period, offset, depth, mix, attack, release, threshold, bypass, curveStart };
enum Attribute : std::size_t { time, gain, shape };

constexpr std::array<Node, nodeCount> defaultCurve{{
    {0, 0.05, 0}, {0.06, 0.05, 0}, {0.2, 0.26, 0.15}, {0.38, 0.66, -0.15},
    {0.54, 0.92, 0}, {0.7, 1, 0}, {0.85, 1, 0}, {1, 1, 0}
}};

[[nodiscard]] constexpr std::size_t curveIndex(std::size_t node, Attribute attribute) noexcept
{
    return curveStart + node * 3 + attribute;
}

[[nodiscard]] inline const std::vector<ParameterSpec>& parameterSpecs()
{
    using enum Scale;
    static const auto specs = [] {
        std::vector<ParameterSpec> result{
            {"mode", "Mode", "Trigger or synchronise the envelope", {}, 0, 3, 0, choice, {"Host Sync", "Free", "MIDI", "Audio"}},
            {"division", "Division", "Host tempo-synchronised cycle length", {}, 0, 8, 3, choice,
                {"1/32", "1/16", "1/8", "1/4", "1/2", "1 Bar", "2 Bars", "4 Bars", "8 Bars"}},
            {"note_form", "Note Form", "Scale the duration by musical note form", {}, 0, 2, 0, choice, {"Straight", "Triplet", "Dotted"}},
            {"period_ms", "Period", "Length of a free-running or triggered cycle", "ms", 20, 8000, 500, logarithmic, {}},
            {"phase_deg", "Phase", "Offset within the curve", "deg", 0, 360, 0, linear, {}},
            {"depth_pct", "Depth", "Amount by which the curve changes gain", "%", 0, 100, 100, linear, {}},
            {"mix_pct", "Dry/Wet", "Blend between dry and envelope-controlled audio", "%", 0, 100, 100, linear, {}},
            {"attack_ms", "Attack", "Minimum smoothing time when the level drops", "ms", 0.1f, 50, 1, logarithmic, {}},
            {"release_ms", "Release", "Minimum smoothing time when the level rises", "ms", 0.1f, 100, 4, logarithmic, {}},
            {"trigger_db", "Audio Trigger", "Sidechain peak required to begin a curve cycle", "dB", -60, 0, -24, linear, {}},
            {"bypass", "Bypass", "Pass dry audio with a short crossfade", {}, 0, 1, 0, toggle, {"Off", "On"}}
        };
        for (std::size_t i = 0; i < nodeCount; ++i) {
            const auto code = "node" + std::to_string(i + 1);
            const auto name = "Point " + std::to_string(i + 1);
            result.push_back({code + "_time", name + " Time", "Normalised horizontal curve position", {}, 0, 1,
                              static_cast<float>(defaultCurve[i].time), linear, {}, i != 0 && i != nodeCount - 1});
            result.push_back({code + "_gain", name + " Gain", "Curve gain as a linear multiplier", {}, 0, 1,
                              static_cast<float>(defaultCurve[i].gain), linear, {}});
            result.push_back({code + "_shape", name + " Curvature", "Curve segment leaving this point", {}, -1, 1,
                              static_cast<float>(defaultCurve[i].curvature), linear, {}, i != nodeCount - 1});
        }
        return result;
    }();
    return specs;
}

} // namespace vstifx::ducking
