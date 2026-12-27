#include "Limiter.h"

#include <iostream>
#include <stdexcept>

using namespace vstifx;

namespace {

void check(bool value, const char* message)
{
    if (!value)
        throw std::runtime_error(message);
}

void testPeakModes()
{
    constexpr double rate = 48000;
    const auto test = [&](bool truePeak, int factor, double lead) {
        limiter::Engine engine;
        limiter::Settings settings;
        settings.ceiling = -1;
        settings.factor = factor;
        settings.truePeak = truePeak;
        settings.lookahead = lead;
        engine.prepare(rate, settings);
        check(engine.latency() == 976, "Lookahead and interpolation latency");
        double sampleMax{}, intersampleMax{};
        for (int i = 0; i < 10000; ++i) {
            const auto input = 1.2 * std::sin(i * std::numbers::pi / 2 + std::numbers::pi / 4);
            const auto output = engine.process({input, -input}, false);
            if (i < 976)
                check(output.first == 0, "Output arrived before latency");
            if (i > 2400) {
                sampleMax = std::max(sampleMax, std::abs(output.first));
                intersampleMax = std::max(intersampleMax, engine.truePeak());
            }
        }
        check(sampleMax <= dsp::gainFromDb(-1.0) + 1e-10, "Sample peak ceiling exceeded");
        return intersampleMax;
    };
    check(test(false, 4, 5) > 1.1, "Sample peak mode must preserve the test intersample peak");
    for (const int factor : {2, 4, 8})
        for (const double lead : {0, 5, 20})
            check(test(true, factor, lead) <= dsp::gainFromDb(-1.0) + 1e-3, "True peak mode exceeded the test ceiling");
}

void testLoudness()
{
    for (const auto rate : {44100.0, 48000.0, 96000.0, 192000.0}) {
        limiter::Engine engine;
        engine.prepare(rate, {});
        for (int i = 0; i < rate * 0.65; ++i) {
            const auto signal = dsp::gainFromDb(-23.0) * std::sin(2 * std::numbers::pi * 1000 * i / rate);
            static_cast<void>(engine.process({signal, signal}, false));
        }
        check(std::abs(engine.momentaryLufs() + 23.0) < 0.1, "Wrong momentary loudness on 1 kHz stereo reference");
    }
}

} // namespace

int main()
{
    try {
        testPeakModes();
        testLoudness();
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}
