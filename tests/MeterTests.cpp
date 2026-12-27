#include "Meter.h"

#include <iostream>
#include <stdexcept>

using namespace vstifx;

void check(bool value, const char* message)
{
    if (!value)
        throw std::runtime_error(message);
}

int main()
{
    try {
        meter::EnergyHistogram distribution;
        const auto power = [](double lufs) { return std::pow(10.0, (lufs + 0.691) / 10); };
        for (int i = 0; i < 10; ++i) {
            distribution.add(power(-23));
            distribution.add(power(-41));
            distribution.add(power(-80));
        }
        check(std::abs(distribution.integrated() + 23) < 0.01, "Relative integrated gate");
        check(std::abs(distribution.range() - 18) < 0.11, "Loudness range and absolute gate");

        for (const auto rate : {44100.0, 48000.0, 192000.0}) {
            meter::Engine m;
            m.prepare(rate);
            const auto amp = dsp::gainFromDb(-23.0);
            for (int i = 0; i < rate * 3.2; ++i) {
                const auto signal = amp * std::sin(2 * std::numbers::pi * 1000 * i / rate);
                m.process({signal, -signal}, false);
            }
            const auto r = m.readings();
            check(std::abs(r.integrated + 23) < 0.1 && std::abs(r.shortTerm + 23) < 0.1, "Stereo loudness calibration");
            check(std::abs(r.correlation + 1.0) < 1e-8, "Antiphase stereo correlation");
            check(r.lra < 0.1 && r.clipped == 0, "Constant tone range or clipping flag");
            check(std::abs(r.truePeak - amp) < 1e-4, "True peak on 1 kHz tone");
            m.process({1.01, 0}, false);
            check(m.readings().clipped == 1 && m.readings().samplePeak == 1.01, "Clipping counter");
            m.reset();
            check(m.readings().clipped == 0 && m.readings().integrated == -120, "Reset measurements");
        }
    } catch (const std::exception& e) { std::cerr << e.what() << '\n'; return 1; }
}
