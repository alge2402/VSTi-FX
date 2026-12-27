#pragma once

#include "Parameters.h"

#include <juce_audio_processors/juce_audio_processors.h>
#include <cmath>

namespace vstifx {

inline juce::NormalisableRange<float> makeRange(const ParameterSpec& spec)
{
    if (spec.scale == Scale::logarithmic)
        return {spec.minimum, spec.maximum,
                [](float low, float high, float p) { return low * std::pow(high / low, p); },
                [](float low, float high, float value) { return std::log(value / low) / std::log(high / low); }};
    return {spec.minimum, spec.maximum};
}

inline juce::AudioProcessorValueTreeState::ParameterLayout makeLayout(
    const std::vector<ParameterSpec>& specs,
    juce::NormalisableRange<float> (*rangeFor)(const ParameterSpec&) = makeRange)
{
    juce::AudioProcessorValueTreeState::ParameterLayout layout;
    for (const auto& spec : specs) {
        const juce::ParameterID id{juce::String(spec.id), 1};
        const juce::String name(spec.name), unit(spec.unit);
        if (spec.scale == Scale::toggle) {
            layout.add(std::make_unique<juce::AudioParameterBool>(id, name, spec.initial != 0,
                juce::AudioParameterBoolAttributes().withAutomatable(spec.automatable)));
        } else if (spec.scale == Scale::choice) {
            juce::StringArray choices;
            for (const auto& text : spec.choices)
                choices.add(juce::String(text));
            layout.add(std::make_unique<juce::AudioParameterChoice>(id, name, choices, static_cast<int>(spec.initial),
                juce::AudioParameterChoiceAttributes().withLabel(unit).withAutomatable(spec.automatable)));
        } else {
            const auto digits = spec.unit == "Hz" ? 1 : 2;
            layout.add(std::make_unique<juce::AudioParameterFloat>(id, name, rangeFor(spec), spec.initial,
                juce::AudioParameterFloatAttributes().withLabel(unit).withAutomatable(spec.automatable)
                    .withStringFromValueFunction([digits](float value, int length) {
                        auto formatted = juce::String(value, digits);
                        return length > 0 ? formatted.substring(0, length) : formatted;
                    })));
        }
    }
    return layout;
}

} // namespace vstifx
