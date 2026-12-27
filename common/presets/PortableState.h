#pragma once

#include "parameters/Parameters.h"

#include <juce_audio_processors/juce_audio_processors.h>
#include <algorithm>
#include <charconv>
#include <cmath>

namespace vstifx::presets {

inline juce::ValueTree checkedState(const juce::XmlElement& xml, const juce::Identifier& type,
                                    const std::vector<ParameterSpec>& parameters)
{
    if (!xml.hasTagName(type.toString()) || xml.getStringAttribute("version") != "1")
        return {};
    juce::ValueTree result(type);
    result.setProperty("version", 1, nullptr);
    std::vector<bool> seen(parameters.size());
    std::vector<float> values;
    values.reserve(parameters.size());
    for (const auto& spec : parameters)
        values.push_back(spec.initial);
    for (auto* child : xml.getChildIterator()) {
        if (!child->hasTagName("PARAM") || child->getNumChildElements() != 0)
            return {};
        const auto id = child->getStringAttribute("id").toStdString();
        const auto it = std::ranges::find(parameters, id, &ParameterSpec::id);
        if (it == parameters.end())
            continue;
        const auto i = static_cast<std::size_t>(it - parameters.begin());
        if (seen[i])
            return {};
        seen[i] = true;
        const auto content = child->getStringAttribute("value").toStdString();
        const auto value = std::from_chars(content.data(), content.data() + content.size(), values[i]);
        if (value.ec != std::errc{} || value.ptr != content.data() + content.size() || !std::isfinite(values[i])
            || values[i] < it->minimum || values[i] > it->maximum
            || ((it->scale == Scale::toggle || it->scale == Scale::choice) && std::floor(values[i]) != values[i]))
            return {};
    }
    for (std::size_t i = 0; i < parameters.size(); ++i) {
        juce::ValueTree item("PARAM");
        item.setProperty("id", juce::String(parameters[i].id), nullptr);
        item.setProperty("value", values[i], nullptr);
        result.appendChild(item, nullptr);
    }
    return result;
}

} // namespace vstifx::presets
