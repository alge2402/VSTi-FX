#pragma once

#include "Parameters.h"
#include "utilities/SpscQueue.h"

#include <juce_audio_processors/juce_audio_processors.h>

namespace vstifx::eq {

struct TraceBlock {
    std::array<float, 256> before{}, after{};
};

class Processor final : public juce::AudioProcessor {
public:
    Processor();
    const juce::String getName() const override { return "VSTi-FX Equalizer"; }
    bool acceptsMidi() const override { return false; }
    bool producesMidi() const override { return false; }
    double getTailLengthSeconds() const override { return 0.0; }
    int getNumPrograms() override { return 1; }
    int getCurrentProgram() override { return 0; }
    void setCurrentProgram(int) override {}
    const juce::String getProgramName(int) override { return "Default"; }
    void changeProgramName(int, const juce::String&) override {}
    bool hasEditor() const override { return true; }
    juce::AudioProcessorEditor* createEditor() override;
    bool isBusesLayoutSupported(const BusesLayout&) const override;
    bool supportsDoublePrecisionProcessing() const override { return true; }
    juce::AudioProcessorParameter* getBypassParameter() const override;

    void prepareToPlay(double sampleRate, int) override;
    void releaseResources() override {}
    void reset() override;
    void processBlock(juce::AudioBuffer<float>&, juce::MidiBuffer&) override;
    void processBlock(juce::AudioBuffer<double>&, juce::MidiBuffer&) override;
    void processBlockBypassed(juce::AudioBuffer<float>&, juce::MidiBuffer&) override;
    void processBlockBypassed(juce::AudioBuffer<double>&, juce::MidiBuffer&) override;

    void getStateInformation(juce::MemoryBlock&) override;
    void setStateInformation(const void*, int) override;
    bool loadState(const void*, int);
    void applyFactory(int preset);
    [[nodiscard]] Settings readSettings() const noexcept;
    [[nodiscard]] double analysisRate() const noexcept { return rate.load(std::memory_order_relaxed); }
    [[nodiscard]] float takeOutputPeak() noexcept { return outputPeak.exchange(0, std::memory_order_relaxed); }

    juce::UndoManager undo;
    juce::AudioProcessorValueTreeState parameters;
    SpscQueue<TraceBlock, 96> trace;
    std::atomic<bool> showTrace{};

private:
    template <class T>
    void render(juce::AudioBuffer<T>&, bool hostBypass) noexcept;

    void setPhysical(std::size_t index, float value);

    std::array<std::atomic<float>*, parameterCount> raw{};
    Engine engine;
    TraceBlock packet;
    std::size_t traceOffset{};
    std::atomic<double> rate{48000};
    std::atomic<float> outputPeak{};
};

} // namespace vstifx::eq
