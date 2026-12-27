#include "Transient.h"
#include <iostream>

int main()
{
    using namespace vstifx::transient;
    Settings controls{12, -9, 0.7, 850, 0, 1, false};
    Engine engine;
    engine.prepare(48000, controls);
    double onsets{}, earlyPower{}, latePower{};
    for (int i = 0; i < 16000; ++i) {
        const auto dry = 0.4 * std::sin(2 * std::numbers::pi * 1000 * i / 48000);
        const auto result = engine.process({dry, dry});
        onsets = std::max(onsets, result.activity);
        if (i < 300)
            earlyPower += result.audio.first * result.audio.first;
        if (i >= 15000)
            latePower += result.audio.first * result.audio.first;
    }
    if (onsets < 0.8 || earlyPower < 85 || latePower > 45) {
        std::cerr << "Onset " << onsets << " early energy " << earlyPower << " sustained energy " << latePower << '\n';
        return 1;
    }
    controls.split = true;
    controls.mix = 0;
    engine.prepare(48000, controls);
    const auto output = engine.process({0.4, -0.5}).audio;
    return output.first == 0.4 && output.second == -0.5 ? 0 : 1;
}
