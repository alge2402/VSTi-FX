#include "Parameters.h"
#include "../effects/Compressor/Parameters.h"
#include "../effects/Limiter/Parameters.h"
#include "../effects/Ducking/Parameters.h"
#include "../effects/Reverb/Parameters.h"
#include "../effects/Delay/Parameters.h"
#include "../analysis/Meter/Parameters.h"
#include "../effects/Multiband/Parameters.h"
#include "../effects/Saturation/Parameters.h"
#include "../effects/Gate/Parameters.h"
#include "../effects/Stereo/Parameters.h"
#include "../effects/Chorus/Parameters.h"
#include "../effects/Transient/Parameters.h"
#include "../effects/Filter/Parameters.h"
#include "../effects/DeEsser/Parameters.h"
#include "../analysis/Spectrum/Parameters.h"
#include "../analysis/Oscilloscope/Parameters.h"
#include "../effects/Pitch/Parameters.h"

#include <juce_audio_processors/juce_audio_processors.h>
#include <chrono>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <map>
#include <sstream>
#include <stdexcept>
#if defined(_WIN32)
#define NOMINMAX
#include <windows.h>
#include <psapi.h>
#else
#include <sys/resource.h>
#endif

using namespace vstifx::eq;

namespace {

void check(bool value, const char* message)
{
    if (!value)
        throw std::runtime_error(message);
}

using ParameterMap = std::map<std::uint32_t, juce::AudioProcessorParameter*>;

ParameterMap checkParameters(juce::AudioPluginInstance& instance, const std::vector<vstifx::ParameterSpec>& specs)
{
    ParameterMap actual;
    for (auto* p : instance.getParameters()) {
        const auto* hosted = dynamic_cast<const juce::HostedAudioProcessorParameter*>(p);
        check(hosted != nullptr, "Parameter lacks a native ID");
        const auto id = std::stoul(hosted->getParameterID().toStdString());
        check(actual.emplace(static_cast<std::uint32_t>(id), p).second, "Duplicate native parameter ID");
    }
    for (const auto& spec : specs) {
        const auto it = actual.find(vstifx::vst3ParameterId(spec.id));
        check(it != actual.end(), "Parameter ID absent from built VST3");
        check(it->second->isAutomatable() == spec.automatable, "VST3 automation flag mismatch");
        check(it->second->getName(80) == juce::String(spec.name), "VST3 name mismatch");
        const auto expected = spec.scale == vstifx::Scale::logarithmic
            ? std::log(spec.initial / spec.minimum) / std::log(spec.maximum / spec.minimum)
            : (spec.initial - spec.minimum) / (spec.maximum - spec.minimum);
        check(std::abs(it->second->getDefaultValue() - expected) < 1e-5, "VST3 normalized default mismatch");
    }
    return actual;
}

constexpr std::string_view componentId = "ABCDEF019182FAEB5666785356666571";
constexpr std::string_view controllerId = "ABCDEF011234ABCD5666785356666571";

void writeMetadata(const char* file, const std::string& name, const std::vector<vstifx::ParameterSpec>& specs,
                   std::string_view component, std::string_view controller, bool verify)
{
    std::ostringstream out;
    out << std::setprecision(7);
    out << "{\n  \"name\": " << std::quoted(name) << ",\n  \"stateVersion\": 1,\n  \"componentClassId\": "
        << std::quoted(std::string(component)) << ",\n  \"controllerClassId\": "
        << std::quoted(std::string(controller)) << ",\n  \"parameters\": [\n";
    const std::array scales{"linear", "logarithmic", "enumeration", "toggle"};
    for (std::size_t i = 0; i < specs.size(); ++i) {
        const auto& spec = specs[i];
        out << "    {\"id\": " << std::quoted(spec.id) << ", \"vst3ParamId\": " << vstifx::vst3ParameterId(spec.id)
            << ", \"name\": " << std::quoted(spec.name) << ", \"description\": " << std::quoted(spec.description)
            << ", \"unit\": " << std::quoted(spec.unit) << ", \"normalizedRange\": [0, 1], \"physicalRange\": ["
            << spec.minimum << ", " << spec.maximum << "], \"default\": " << spec.initial
            << ", \"automation\": " << std::boolalpha << spec.automatable << ", \"scale\": "
            << std::quoted(scales[static_cast<std::size_t>(spec.scale)]) << ", \"choices\": [";
        for (std::size_t item = 0; item < spec.choices.size(); ++item) {
            if (item > 0)
                out << ", ";
            out << std::quoted(spec.choices[item]);
        }
        out << "]}" << (i + 1 == specs.size() ? "\n" : ",\n");
    }
    out << "  ]\n}\n";
    if (verify) {
        std::ifstream input(file);
        check(input.is_open(), "Could not read checked-in parameter schema");
        const std::string content{std::istreambuf_iterator<char>(input), std::istreambuf_iterator<char>()};
        check(out.str() == content, "Parameter schema differs from compiled registry");
    } else {
        std::ofstream output(file, std::ios::binary);
        check(static_cast<bool>(output << out.str()), "Could not write metadata");
    }
}

template <typename T>
double renderTone(juce::AudioPluginInstance& plugin, int channels, int blockSize, double rate, bool bypassed = false)
{
    juce::AudioBuffer<T> buffer(channels, blockSize);
    juce::MidiBuffer midi;
    double inputPower{}, outputPower{};
    const int count = static_cast<int>(rate * 0.12);
    int start = 0;
    while (start < count) {
        const auto n = std::min(count - start, blockSize);
        buffer.setSize(channels, n, false, false, true);
        for (int i = 0; i < n; ++i) {
            const auto v = static_cast<T>(0.12 * std::sin(2 * std::numbers::pi * 1000 * (start + i) / rate));
            for (int c = 0; c < channels; ++c)
                buffer.setSample(c, i, v);
            if (start + i >= count / 2)
                inputPower += v * v;
        }
        if (bypassed)
            plugin.processBlockBypassed(buffer, midi);
        else
            plugin.processBlock(buffer, midi);
        for (int i = std::max(0, count / 2 - start); i < n; ++i) {
            const auto sample = buffer.getSample(0, i);
            check(std::isfinite(sample), "Host received a non-finite value");
            outputPower += sample * sample;
        }
        start += n;
    }
    return 10 * std::log10(std::max(1e-30, outputPower) / inputPower);
}

void prepare(juce::AudioPluginInstance& plugin, double rate, bool mono, bool doublePrecision, int expectedLatency = 0)
{
    auto layout = plugin.getBusesLayout();
    const auto channels = mono ? juce::AudioChannelSet::mono() : juce::AudioChannelSet::stereo();
    layout.inputBuses.getReference(0) = channels;
    layout.outputBuses.getReference(0) = channels;
    check(plugin.setBusesLayout(layout), "Could not negotiate main bus layout");
    plugin.setNonRealtime(true);
    plugin.setProcessingPrecision(doublePrecision ? juce::AudioProcessor::doublePrecision : juce::AudioProcessor::singlePrecision);
    plugin.prepareToPlay(rate, 512);
    check(expectedLatency < 0 ? plugin.getLatencySamples() > 0 : plugin.getLatencySamples() == expectedLatency,
          "Unexpected latency");
}

void checkClassIds(juce::AudioPluginInstance& plugin, const juce::File& bundle,
                   std::string_view component, std::string_view controller)
{
    auto* client = plugin.getVST3Client();
    check(client != nullptr, "Host cannot access native presets");
    const auto preset = client->getPreset();
    check(preset.getSize() >= 48, "Invalid native preset");
    const auto* bytes = static_cast<const char*>(preset.getData());
    check(std::string_view(bytes, 4) == "VST3" && std::string_view(bytes + 8, 32) == component,
          "Component Class ID changed");
    check(bundle.getChildFile("Contents/Resources/moduleinfo.json").loadFileAsString().contains(juce::String(controller.data())),
          "Controller Class ID missing from bundle manifest");
}

void checkEditor(juce::AudioPluginInstance& plugin)
{
    for (int i = 0; i < 2; ++i) {
        std::unique_ptr<juce::AudioProcessorEditor> editor(plugin.createEditorAndMakeActive());
        check(editor != nullptr && editor->getWidth() > 0, "Native editor did not open");
    }
}

void testCompressor(juce::AudioPluginInstance& plugin, const juce::File& bundle, const char* metadata, bool verify)
{
    namespace c = vstifx::compressor;
    const auto& specs = c::parameterSpecs();
    const auto parameters = checkParameters(plugin, specs);
    const auto set = [&](std::size_t i, float value) {
        parameters.at(vstifx::vst3ParameterId(specs[i].id))->setValueNotifyingHost(value);
    };
    check(plugin.getBusCount(true) == 2 && plugin.getBusCount(false) == 1, "Expected one VST3 auxiliary input bus");
    auto layout = plugin.getBusesLayout();
    layout.inputBuses.getReference(0) = juce::AudioChannelSet::stereo();
    layout.inputBuses.getReference(1) = juce::AudioChannelSet::mono();
    layout.outputBuses.getReference(0) = juce::AudioChannelSet::stereo();
    check(plugin.setBusesLayout(layout), "VST3 did not negotiate a mono auxiliary input");
    plugin.setNonRealtime(true);
    plugin.prepareToPlay(48000, 256);
    check(plugin.getLatencySamples() == 960, "Compressor did not report its fixed 20 ms delay");
    set(c::threshold, 0.6f); // -24 dB
    set(c::attack, 0.0f);
    set(c::source, 1.0f);
    set(c::knee, 0.0f);
    juce::AudioBuffer<float> buffer(3, 64);
    juce::MidiBuffer midi;
    const auto fill = [&](float side) {
        for (int i = 0; i < buffer.getNumSamples(); ++i) {
            buffer.setSample(0, i, 0.08f);
            buffer.setSample(1, i, 0.08f);
            buffer.setSample(2, i, side);
        }
    };
    const auto render = [&](float side, bool bypass = false) {
        for (int block = 0; block < 128; ++block) {
            fill(side);
            if (bypass)
                plugin.processBlockBypassed(buffer, midi);
            else
                plugin.processBlock(buffer, midi);
        }
        return buffer.getSample(0, buffer.getNumSamples() - 1);
    };
    fill(0);
    plugin.processBlock(buffer, midi);
    check(buffer.getMagnitude(0, buffer.getNumSamples()) == 0, "Compressor returned signal before latency");
    check(std::abs(render(0) - 0.08f) < 1e-5f, "Silent external aux must leave main dry");
    check(render(0.65f) < 0.021f, "Independent VST3 aux audio did not compress main input");
    set(c::listen, 1.0f);
    check(std::abs(render(0.31f) - 0.31f) < 1e-5f, "Listen did not return real VST3 aux input");
    check(std::abs(render(0.31f, true) - 0.08f) < 1e-5f, "Host bypass lost the dry output");
    constexpr std::string_view component = "ABCDEF019182FAEB5666785356666370";
    constexpr std::string_view controller = "ABCDEF011234ABCD5666785356666370";
    checkClassIds(plugin, bundle, component, controller);
    checkEditor(plugin);
    plugin.releaseResources();
    if (metadata != nullptr)
        writeMetadata(metadata, "VSTi-FX Compressor", specs, component, controller, verify);
}

struct Product {
    std::string_view suffix, code;
    const std::vector<vstifx::ParameterSpec>& (*registry)();
};

struct PlayHead : juce::AudioPlayHead {
    double ppq{};
    juce::Optional<PositionInfo> getPosition() const override
    {
        PositionInfo result;
        result.setBpm(120);
        result.setPpqPosition(ppq);
        result.setTimeInSamples(static_cast<juce::int64>(ppq * 24000));
        result.setTimeInSeconds(ppq * 0.5);
        result.setTimeSignature(TimeSignature{4, 4});
        result.setIsPlaying(true);
        return result;
    }
};

void referenceMetrics(juce::AudioPluginInstance& plugin)
{
    constexpr int rate = 48000, frames = 127, blocks = 480;
    constexpr std::array bands{63.0, 187.0, 613.0, 1867.0, 5323.0, 9661.0, 16001.0};
    using Probes = std::array<std::complex<double>, bands.size()>;
    std::array<Probes, 2> projection{};
    std::array<double, 2> peak{}, power{};
    PlayHead transport;
    plugin.setPlayHead(&transport);
    auto layout = plugin.getBusesLayout();
    layout.inputBuses.getReference(0) = juce::AudioChannelSet::stereo();
    layout.outputBuses.getReference(0) = juce::AudioChannelSet::stereo();
    check(plugin.setBusesLayout(layout), "Reference requires stereo audio");
    plugin.setNonRealtime(true);
    plugin.prepareToPlay(rate, frames);
    juce::MidiBuffer midi;
    juce::AudioBuffer<float> buffer(2, frames);
    for (int block = 0; block < blocks; ++block) {
        transport.ppq = static_cast<double>(block * frames) / 24000;
        buffer.clear();
        if (block < 320) {
            for (int current = 0; current < frames; ++current) {
                const auto n = block * frames + current;
                const auto t = static_cast<double>(n) / rate;
                const auto envelope = n % 5800 < 1520 ? 1.0 : 0.17;
                const auto tone = [&](double hz, double phase) { return std::sin(2 * std::numbers::pi * hz * t + phase); };
                const auto left = envelope * (0.25 * tone(63, 0) + 0.13 * tone(613, 0) + 0.07 * tone(5323, 0));
                const auto right = envelope * (0.22 * tone(187, 0.4) + 0.15 * tone(1867, 0.4) + 0.06 * tone(9661, 0));
                buffer.setSample(0, current, static_cast<float>(left + (n % 5800 == 0 ? 0.5 : 0)));
                buffer.setSample(1, current, static_cast<float>(right));
            }
        }
        plugin.processBlock(buffer, midi);
        for (int current = 0; current < frames; ++current) {
            const auto time = static_cast<double>(block * frames + current) / rate;
            for (std::size_t channel = 0; channel < projection.size(); ++channel) {
                const auto sample = static_cast<double>(buffer.getSample(static_cast<int>(channel), current));
                check(std::isfinite(sample), "Reference render produced a non-finite value");
                peak[channel] = std::max(peak[channel], std::abs(sample));
                power[channel] += sample * sample;
                for (std::size_t b = 0; b < bands.size(); ++b)
                    projection[channel][b] += sample * std::polar(1.0, -2 * std::numbers::pi * time * bands[b]);
            }
        }
    }
    constexpr double sampleCount = frames * blocks;
    std::cout << plugin.getName() << '\t' << plugin.getLatencySamples() << std::setprecision(10);
    for (std::size_t channel = 0; channel < projection.size(); ++channel) {
        std::cout << '\t' << peak[channel] << '\t' << std::sqrt(power[channel] / sampleCount);
        for (const auto& bin : projection[channel])
            std::cout << '\t' << bin.real() / sampleCount << '\t' << bin.imag() / sampleCount;
    }
    std::cout << '\n';
    plugin.releaseResources();
    plugin.setPlayHead(nullptr);
}

void checkDelayState(juce::AudioPluginInstance& direct, juce::AudioPluginInstance& restored)
{
    namespace delay = vstifx::delay;
    const auto& specs = delay::parameterSpecs();
    const auto controls = checkParameters(direct, specs);
    constexpr int blockSize = 127;
    constexpr int warmup = 64;

    for (auto* plugin : {&direct, &restored})
        prepare(*plugin, 48000, false, false, 0);

    const std::pair<delay::Index, float> values[]{
        {delay::time, 0.664599777329f}, {delay::spread, 0.55f}, {delay::feedback, 0.425f},
        {delay::cross, 0.05f}, {delay::lowCut, 0.05f}, {delay::highCut, 0.95f},
        {delay::modulation, 0.05f}, {delay::rate, 0.501544993496f}, {delay::ducking, 0.05f},
        {delay::mix, 0.27f}
    };
    for (const auto& [index, value] : values)
        controls.at(vstifx::vst3ParameterId(specs[index].id))->setValueNotifyingHost(value);

    juce::MidiBuffer midi;
    juce::AudioBuffer<float> silence(2, warmup);
    const auto flush = [&](juce::AudioPluginInstance& plugin) {
        silence.clear();
        plugin.processBlock(silence, midi);
    };
    flush(direct);
    juce::MemoryBlock state;
    direct.getStateInformation(state);
    restored.setStateInformation(state.getData(), static_cast<int>(state.getSize()));
    flush(restored);

    juce::AudioBuffer<float> reference(2, blockSize), actual(2, blockSize);
    float maxDelta = 0;
    for (int block = 0; block < 480; ++block) {
        for (int channel = 0; channel < reference.getNumChannels(); ++channel) {
            for (int sample = 0; sample < blockSize; ++sample) {
                const auto n = block * blockSize + sample;
                const auto input = (n % 5100 == 128 ? 0.35f : 0.0f)
                    + 0.21f * std::sin((channel == 0 ? 0.31f : 0.53f) * n);
                reference.setSample(channel, sample, input);
                actual.setSample(channel, sample, input);
            }
        }
        direct.processBlock(reference, midi);
        restored.processBlock(actual, midi);
        for (int channel = 0; channel < reference.getNumChannels(); ++channel)
            for (int sample = 0; sample < blockSize; ++sample) {
                const auto a = reference.getSample(channel, sample);
                const auto b = actual.getSample(channel, sample);
                check(std::isfinite(a) && std::isfinite(b), "Delay roundtrip produced invalid audio");
                maxDelta = std::max(maxDelta, std::abs(a - b));
            }
    }
    check(maxDelta <= 1e-7f, "Delay state changed the fractional delay on restart");
    direct.releaseResources();
    restored.releaseResources();
}

void testAdditional(const Product& product, juce::AudioPluginInstance& plugin, juce::AudioPluginInstance& restored,
                    const juce::File& path, const char* metadata, bool verify)
{
    const auto& specs = product.registry();
    const auto parameters = checkParameters(plugin, specs);
    check(plugin.supportsDoublePrecisionProcessing(), "Missing Float64 support");
    const auto usesAux = product.suffix == "Ducking" || product.suffix == "Multiband" || product.suffix == "Gate";
    check(plugin.getBusCount(true) == (usesAux ? 2 : 1), "Unexpected input bus count");
    const auto limiter = product.suffix == "Limiter";
    const auto saturation = product.suffix == "Saturation";
    const auto pitch = product.suffix == "Pitch";
    prepare(plugin, 48000, false, false, limiter ? 976 : saturation ? -1 : pitch ? 4096 : 0);
    prepare(restored, 44100, true, false, limiter ? 898 : saturation ? -1 : pitch ? 4096 : 0);
    const auto set = [&](std::string_view id, float normalized) {
        parameters.at(vstifx::vst3ParameterId(id))->setValueNotifyingHost(normalized);
    };
    juce::MidiBuffer midi;
    juce::AudioBuffer<float> buffer(2, 256);
    float peak{};
    const auto render = [&](bool impulse, int count) {
        peak = 0;
        for (int block = 0; block < count; ++block) {
            buffer.clear();
            for (int channel = 0; channel < 2; ++channel) {
                if (impulse) {
                    if (block == 0)
                        buffer.setSample(channel, 0, 0.6f);
                } else {
                    for (int i = 0; i < buffer.getNumSamples(); ++i)
                        buffer.setSample(channel, i, 0.25f);
                }
            }
            plugin.processBlock(buffer, midi);
            for (int channel = 0; channel < 2; ++channel)
                for (int i = 0; i < buffer.getNumSamples(); ++i)
                    check(std::isfinite(buffer.getSample(channel, i)), "Plugin produced invalid signal");
            peak = std::max(peak, buffer.getMagnitude(0, buffer.getNumSamples()));
        }
        return buffer.getSample(0, buffer.getNumSamples() - 1);
    };
    if (product.suffix == "Limiter") {
        check(plugin.getLatencySamples() == 976, "Limiter VST3 latency mismatch");
        set("input_db", 0.95f);
        static_cast<void>(render(false, 40));
        check(peak > 0.65f && peak <= std::pow(10.0, -1.0 / 20) + 1e-5, "Limiter VST3 ceiling failed");
    } else if (saturation) {
        const auto initialLatency = plugin.getLatencySamples();
        check(renderTone<float>(plugin, 2, 257, 48000) > 3.0, "Default saturation did not affect the signal");
        set("mix_pct", 0.0f);
        for (const auto factor : {0.0f, 1.0f / 3.0f, 2.0f / 3.0f, 1.0f}) {
            set("oversampling", factor);
            check(std::abs(renderTone<float>(plugin, 2, 127, 48000)) < 0.03, "Dry mix must keep unity gain across factors");
            check(plugin.getLatencySamples() == initialLatency, "Changing oversampling altered reported latency");
        }
    } else if (product.suffix == "Ducking") {
        PlayHead host;
        plugin.setPlayHead(&host);
        const auto start = render(false, 20);
        host.ppq = 0.85;
        const auto end = render(false, 20);
        check(start < 0.035f && end > 0.23f, "Host PPQ did not control Ducking without aux input");
        plugin.setPlayHead(nullptr);
    } else if (product.suffix == "Delay" || product.suffix == "Reverb") {
        set("mix_pct", 1.0f);
        static_cast<void>(render(false, 6));
        buffer.clear();
        for (int i = 0; i < 180; ++i) {
            plugin.processBlock(buffer, midi);
            buffer.clear();
        }
        static_cast<void>(render(true, 180));
        check(peak > 0.008f && peak < 0.8f, "Missing or invalid VST3 impulse response");
        check(plugin.getTailLengthSeconds() > 0.0, "Host did not receive an effect tail");
    } else {
        check(std::abs(render(false, 100) - 0.25) < 1e-5, "Default settings must preserve DC gain");
    }
    juce::MemoryBlock state;
    plugin.getStateInformation(state);
    check(state.getSize() > 0 && state.getSize() < 64 * 1024, "Missing portable plugin state");
    restored.setStateInformation(state.getData(), static_cast<int>(state.getSize()));
    check(std::isfinite(renderTone<float>(restored, 1, 257, 44100)), "Restored plugin could not render mono");
    const auto component = "ABCDEF019182FAEB56667853" + std::string(product.code);
    const auto controller = "ABCDEF011234ABCD56667853" + std::string(product.code);
    checkClassIds(plugin, path, component, controller);
    checkEditor(plugin);
    plugin.releaseResources();
    restored.releaseResources();
    if (product.suffix == "Delay")
        checkDelayState(plugin, restored);
    if (metadata != nullptr)
        writeMetadata(metadata, "VSTi-FX " + std::string(product.suffix), specs, component, controller, verify);
}

double cpuSeconds()
{
#if defined(_WIN32)
    FILETIME creation{}, end{}, kernel{}, user{};
    check(GetProcessTimes(GetCurrentProcess(), &creation, &end, &kernel, &user) != 0, "Could not read CPU time");
    const auto ticks = [](FILETIME t) { return (static_cast<std::uint64_t>(t.dwHighDateTime) << 32) + t.dwLowDateTime; };
    return static_cast<double>(ticks(kernel) + ticks(user)) * 1e-7;
#else
    rusage data{};
    check(getrusage(RUSAGE_SELF, &data) == 0, "Could not read CPU time");
    const auto seconds = [](timeval t) { return t.tv_sec + t.tv_usec * 1e-6; };
    return seconds(data.ru_utime) + seconds(data.ru_stime);
#endif
}

double peakMegabytes()
{
#if defined(_WIN32)
    PROCESS_MEMORY_COUNTERS data{};
    data.cb = sizeof(data);
    check(GetProcessMemoryInfo(GetCurrentProcess(), &data, sizeof(data)) != 0, "Could not measure peak working set");
    return data.PeakWorkingSetSize / (1024.0 * 1024.0);
#else
    rusage data{};
    check(getrusage(RUSAGE_SELF, &data) == 0, "Could not measure peak RSS");
    #if defined(__APPLE__)
    return data.ru_maxrss / (1024.0 * 1024.0);
    #else
    return data.ru_maxrss / 1024.0;
    #endif
#endif
}

void benchmark(juce::AudioPluginInstance& plugin)
{
    constexpr int frames = 256, blocks = 8192, rate = 48000;
    plugin.setNonRealtime(true);
    plugin.prepareToPlay(rate, frames);
    juce::AudioBuffer<float> buffer(2, frames);
    juce::MidiBuffer midi;
    std::array<float, frames> input{};
    std::uint32_t random = 0x79ae10cu;
    for (auto& sample : input) {
        random = random * 1664525u + 1013904223u;
        sample = static_cast<float>((random >> 8) * (1.0 / 16777216.0) - 0.5) * 0.48f;
    }
    const auto cpu = cpuSeconds();
    const auto wall = std::chrono::steady_clock::now();
    for (int i = 0; i < blocks; ++i) {
        buffer.copyFrom(0, 0, input.data(), frames);
        buffer.copyFrom(1, 0, input.data(), frames);
        plugin.processBlock(buffer, midi);
    }
    const auto duration = std::chrono::duration<double>(std::chrono::steady_clock::now() - wall).count();
    const auto usage = cpuSeconds() - cpu;
    constexpr double audioDuration = static_cast<double>(frames) * blocks / rate;
    std::cout << plugin.getName() << '\t' << audioDuration << '\t' << usage << '\t' << duration << '\t'
              << usage / audioDuration * 100 << '\t' << peakMegabytes() << '\n';
    plugin.releaseResources();
}

void inspectPortableState(juce::AudioPluginInstance& plugin, juce::AudioPluginInstance& restored,
                          const std::vector<vstifx::ParameterSpec>& specs, const char* output)
{
    plugin.setNonRealtime(true);
    restored.setNonRealtime(true);
    plugin.prepareToPlay(48000, 256);
    restored.prepareToPlay(44100, 256);
    const auto controls = checkParameters(plugin, specs);
    const auto receiver = checkParameters(restored, specs);
    for (const auto& spec : specs) {
        if (spec.automatable && spec.id != "bypass" && spec.id != "reset") {
            auto* control = controls.at(vstifx::vst3ParameterId(spec.id));
            const auto intervals = static_cast<float>(std::max(1, control->getNumSteps() - 1));
            const auto normalized = control->isDiscrete() ? std::round(0.66f * intervals) / intervals : 0.625f;
            control->setValueNotifyingHost(normalized);
        }
    }
    juce::AudioBuffer<float> signal(2, 256);
    juce::MidiBuffer midi;
    signal.clear();
    plugin.processBlock(signal, midi);
    const auto* client = plugin.getVST3Client();
    auto* target = restored.getVST3Client();
    check(client != nullptr && target != nullptr, "Missing native VST3 preset support");
    const auto preset = client->getPreset();
    check(preset.getSize() >= 48, "Empty native preset");
    check(target->setPreset(preset), "Native preset rejected");
    signal.clear();
    restored.processBlock(signal, midi);
    for (const auto& spec : specs) {
        const auto id = vstifx::vst3ParameterId(spec.id);
        check(std::abs(controls.at(id)->getValue() - receiver.at(id)->getValue()) < 2e-6f,
              "Control did not restore from native preset");
    }
    std::ofstream file(output, std::ios::binary);
    file.write(static_cast<const char*>(preset.getData()), static_cast<std::streamsize>(preset.getSize()));
    file.flush();
    check(file.good(), "Could not save fingerprint input");
    plugin.releaseResources();
    restored.releaseResources();
}

} // namespace

