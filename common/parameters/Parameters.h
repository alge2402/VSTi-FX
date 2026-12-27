#pragma once

#include <cstdint>
#include <string>
#include <string_view>
#include <vector>

namespace vstifx {

enum class Scale { linear, logarithmic, choice, toggle };

struct ParameterSpec {
    std::string id, name, description, unit;
    float minimum{}, maximum{}, initial{};
    Scale scale{Scale::linear};
    std::vector<std::string> choices;
    bool automatable{true};
};

// Matches JUCE's Studio One compatible VST3 mapping for ASCII IDs.
[[nodiscard]] constexpr std::uint32_t vst3ParameterId(std::string_view id) noexcept
{
    std::uint32_t hash{};
    for (const auto c : id)
        hash = hash * 31 + static_cast<unsigned char>(c);
    return hash & 0x7fffffffu;
}

} // namespace vstifx
