#pragma once

#include "parameters/Parameters.h"

namespace vstifx::compressor {

enum Index : std::size_t { threshold, ratio, attack, release, knee, makeup, lookahead, mix, stereoLink, sideHighPass,
                          sideLowPass, autoRelease, detectorMode, topology, source, listen, bypass, count };

[[nodiscard]] inline const std::vector<ParameterSpec>& parameterSpecs()
{
    using enum Scale;
    static const std::vector<ParameterSpec> specs{
        {"threshold_db", "Threshold", "Level above which gain reduction engages", "dB", -60, 0, -18, linear, {}},
        {"ratio", "Ratio", "Compression ratio above the threshold", ":1", 1, 30, 4, logarithmic, {}},
        {"attack_ms", "Attack", "Gain reduction attack time constant", "ms", 0.1f, 150, 10, logarithmic, {}},
        {"release_ms", "Release", "Gain recovery time constant", "ms", 10, 1500, 110, logarithmic, {}},
        {"knee_db", "Knee", "Soft-knee width. Zero selects hard knee", "dB", 0, 36, 6, linear, {}},
        {"makeup_db", "Makeup", "Gain added to the compressed path", "dB", -6, 30, 0, linear, {}},
        {"lookahead_ms", "Lookahead", "Detector lead for feedforward or external control", "ms", 0, 20, 2, linear, {}},
        {"mix_pct", "Parallel", "Blend between compressed and latency-aligned dry audio", "%", 0, 100, 100, linear, {}},
        {"stereo_link_pct", "Stereo Link", "How strongly the louder detector links stereo gain", "%", 0, 100, 100, linear, {}},
        {"sc_hpf_hz", "SC Low Cut", "High-pass detector filter. At 20 Hz the filter is bypassed", "Hz", 20, 1600, 20, logarithmic, {}},
        {"sc_lpf_hz", "SC High Cut", "Low-pass detector filter. At 20 kHz the filter is bypassed", "Hz", 120, 20000, 20000, logarithmic, {}},
        {"auto_release", "Auto Release", "Vary release according to gain reduction", {}, 0, 1, 0, toggle, {"Off", "On"}},
        {"detector", "Detector", "Select sample peak or smoothed RMS detection", {}, 0, 1, 0, choice, {"Peak", "RMS"}},
        {"topology", "Topology", "Select feedforward or internal feedback detection", {}, 0, 1, 0, choice, {"Feedforward", "Feedback"}},
        {"sc_source", "SC Source", "Use the main input or the host auxiliary input", {}, 0, 1, 0, choice, {"Internal", "External"}},
        {"sc_listen", "SC Listen", "Route the filtered sidechain signal to the output", {}, 0, 1, 0, toggle, {"Off", "On"}},
        {"bypass", "Bypass", "Pass latency-aligned dry audio", {}, 0, 1, 0, toggle, {"Off", "On"}}
    };
    return specs;
}

} // namespace vstifx::compressor
