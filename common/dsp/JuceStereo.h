#pragma once

#include "Signal.h"

#include <juce_audio_basics/juce_audio_basics.h>
#include <atomic>

namespace vstifx::dsp {

template <class T, class Function>
float renderStereo(juce::AudioBuffer<T>& buffer, int mainChannels, Function&& process) noexcept
{
    juce::ScopedNoDenormals noDenormals;
    if (buffer.getNumChannels() == 0)
        return 0;
    const auto mono = mainChannels == 1 || buffer.getNumChannels() == 1;
    auto* l = buffer.getWritePointer(0);
    auto* r = mono ? nullptr : buffer.getWritePointer(1);
    const auto clean = [](double value) { return std::clamp(finiteSample(value), -1e12, 1e12); };
    float peak{};
    for (int i = 0; i < buffer.getNumSamples(); ++i) {
        const auto left = clean(static_cast<double>(l[i]));
        const auto right = r ? clean(static_cast<double>(r[i])) : left;
        const auto output = process(Stereo<double>{left, right});
        l[i] = static_cast<T>(clean(mono ? 0.5 * (output.first + output.second) : output.first));
        if (r)
            r[i] = static_cast<T>(clean(output.second));
        peak = std::max(peak, static_cast<float>(std::abs(l[i])));
        if (r)
            peak = std::max(peak, static_cast<float>(std::abs(r[i])));
    }
    return peak;
}

inline void offerPeak(std::atomic<float>& meter, float value) noexcept
{
    auto old = meter.load(std::memory_order_relaxed);
    if (value > old)
        meter.compare_exchange_strong(old, value, std::memory_order_relaxed);
}

} // namespace vstifx::dsp
