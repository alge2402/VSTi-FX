#include "Pitch.h"
#include <iostream>

namespace {

constexpr double rate = 48000;

struct AudioMeasurement {
    vstifx::pitch::Reading reading;
    double expected{}, original{}, max{};
};

AudioMeasurement measure(vstifx::pitch::Settings settings, double inputFrequency, double expectedFrequency)
{
    vstifx::pitch::Engine engine;
    engine.prepare(rate, settings);
    std::complex<double> expected{}, original{};
    double peak{};
    constexpr int start = 33600, count = 24000;
    for (int i = 0; i < start + count; ++i) {
        const auto angle = 2 * std::numbers::pi * i / rate;
        const auto signal = 0.3 * std::sin(angle * inputFrequency);
        const auto sample = engine.process({signal, signal}).first;
        peak = std::max(peak, std::abs(sample));
        if (i >= start) {
            expected += sample * std::polar(1.0, -angle * expectedFrequency);
            original += sample * std::polar(1.0, -angle * inputFrequency);
        }
    }
    return {engine.current(), std::abs(expected) * 2 / count, std::abs(original) * 2 / count, peak};
}

bool detectionAcrossSampleRates()
{
    for (const auto sampleRate : {44100.0, 48000.0, 88200.0, 96000.0, 192000.0}) {
        vstifx::pitch::Detector detector;
        detector.prepare(sampleRate);
        for (const auto frequency : {57.0, 178.0, 440.3, 1000.0}) {
            detector.reset();
            for (int i = 0; i < static_cast<int>(sampleRate * 0.12); ++i) {
                const auto angle = 2 * std::numbers::pi * i * frequency / sampleRate;
                const auto signal = 0.08 + 0.25 * std::sin(angle) + 0.07 * std::sin(2 * angle);
                static_cast<void>(detector.feed(signal));
            }
            const auto estimate = detector.estimate();
            if (std::abs(estimate.frequency - frequency) > frequency * 0.002 || estimate.confidence < 0.98) {
                std::cerr << "Detection at " << sampleRate << " Hz for " << frequency << " Hz: "
                          << estimate.frequency << " confidence " << estimate.confidence << '\n';
                return false;
            }
        }
    }
    return true;
}

} // namespace

int main()
{
    using namespace vstifx::pitch;
    if (!detectionAcrossSampleRates())
        return 1;
    if (nearestNote(61.2, 0, ScaleMode::major) != 62 || nearestNote(61.2, 0, ScaleMode::chromatic) != 61
        || nearestNote(63.2, 0, ScaleMode::minor) != 63)
        return 1;
    Settings shift;
    shift.shift = 12;
    shift.strength = 0;
    shift.formants = 0;
    for (auto offline : {false, true}) {
        shift.offline = offline;
        const auto measured = measure(shift, 440, 880);
        if (measured.expected < 0.10 || measured.original > 0.03 || measured.max > 1.0
            || std::abs(measured.reading.pitch - 69) > 0.03) {
            std::cerr << "Octave shift " << offline << ": " << measured.expected << " each fundamental "
                << measured.original << " peak " << measured.max << " note " << measured.reading.pitch << '\n';
            return 1;
        }
    }
    Settings correction;
    correction.humanize = 0;
    correction.formants = 0;
    const auto retuned = measure(correction, 430, 440);
    if (retuned.reading.target != 69 || retuned.reading.applied < 38 || retuned.reading.applied > 42
        || retuned.expected < 0.10 || retuned.original > retuned.expected * 0.35) {
        std::cerr << "Correction " << retuned.reading.applied << " cents. Corrected amplitude " << retuned.expected
            << " original " << retuned.original << '\n';
        return 1;
    }
    Engine bypass;
    correction.bypass = true;
    bypass.prepare(rate, correction);
    const auto latency = Engine::latencyFor(rate);
    for (std::size_t i = 0; i < latency + 2; ++i) {
        const auto actual = bypass.process({i == 0 ? 0.5 : 0.0, 0.0}).first;
        if (actual != (i == latency ? 0.5 : 0.0))
            return 1;
    }
}
