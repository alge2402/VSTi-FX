#pragma once

#include "dsp/Fft.h"
#include <array>

namespace vstifx::spectrum {

enum class Channels { stereo, midSide, mid };

class Analyzer {
public:
    void prepare(std::size_t size)
    {
        fft.prepare(size);
        window.resize(size);
        work.resize(size);
        for (std::size_t slot = 0; slot < window.size(); ++slot)
            window[slot] = dsp::hann(slot, size);
        for (auto& channel : power)
            channel.assign(size / 2 + 1, 0);
    }

    void analyze(std::span<const dsp::Stereo<float>> ring, std::size_t cursor, Channels channels)
    {
        const auto size = work.size();
        const auto begin = (cursor + ring.size() - size) % ring.size();
        for (std::size_t i = 0; i < size; ++i) {
            const auto frame = ring[(begin + i) % ring.size()];
            const auto mid = (frame.first + frame.second) * 0.5;
            const auto side = (frame.first - frame.second) * 0.5;
            const auto first = channels == Channels::stereo ? frame.first : mid;
            const auto second = channels == Channels::stereo ? frame.second : side;
            work[i] = std::complex<double>(first, second) * window[i];
        }
        fft.transform(work);
        for (std::size_t bin = 0; bin <= size / 2; ++bin) {
            const auto mirror = std::conj(work[(size - bin) % size]);
            const auto scale = (bin == 0 || bin == size / 2 ? 2.0 : 4.0) / static_cast<double>(size);
            power[0][bin] = std::norm((work[bin] + mirror) * (0.5 * scale));
            power[1][bin] = std::norm((work[bin] - mirror) * (0.5 * scale));
        }
    }

    [[nodiscard]] const auto& getPower() const noexcept { return power; }

private:
    dsp::Fft fft;
    std::vector<double> window;
    std::vector<std::complex<double>> work;
    std::array<std::vector<double>, 2> power;
};

} // namespace vstifx::spectrum