int main(int argc, char** argv)
{
    try {
        check(argc >= 2 && argc <= 4,
              "Usage: vstifx_vst3_tests <bundle> [metadata [--verify] | --benchmark | --reference-metrics | --write-state <file>]");
        const auto runBenchmark = argc == 3 && std::string_view(argv[2]) == "--benchmark";
        const auto runReference = argc == 3 && std::string_view(argv[2]) == "--reference-metrics";
        const auto metadata = argc >= 3 && !runBenchmark && !runReference ? argv[2] : nullptr;
        const auto verify = argc == 4 && std::string_view(argv[3]) == "--verify";
        const juce::ScopedJuceInitialiser_GUI gui;
        juce::AudioPluginFormatManager formats;
        auto format = std::make_unique<juce::VST3PluginFormat>();
        juce::OwnedArray<juce::PluginDescription> types;
        format->findAllTypesForFile(types, juce::String::fromUTF8(argv[1]));
        check(types.size() == 1, "Expected one VST3 effect in the bundle");
        formats.addFormat(std::move(format));
        juce::String error;
        auto plugin = formats.createPluginInstance(*types[0], 48000, 512, error);
        if (plugin != nullptr && runBenchmark) {
            benchmark(*plugin);
            return 0;
        }
        if (plugin != nullptr && runReference) {
            referenceMetrics(*plugin);
            return 0;
        }
        auto restored = formats.createPluginInstance(*types[0], 48000, 512, error);
        if (plugin == nullptr || restored == nullptr)
            throw std::runtime_error(error.toStdString());
        const auto writeState = argc == 4 && std::string_view(argv[2]) == "--write-state";
        const juce::File module(juce::String::fromUTF8(argv[1]));
        if (types[0]->name == "VSTi-FX Compressor") {
            if (writeState)
                inspectPortableState(*plugin, *restored, vstifx::compressor::parameterSpecs(), argv[3]);
            else
                testCompressor(*plugin, module, metadata, verify);
            return 0;
        }
        const std::array products{
            Product{"Limiter", "56666C6D", vstifx::limiter::parameterSpecs},
            Product{"Ducking", "5666646B", vstifx::ducking::parameterSpecs},
            Product{"Reverb", "56667262", vstifx::reverb::parameterSpecs},
            Product{"Delay", "56666479", vstifx::delay::parameterSpecs},
            Product{"Meter", "56666D74", vstifx::meter::parameterSpecs},
            Product{"Multiband", "56666D62", vstifx::multiband::parameterSpecs},
            Product{"Saturation", "56667374", vstifx::saturation::parameterSpecs},
            Product{"Gate", "56666774", vstifx::gate::parameterSpecs},
            Product{"Stereo", "56667372", vstifx::stereo::parameterSpecs},
            Product{"Chorus", "56666368", vstifx::chorus::parameterSpecs},
            Product{"Transient", "5666746E", vstifx::transient::parameterSpecs},
            Product{"Filter", "5666666C", vstifx::filter::parameterSpecs},
            Product{"DeEsser", "56666473", vstifx::deesser::parameterSpecs},
            Product{"Spectrum", "56667370", vstifx::spectrum::parameterSpecs},
            Product{"Oscilloscope", "56666F73", vstifx::scope::parameterSpecs},
            Product{"Pitch", "56667074", vstifx::pitch::parameterSpecs}};
        for (const auto& product : products) {
            if (types[0]->name == "VSTi-FX " + juce::String(product.suffix.data())) {
                if (writeState)
                    inspectPortableState(*plugin, *restored, product.registry(), argv[3]);
                else
                    testAdditional(product, *plugin, *restored, module, metadata, verify);
                return 0;
            }
        }
        check(types[0]->name == "VSTi-FX Equalizer", "Unexpected product in the test bundle");
        if (writeState) {
            inspectPortableState(*plugin, *restored, parameterSpecs(), argv[3]);
            return 0;
        }
        const auto parameters = checkParameters(*plugin, parameterSpecs());
        check(plugin->getBusCount(true) == 1 && plugin->getBusCount(false) == 1, "Unexpected number of audio buses");
        check(plugin->supportsDoublePrecisionProcessing(), "Host cannot negotiate Float64");
        prepare(*plugin, 48000, false, false);
        prepare(*restored, 192000, true, true);
        check(std::abs(renderTone<float>(*plugin, 2, 1, 48000)) < 0.01, "Default is not flat for one-sample blocks");
        const auto set = [&](std::size_t index, float normalized) {
            parameters.at(vstifx::vst3ParameterId(parameterSpecs()[index].id))->setValueNotifyingHost(normalized);
        };
        set(bandIndex(4, enabled), 1.0f);
        set(bandIndex(4, gain), 5.0f / 6.0f); // +12 dB at 1 kHz.
        const auto t0 = std::chrono::steady_clock::now();
        check(std::abs(renderTone<float>(*plugin, 2, 1, 48000) - 12) < 0.04, "Host automation with one-sample blocks failed");
        const auto elapsed = std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t0).count();
        std::cout << "Stereo 48 kHz, block 1, 0.12 seconds of audio: " << elapsed << " ms wall time\n";
        juce::MemoryBlock state;
        plugin->getStateInformation(state);
        check(state.getSize() > 0 && state.getSize() < 64 * 1024, "Missing or oversized plugin state");
        restored->setStateInformation(state.getData(), static_cast<int>(state.getSize()));
        check(std::abs(renderTone<double>(*restored, 1, 257, 192000) - 12) < 0.04, "State restore across rates and precision failed");
        check(std::abs(renderTone<float>(*plugin, 2, 31, 48000, true)) < 0.02, "Host bypass is not dry after settling");

        checkClassIds(*plugin, module, componentId, controllerId);
        checkEditor(*plugin);
        plugin->releaseResources();
        restored->releaseResources();
        if (metadata != nullptr)
            writeMetadata(metadata, "VSTi-FX Equalizer", parameterSpecs(), componentId, controllerId, verify);
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}
