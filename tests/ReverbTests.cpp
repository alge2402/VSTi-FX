#include "Reverb.h"

#include <iostream>
#include <stdexcept>

using namespace vstifx::reverb;

double render(int model, double rate)
{
    Settings s;
    s.model = model;
    s.predelay = 30;
    s.decay = 1.25;
    s.mix = 1;
    Engine engine;
    engine.prepare(rate, s);
    double expected{}, tail{}, final{};
    for (int i = 0; i < rate * 2.8; ++i) {
        const auto input = i == 0 ? 1.0 : 0.0;
        const auto output = engine.process({input, 0});
        if (!std::isfinite(output.first) || !std::isfinite(output.second))
            throw std::runtime_error("Non-finite reverb impulse response");
        if (i < rate * 0.029 && std::abs(output.first) > 1e-10)
            throw std::runtime_error("Pre-delay leaked signal");
        if (i > rate * 0.03 && i < rate * 0.5)
            expected += output.first * output.first;
        if (i > rate * 0.45 && i < rate * 0.75)
            tail += output.first * output.first;
        if (i > rate * 2.4)
            final += output.first * output.first;
    }
    if (expected < 1e-6 || tail < 1e-9 || final > tail * 0.001)
        throw std::runtime_error("Missing or unstable reverb tail");
    return expected;
}

int main()
{
    try {
        for (const auto rate : {44100.0, 48000.0, 192000.0}) {
            double previous{};
            for (int model = 0; model < 5; ++model) {
                const auto energy = render(model, rate);
                if (std::abs(energy - previous) < 1e-7)
                    throw std::runtime_error("Algorithms have indistinguishable impulse responses");
                previous = energy;
            }
        }
    } catch (const std::exception& e) { std::cerr << e.what() << '\n'; return 1; }
}
