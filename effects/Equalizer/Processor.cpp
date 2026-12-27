#include "Processor.h"
#include "parameters/JuceParameters.h"
#include "presets/PortableState.h"

namespace vstifx::eq {
namespace {

const juce::Identifier stateType{"VSTiFXEqualizer"};

template <typename T>
T toSample(double value) noexcept
{
    constexpr auto limit = static_cast<double>(std::numeric_limits<T>::max());
    return static_cast<T>(std::clamp(dsp::finiteSample(value), -limit, limit));
}

} // namespace

Processor::Processor()
    : AudioProcessor(BusesProperties().withInput("Input", juce::AudioChannelSet::stereo(), true)
                                     .withOutput("Output", juce::AudioChannelSet::stereo(), true)),
      parameters(*this, &undo, stateType, makeLayout(parameterSpecs()))
{
    const auto& specs = parameterSpecs();
    for (std::size_t i = 0; i < raw.size(); ++i)
        raw[i] = parameters.getRawParameterValue(juce::String(specs[i].id));
}

bool Processor::isBusesLayoutSupported(const BusesLayout& layout) const
{
    const auto& main = layout.getMainOutputChannelSet();
    return layout.getMainInputChannelSet() == main
        && (main == juce::AudioChannelSet::mono() || main == juce::AudioChannelSet::stereo());
}

juce::AudioProcessorParameter* Processor::getBypassParameter() const
{
    return parameters.getParameter("bypass");
}

void Processor::prepareToPlay(double sampleRate, int)
{
    rate.store(sampleRate, std::memory_order_relaxed);
    reset();
}

void Processor::reset()
{
    engine.prepare(analysisRate(), readSettings());
    traceOffset = 0;
    outputPeak.store(0, std::memory_order_relaxed);
}

Settings Processor::readSettings() const noexcept
{
    const auto load = [&](std::size_t i) { return raw[i]->load(std::memory_order_relaxed); };
    Settings result;
    result.outputDb = load(outputDb);
    result.autoGain = load(autoGain) >= 0.5f;
    result.bypass = load(bypass) >= 0.5f;
    for (std::size_t i = 0; i < bandCount; ++i) {
        const auto idx = bandIndex(i, enabled);
        result.strips[i] = {load(idx + enabled) >= 0.5f, static_cast<FilterType>(static_cast<int>(load(idx + type))),
            static_cast<Route>(static_cast<int>(load(idx + route))), load(idx + frequency), load(idx + gain), load(idx + q), 1};
    }
    result.strips[bandCount] = {load(lowOn) >= 0.5f, FilterType::highPass, Route::stereo,
                              load(lowHz), 0.0, defaultQ, 1 + static_cast<std::size_t>(load(lowSlope))};
    result.strips[bandCount + 1] = {load(highOn) >= 0.5f, FilterType::lowPass, Route::stereo,
                                  load(highHz), 0.0, defaultQ, 1 + static_cast<std::size_t>(load(highSlope))};
    return result;
}

template <class T>
void Processor::render(juce::AudioBuffer<T>& audio, bool hostBypass) noexcept
{
    juce::ScopedNoDenormals noDenormals;
    if (audio.getNumChannels() == 0)
        return;
    const auto channels = getMainBusNumOutputChannels();
    const auto mono = channels == 1 || audio.getNumChannels() == 1;
    auto* l = audio.getWritePointer(0);
    auto* r = mono ? nullptr : audio.getWritePointer(1);
    auto settings = readSettings();
    settings.bypass |= hostBypass;
    engine.update(settings);
    const auto capture = showTrace.load(std::memory_order_relaxed);
    float peak{};
    if (!capture)
        traceOffset = 0;
    for (int i = 0; i < audio.getNumSamples(); ++i) {
        const auto left = dsp::finiteSample(static_cast<double>(l[i]));
        const auto right = r ? dsp::finiteSample(static_cast<double>(r[i])) : left;
        const auto output = engine.process({left, right}, mono);
        l[i] = toSample<T>(output.first);
        if (r)
            r[i] = toSample<T>(output.second);
        if (capture) {
            packet.before[traceOffset] = toSample<float>(left * 0.5 + right * 0.5);
            packet.after[traceOffset] = toSample<float>(output.first * 0.5 + output.second * 0.5);
            if (++traceOffset == packet.before.size()) {
                static_cast<void>(trace.push(packet));
                traceOffset = 0;
            }
            peak = std::max(peak, toSample<float>(std::max(std::abs(output.first), std::abs(output.second))));
        }
    }
    for (int channel = channels; channel < audio.getNumChannels(); ++channel)
        audio.clear(channel, 0, audio.getNumSamples());
    if (capture) {
        auto previous = outputPeak.load(std::memory_order_relaxed);
        if (peak > previous)
            outputPeak.compare_exchange_strong(previous, peak, std::memory_order_relaxed);
    }
}

void Processor::processBlock(juce::AudioBuffer<float>& audio, juce::MidiBuffer&) { render(audio, false); }
void Processor::processBlock(juce::AudioBuffer<double>& audio, juce::MidiBuffer&) { render(audio, false); }
void Processor::processBlockBypassed(juce::AudioBuffer<float>& audio, juce::MidiBuffer&) { render(audio, true); }
void Processor::processBlockBypassed(juce::AudioBuffer<double>& audio, juce::MidiBuffer&) { render(audio, true); }

void Processor::getStateInformation(juce::MemoryBlock& destination)
{
    auto state = parameters.copyState();
    state.setProperty("version", 1, nullptr);
    if (const auto xml = state.createXml())
        copyXmlToBinary(*xml, destination);
}

bool Processor::loadState(const void* data, int bytes)
{
    if (data == nullptr || bytes <= 0 || bytes > 64 * 1024)
        return false;
    const auto xml = getXmlFromBinary(data, bytes);
    if (xml == nullptr)
        return false;
    const auto decoded = presets::checkedState(*xml, stateType, parameterSpecs());
    if (!decoded.isValid())
        return false;
    parameters.replaceState(decoded);
    return true;
}

void Processor::setStateInformation(const void* data, int bytes) { static_cast<void>(loadState(data, bytes)); }

void Processor::setPhysical(std::size_t index, float value)
{
    auto& parameter = *parameters.getParameter(juce::String(parameterSpecs()[index].id));
    parameter.beginChangeGesture();
    parameter.setValueNotifyingHost(parameter.convertTo0to1(value));
    parameter.endChangeGesture();
}

void Processor::applyFactory(int preset)
{
    undo.beginNewTransaction("Factory preset");
    const auto& specs = parameterSpecs();
    for (std::size_t i = 0; i < specs.size(); ++i)
        if (i != bypass)
            setPhysical(i, specs[i].initial);
    if (preset == 1) {
        setPhysical(lowOn, 1);
        setPhysical(lowHz, 78);
        setPhysical(bandIndex(2, gain), -3);
        setPhysical(bandIndex(3, q), 1.25f);
        setPhysical(bandIndex(3, gain), -2.0f);
    } else if (preset == 2) {
        setPhysical(bandIndex(6, enabled), 1);
        setPhysical(bandIndex(6, type), 2);
        setPhysical(bandIndex(6, gain), 3);
        setPhysical(bandIndex(6, route), 4);
        setPhysical(outputDb, -0.5f);
    }
}

} // namespace vstifx::eq

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter() { return new vstifx::eq::Processor(); }
