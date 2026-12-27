#pragma once

#include "JuceParameters.h"
#include "presets/PortableState.h"

namespace vstifx {

class EffectProcessor : public juce::AudioProcessor {
public:
    EffectProcessor(BusesProperties buses, juce::String product, juce::Identifier stateId,
                    const std::vector<ParameterSpec>& registry)
        : EffectProcessor(buses, std::move(product), stateId, registry, makeLayout(registry)) {}

    EffectProcessor(BusesProperties buses, juce::String product, juce::Identifier stateId,
                    const std::vector<ParameterSpec>& registry,
                    juce::AudioProcessorValueTreeState::ParameterLayout layout)
        : AudioProcessor(buses), state(*this, &undo, stateId, std::move(layout)),
          name(std::move(product)), stateType(stateId), specs(registry)
    {
        raw.reserve(specs.size());
        for (const auto& spec : specs)
            raw.push_back(state.getRawParameterValue(juce::String(spec.id)));
    }

    const juce::String getName() const override { return name; }
    bool acceptsMidi() const override { return false; }
    bool producesMidi() const override { return false; }
    double getTailLengthSeconds() const override { return 0; }
    int getNumPrograms() override { return 1; }
    int getCurrentProgram() override { return 0; }
    void setCurrentProgram(int) override {}
    const juce::String getProgramName(int) override { return "Default"; }
    void changeProgramName(int, const juce::String&) override {}
    bool hasEditor() const override { return true; }
    bool supportsDoublePrecisionProcessing() const override { return true; }
    juce::AudioProcessorParameter* getBypassParameter() const override { return state.getParameter("bypass"); }
    void releaseResources() override {}

    static bool monoOrStereo(const BusesLayout& layout)
    {
        const auto output = layout.getMainOutputChannelSet();
        return layout.getMainInputChannelSet() == output
            && (output == juce::AudioChannelSet::mono() || output == juce::AudioChannelSet::stereo());
    }

    bool isBusesLayoutSupported(const BusesLayout& layout) const override { return monoOrStereo(layout); }

    void getStateInformation(juce::MemoryBlock& destination) override
    {
        auto snapshot = state.copyState();
        snapshot.setProperty("version", 1, nullptr);
        if (const auto xml = snapshot.createXml())
            copyXmlToBinary(*xml, destination);
    }

    void setStateInformation(const void* data, int bytes) override { static_cast<void>(replaceState(data, bytes)); }

    bool replaceState(const void* data, int bytes)
    {
        if (data == nullptr || bytes <= 0 || bytes > 64 * 1024)
            return false;
        const auto xml = getXmlFromBinary(data, bytes);
        if (xml == nullptr)
            return false;
        const auto decoded = presets::checkedState(*xml, stateType, specs);
        if (!decoded.isValid())
            return false;
        state.replaceState(decoded);
        return true;
    }

    void applyFactory(const std::vector<std::pair<std::string_view, double>>& overrides)
    {
        undo.beginNewTransaction("Factory preset");
        for (const auto& spec : specs) {
            if (spec.id == "bypass" || spec.id == "reset")
                continue;
            const auto found = std::ranges::find(overrides, std::string_view(spec.id),
                                                  &std::pair<std::string_view, double>::first);
            const auto physical = found == overrides.end() ? spec.initial : static_cast<float>(found->second);
            auto& parameter = *state.getParameter(juce::String(spec.id));
            const auto normal = parameter.convertTo0to1(physical);
            if (parameter.getValue() != normal) {
                parameter.beginChangeGesture();
                parameter.setValueNotifyingHost(normal);
                parameter.endChangeGesture();
            }
        }
    }

    juce::UndoManager undo;
    juce::AudioProcessorValueTreeState state;

protected:
    [[nodiscard]] double value(std::size_t index) const noexcept { return raw[index]->load(std::memory_order_relaxed); }
    [[nodiscard]] bool on(std::size_t index) const noexcept { return value(index) >= 0.5; }

private:
    juce::String name;
    juce::Identifier stateType;
    const std::vector<ParameterSpec>& specs;
    std::vector<std::atomic<float>*> raw;
};

} // namespace vstifx
