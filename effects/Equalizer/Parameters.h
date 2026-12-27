#pragma once

#include "Equalizer.h"
#include "parameters/Parameters.h"

namespace vstifx::eq {

enum Param : std::size_t { outputDb, autoGain, bypass, lowOn, lowHz, lowSlope, highOn, highHz, highSlope, bandStart };
enum BandParam : std::size_t { enabled, type, frequency, gain, q, route, bandParameterCount };
constexpr std::size_t parameterCount = bandStart + bandCount * bandParameterCount;

[[nodiscard]] constexpr std::size_t bandIndex(std::size_t band, BandParam parameter) noexcept
{
    return bandStart + band * bandParameterCount + parameter;
}

[[nodiscard]] inline const std::vector<ParameterSpec>& parameterSpecs()
{
    static const auto parameters = [] {
        std::vector<ParameterSpec> result;
        result.reserve(parameterCount);
        const auto toggle = [&](std::string id, std::string name, std::string description, bool initial) {
            result.push_back({std::move(id), std::move(name), std::move(description), {}, 0, 1,
                              initial ? 1.0f : 0.0f, Scale::toggle, {"Off", "On"}});
        };
        const auto scalar = [&](std::string id, std::string name, std::string description, std::string unit,
                                float minimum, float maximum, float initial, Scale scale = Scale::linear) {
            result.push_back({std::move(id), std::move(name), std::move(description), std::move(unit),
                              minimum, maximum, initial, scale, {}});
        };
        const auto choice = [&](std::string id, std::string name, std::string description, std::string unit,
                                const std::vector<std::string>& choices, int initial = 0) {
            result.push_back({std::move(id), std::move(name), std::move(description), std::move(unit), 0,
                              static_cast<float>(choices.size() - 1), static_cast<float>(initial), Scale::choice, choices});
        };
        scalar("output_db", "Output", "Post-EQ output trim", "dB", -24, 24, 0);
        toggle("auto_gain", "Auto Gain", "Compensate estimated average spectral gain", false);
        toggle("bypass", "Bypass", "Crossfade to the unprocessed signal", false);
        const std::vector<std::string> slopes{"12", "24", "36", "48"};
        for (const bool low : {true, false}) {
            const std::string id = low ? "low_cut_" : "high_cut_";
            const std::string name = low ? "Low Cut " : "High Cut ";
            toggle(id + "on", name + "On", "Enable the Butterworth cut", false);
            scalar(id + "hz", name + "Frequency", "Cut frequency, limited by the sample rate", "Hz",
                   20, 20000, low ? 35.0f : 18000.0f, Scale::logarithmic);
            choice(id + "slope", name + "Slope", "Select the number of cascaded second-order stages", "dB/oct", slopes);
        }
        for (std::size_t i = 0; i < bandCount; ++i) {
            const auto number = std::to_string(i + 1);
            const auto id = "band" + number + "_";
            const auto name = "Band " + number + " ";
            toggle(id + "on", name + "On", "Enable this parametric band", i < 4);
            choice(id + "type", name + "Type", "Select the filter response", {}, {"Bell", "Low Shelf", "High Shelf", "Notch"});
            scalar(id + "hz", name + "Frequency", "Centre or corner frequency, limited by the sample rate", "Hz",
                   20.f, 20000.f, static_cast<float>(initialFrequencies[i]), Scale::logarithmic);
            scalar(id + "db", name + "Gain", "Boost or cut for bell and shelf filters", "dB", -18, 18, 0);
            scalar(id + "q", name + "Q", "Resonance or bandwidth factor", {}, 0.15f, 18.f, static_cast<float>(defaultQ), Scale::logarithmic);
            choice(id + "route", name + "Channel", "Select the stereo channel or matrix component", {},
                   {"Stereo", "Left", "Right", "Mid", "Side"});
        }
        return result;
    }();
    return parameters;
}

} // namespace vstifx::eq
