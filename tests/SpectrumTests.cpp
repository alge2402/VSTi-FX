#include "Spectrum.h"
#include <iostream>

int main()
{
    using namespace vstifx::spectrum;
    constexpr std::size_t count = 2048, toneBin = 48;
    std::array<vstifx::dsp::Stereo<float>, count> ring{};
    for (std::size_t i = 0; i < count; ++i) {
        const auto sample = static_cast<float>(std::sin(2 * std::numbers::pi * i * toneBin / count));
        ring[i] = {sample, -sample * 0.5f};
    }
    Analyzer fft;
    fft.prepare(count);
    fft.analyze(ring, 0, Channels::stereo);
    const auto& power = fft.getPower();
    if (std::abs(power[0][toneBin] - 1) > 1e-6 || std::abs(power[1][toneBin] - 0.25) > 1e-6
        || power[0][toneBin + 4] > 1e-6)
        return 1;
    fft.analyze(ring, 96, Channels::midSide);
    const auto fftBin = std::distance(power[1].begin(), std::max_element(power[1].begin(), power[1].end()));
    return fftBin == toneBin && std::abs(power[0][toneBin] - 0.0625) < 1e-6
        && std::abs(power[1][toneBin] - 0.5625) < 1e-6 ? 0 : 1;
}
