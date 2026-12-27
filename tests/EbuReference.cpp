#include "Meter.h"

#include <cstdio>
#include <iomanip>
#include <iostream>
#if defined(_WIN32)
#include <fcntl.h>
#include <io.h>
#endif

int main(int argc, char** argv)
{
    if (argc != 4)
        return 2;
    const auto rate = std::stoi(argv[1]);
    const auto channels = std::stoi(argv[2]);
    const auto bytesPerSample = std::stoi(argv[3]);
    if (rate < 44100 || rate > 192000 || channels < 1 || channels > 2 || bytesPerSample < 2 || bytesPerSample > 4)
        return 2;
#if defined(_WIN32)
    if (_setmode(_fileno(stdin), _O_BINARY) < 0)
        return 2;
#endif
    vstifx::meter::Engine meter;
    meter.prepare(rate);
    const auto scale = std::int64_t{1} << (8 * bytesPerSample - 1);
    const auto decode = [&](const unsigned char* sample) {
        std::uint32_t encoded{};
        for (int i = 0; i < bytesPerSample; ++i)
            encoded |= static_cast<std::uint32_t>(sample[i]) << (8 * i);
        const auto signedValue = encoded >= static_cast<std::uint64_t>(scale) ? encoded - 2 * scale : encoded;
        return static_cast<double>(signedValue) / static_cast<double>(scale);
    };
    const auto frameBytes = static_cast<std::size_t>(bytesPerSample * channels);
    std::array<unsigned char, 8 * 4096> input{};
    double shortMaximum{-120}, momentaryMaximum{-120};
    for (std::size_t count = 0; (count = std::fread(input.data(), frameBytes, 4096, stdin)) != 0;) {
        for (std::size_t i = 0; i < count; ++i) {
            const auto* p = input.data() + i * frameBytes;
            const auto l = decode(p);
            meter.process({l, channels == 1 ? l : decode(p + bytesPerSample)}, channels == 1);
            if (meter.hasUpdate()) {
                const auto block = meter.readings();
                shortMaximum = std::max(shortMaximum, block.shortTerm);
                momentaryMaximum = std::max(momentaryMaximum, block.momentary);
            }
        }
    }
    if (std::ferror(stdin))
        return 2;
    const auto result = meter.readings();
    for (int i = 0; i <= vstifx::dsp::TruePeak::latency; ++i)
        meter.process({}, channels == 1);
    const auto truePeak = 20 * std::log10(std::max(1e-6, meter.readings().truePeak));
    std::cout << std::setprecision(10) << "{\"I\":" << result.integrated << ",\"LRA\":" << result.lra
              << ",\"S\":" << result.shortTerm << ",\"Max S\":" << shortMaximum
              << ",\"Max M\":" << momentaryMaximum << ",\"TP\":" << truePeak << "}\n";
}
