#include "Chorus.h"
#include <iostream>

int main()
{
    using namespace vstifx::chorus;
    constexpr double rate = 48000;
    Engine engine;
    for (int mode = 0; mode < 7; ++mode) {
        Settings controls{static_cast<Mode>(mode), vstifx::dsp::Wave::triangle, 4, 0.9, 0.7, 0.22, 1};
        engine.prepare(rate, controls);
        engine.update(controls);
        double difference{}, stereo{};
        for (int i = 0; i < rate / 3; ++i) {
            const auto input = 0.3 * std::sin(2 * std::numbers::pi * 400 * i / rate);
            const auto out = engine.process({input, input});
            if (!std::isfinite(out.first) || !std::isfinite(out.second) || std::abs(out.first) > 4)
                return 1;
            difference += std::abs(input - out.first);
            stereo += std::abs(out.first - out.second);
        }
        if (difference < 100 || stereo < 10) {
            std::cerr << "Mode " << mode << " difference " << difference << " stereo " << stereo << '\n';
            return 1;
        }
    }
    Settings dry;
    dry.mix = 0;
    engine.prepare(rate, dry);
    engine.update(dry);
    const auto output = engine.process({0.2, -0.5});
    return output.first == 0.2 && output.second == -0.5 ? 0 : 1;
}
