#pragma once

#include "PresetBar.h"
#include "parameters/EffectProcessor.h"

namespace vstifx::gui {

struct FactoryPreset {
    juce::String category, name;
    std::vector<std::pair<std::string_view, double>> values;
};

inline std::unique_ptr<PresetBar> effectPresets(EffectProcessor& owner, std::initializer_list<FactoryPreset> presets)
{
    std::vector<PresetBar::Factory> catalogue;
    catalogue.reserve(presets.size());
    for (const auto& preset : presets)
        catalogue.push_back({preset.category, preset.name, [&owner, values = preset.values] { owner.applyFactory(values); }});
    return std::make_unique<PresetBar>(owner, [&owner](const void* data, int bytes) { return owner.replaceState(data, bytes); },
                                      std::move(catalogue));
}

} // namespace vstifx::gui
