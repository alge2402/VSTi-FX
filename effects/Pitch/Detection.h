#pragma once

#include "dsp/Fft.h"
#include <array>
#include <limits>

namespace vstifx::pitch {

struct Estimate { double frequency{}, confidence{}; };

class Detector {
public:
    void prepare(double rate)
    {
        sampleRate = rate;
        minimumLag = std::max<std::size_t>(2, static_cast<std::size_t>(rate / 1200));
        maximumLag = static_cast<std::size_t>(std::ceil(rate / 55));
        frames = maximumLag * 2 + 2;
        const auto halfSize = std::bit_ceil(frames * 2) / 2;
        fft.prepare(halfSize);
        work.resize(halfSize);
        power.resize(halfSize + 1);
        rotation.resize(halfSize);
        for (std::size_t bin = 0; bin < halfSize; ++bin)
            rotation[bin] = std::polar(1.0, -std::numbers::pi * static_cast<double>(bin)
                                                 / static_cast<double>(halfSize));
        ring.resize(frames);
        prefix.resize(frames + 1);
        difference.resize(maximumLag + 2);
        interval = static_cast<std::size_t>(std::max(64.0, std::round(rate * 0.012)));
        reset();
    }

    void reset() noexcept
    {
        std::fill(ring.begin(), ring.end(), 0.0);
        cursor = received = counter = 0;
        latest = {};
    }

    [[nodiscard]] bool feed(double signal) noexcept
    {
        ring[cursor] = signal;
        if (++cursor == frames)
            cursor = 0;
        received = std::min(frames, received + 1);
        if (++counter < interval)
            return false;
        counter = 0;
        if (received < frames)
            return false;
        latest = detect();
        return true;
    }

    [[nodiscard]] Estimate estimate() const noexcept { return latest; }
    [[nodiscard]] double hopSeconds() const noexcept { return static_cast<double>(interval) / sampleRate; }

private:
    void correlate() noexcept
    {
        // Pack even and odd real samples into one complex transform. The second
        // half of the full power spectrum is the mirror of the first half.
        const auto halfSize = work.size();
        fft.transform(work);
        for (std::size_t bin = 0; bin < halfSize; ++bin) {
            const auto mirror = std::conj(work[bin == 0 ? 0 : halfSize - bin]);
            const auto even = (work[bin] + mirror) * 0.5;
            const auto oddPair = work[bin] - mirror;
            const std::complex<double> odd{oddPair.imag() * 0.5, -oddPair.real() * 0.5};
            power[bin] = std::norm(even + rotation[bin] * odd);
        }
        const auto nyquist = work.front().real() - work.front().imag();
        power[halfSize] = nyquist * nyquist;

        // Repack the inverse transform so each complex value contains two
        // successive real autocorrelation lags.
        for (std::size_t bin = 0; bin < halfSize; ++bin) {
            const auto lower = power[bin];
            const auto upper = power[halfSize - bin];
            const auto even = (lower + upper) * 0.5;
            const auto odd = (lower - upper) * 0.5;
            work[bin] = {even + rotation[bin].imag() * odd, rotation[bin].real() * odd};
        }
        fft.transform(work, true);
    }

    [[nodiscard]] Estimate detect() noexcept
    {
        double mean{};
        for (auto sample : ring)
            mean += sample;
        mean /= static_cast<double>(frames);
        prefix[0] = 0;
        auto read = cursor;
        for (std::size_t i = 0; i < frames; i += 2) {
            const auto even = ring[read] - mean;
            if (++read == frames)
                read = 0;
            const auto odd = ring[read] - mean;
            if (++read == frames)
                read = 0;
            work[i / 2] = {even, odd};
            prefix[i + 1] = prefix[i] + even * even;
            prefix[i + 2] = prefix[i + 1] + odd * odd;
        }
        if (prefix[frames] < 1e-8 * static_cast<double>(frames))
            return {};
        std::fill(work.begin() + static_cast<std::ptrdiff_t>(frames / 2), work.end(), std::complex<double>{});
        correlate();
        double running{};
        for (std::size_t lag = 1; lag <= maximumLag + 1; ++lag) {
            const auto energy = prefix[frames - lag] + prefix[frames] - prefix[lag];
            const auto pair = work[lag / 2];
            const auto correlation = lag % 2 == 0 ? pair.real() : pair.imag();
            const auto error = std::max(0.0, (energy - 2 * correlation) / static_cast<double>(frames - lag));
            running += error;
            difference[lag] = running > 1e-15 ? error * static_cast<double>(lag) / running : 1;
        }
        std::size_t selected{};
        for (std::size_t lag = minimumLag; lag <= maximumLag; ++lag) {
            if (difference[lag] >= 0.18)
                continue;
            while (lag < maximumLag && difference[lag + 1] < difference[lag])
                ++lag;
            selected = lag;
            break;
        }
        if (selected == 0)
            return {};
        const auto a = difference[selected - 1], b = difference[selected], c = difference[selected + 1];
        const auto curvature = a - 2 * b + c;
        const auto offset = curvature > 1e-12 ? std::clamp(0.5 * (a - c) / curvature, -0.5, 0.5) : 0.0;
        return {sampleRate / (static_cast<double>(selected) + offset), 1 - b};
    }

    dsp::Fft fft;
    std::vector<std::complex<double>> work, rotation;
    std::vector<double> ring, prefix, difference, power;
    std::size_t frames{}, minimumLag{}, maximumLag{}, interval{}, counter{}, cursor{}, received{};
    double sampleRate{48000};
    Estimate latest;
};

enum class ScaleMode { chromatic, major, minor, pentatonicMajor, pentatonicMinor };

inline double midiNote(double frequency) noexcept { return 69 + 12 * std::log2(frequency / 440); }

inline int nearestNote(double midi, int root, ScaleMode scale) noexcept
{
    constexpr std::array<unsigned, 5> modes{0xFFF, 0xAB5, 0x5AD, 0x295, 0x4A9};
    const auto mask = modes[static_cast<std::size_t>(scale)];
    const auto note = static_cast<int>(std::floor(midi));
    auto distance = std::numeric_limits<double>::max();
    auto choice = note;
    for (int candidate = note - 6; candidate <= note + 6; ++candidate) {
        const auto pitchClass = (candidate - root + 132) % 12;
        const auto error = std::abs(midi - candidate);
        if (((mask >> pitchClass) & 1u) != 0 && error < distance) {
            choice = candidate;
            distance = error;
        }
    }
    return choice;
}

} // namespace vstifx::pitch
