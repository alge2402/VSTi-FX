#pragma once

#include "Multiband.h"
#include "parameters/Parameters.h"

namespace vstifx::multiband {

enum Index : std::size_t { bandCount, crossover1, crossover2, crossover3, crossover4, stereoLink, source, bypass, bandStart };
enum BandIndex : std::size_t { threshold, ratio, attack, release, makeup, expansion, solo, mute, controlsPerBand };

[[nodiscard]] constexpr std::size_t bandIndex(std::size_t band, BandIndex control) noexcept
{
    return bandStart + band * controlsPerBand + control;
}

[[nodiscard]] inline const std::vector<ParameterSpec>& parameterSpecs()
{
    using enum Scale;
    static const auto specs = [] {
        std::vector<ParameterSpec> result{
            {"bands", "Band Count", "Number of frequency bands", {}, 0, 3, 1, choice, {"2", "3", "4", "5"}},
            {"crossover_1_hz", "Crossover 1", "Boundary between bands 1 and 2", "Hz", 30, 18000, 120, logarithmic, {}},
            {"crossover_2_hz", "Crossover 2", "Boundary between bands 2 and 3", "Hz", 30, 18000, 420, logarithmic, {}},
            {"crossover_3_hz", "Crossover 3", "Boundary between bands 3 and 4", "Hz", 30, 18000, 1900, logarithmic, {}},
            {"crossover_4_hz", "Crossover 4", "Boundary between bands 4 and 5", "Hz", 30, 18000, 6200, logarithmic, {}},
            {"link_pct", "Stereo Link", "Link the channel detectors within each band", "%", 0, 100, 100, linear, {}},
            {"source", "Detector Source", "Use the main input or the VST3 auxiliary input", {}, 0, 1, 0, choice, {"Internal", "External"}},
            {"bypass", "Bypass", "Pass dry audio with a crossfade", {}, 0, 1, 0, toggle, {"Off", "On"}}
        };
        for (std::size_t i = 0; i < maximumBands; ++i) {
            const auto code = "band" + std::to_string(i + 1) + "_";
            const auto name = "Band " + std::to_string(i + 1) + " ";
            result.push_back({code + "threshold_db", name + "Threshold", "Level above which compression starts and below which expansion starts", "dB", -60, 0, -18, linear, {}});
            result.push_back({code + "ratio", name + "Ratio", "Compression ratio above the threshold", ":1", 1, 20, 1, logarithmic, {}});
            result.push_back({code + "attack_ms", name + "Attack", "Gain reduction attack time", "ms", 0.1f, 160, 15, logarithmic, {}});
            result.push_back({code + "release_ms", name + "Release", "Gain reduction release time", "ms", 8, 1700, 110, logarithmic, {}});
            result.push_back({code + "makeup_db", name + "Makeup", "Gain after dynamics", "dB", -18, 24, 0, linear, {}});
            result.push_back({code + "expansion", name + "Expansion", "Downward expansion ratio below the threshold", ":1", 1, 6, 1, linear, {}});
            result.push_back({code + "solo", name + "Solo", "Hear the soloed bands", {}, 0, 1, 0, toggle, {"Off", "On"}});
            result.push_back({code + "mute", name + "Mute", "Remove this band from the sum", {}, 0, 1, 0, toggle, {"Off", "On"}});
        }
        return result;
    }();
    return specs;
}

} // namespace vstifx::multiband
