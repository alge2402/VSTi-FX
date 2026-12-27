#include "Filter.h"
#include <iostream>

int main()
{
    using namespace vstifx::filter;
    constexpr double rate = 48000;
    Settings controls;
    controls.cutoff = 1000;
    controls.stages = 3;
    if (response(controls, rate, 1000, 200) < 0.99 || response(controls, rate, 1000, 4000) > 0.002)
        return 1;
    controls.mode = Mode::high;
    if (response(controls, rate, 1000, 4000) < 0.99 || response(controls, rate, 1000, 200) > 0.002)
        return 1;
    controls.mode = Mode::notch;
    if (response(controls, rate, 1000, 1000) > 0.0001)
        return 1;
    controls.mode = Mode::comb;
    controls.resonance = 9;
    if (response(controls, rate, 1000, 1000) > 0.03 || response(controls, rate, 1000, 1500) < 0.99)
        return 1;
    controls.mode = Mode::band;
    controls.model = Model::driven;
    controls.envelopeDepth = 2;
    controls.lfoDepth = 3;
    controls.drive = 24;
    controls.rate = 12;
    Engine engine;
    engine.prepare(rate, controls);
    double minimum = rate, maximum{};
    for (int i = 0; i < 16000; ++i) {
        const auto result = engine.process({std::sin(i * 0.45), 0});
        if (!std::isfinite(result.first) || std::abs(result.first) > 2.1)
            return 1;
        minimum = std::min(minimum, engine.frequency());
        maximum = std::max(maximum, engine.frequency());
    }
    if (maximum < 8000 || minimum > 900) {
        std::cerr << "Modulation limits " << minimum << " to " << maximum << " Hz\n";
        return 1;
    }
}
