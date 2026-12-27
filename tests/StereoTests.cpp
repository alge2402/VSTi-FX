#include "Stereo.h"

#include <iostream>
#include <stdexcept>

using namespace vstifx::stereo;

void check(bool value, const char* message)
{
    if (!value)
        throw std::runtime_error(message);
}

int main()
{
    try {
        Engine engine;
        Settings controls;
        engine.prepare(48000, controls);
        const auto flat = engine.process({0.2, -0.3});
        check(std::abs(flat.first - 0.2) < 1e-12 && std::abs(flat.second + 0.3) < 1e-12, "Flat matrix" );
        controls.swap = controls.invertLeft = true;
        engine.prepare(48000, controls);
        const auto modified = engine.process({0.2, -0.3});
        check(std::abs(modified.first - 0.3) < 1e-12 && std::abs(modified.second - 0.2) < 1e-12, "Swap and phase inversion");
        controls = {};
        controls.bassMono = true;
        for (const auto frequency : {40., 1000.}) {
            engine.prepare(48000, controls);
            double power{};
            for (int i = 0; i < 9600; ++i) {
                const auto signal = 0.5 * std::sin(2 * std::numbers::pi * frequency * i / 48000);
                const auto out = engine.process({signal, -signal});
                if (i >= 4800)
                    power += out.first * out.first;
            }
            check(frequency < 100 ? power < 0.15 : power > 500, "Bass-mono crossover response");
            check(engine.correlation() < -0.999, "Goniometer correlation for anti-phase output");
        }
        controls = {};
        controls.audition = 1;
        engine.prepare(48000, controls);
        const auto mono = engine.process({0.3, 0.1});
        check(std::abs(mono.first - 0.2) < 1e-12 && mono.first == mono.second, "Mono compatibility switch");
    } catch (const std::exception& e) { std::cerr << e.what() << '\n'; return 1; }
}
