#include "Multiband.h"

#include <iostream>
#include <stdexcept>

using namespace vstifx::multiband;

void check(bool value, const char* message)
{
    if (!value)
        throw std::runtime_error(message);
}

double render(Engine& effect, double rate, double hz, double dry, double side)
{
    double power{};
    const auto sampleCount = static_cast<int>(rate * 0.2);
    for (int i = 0; i < sampleCount; ++i) {
        const auto v = std::sin(2 * std::numbers::pi * hz * i / rate);
        const auto sample = effect.process({dry * v, dry * v}, {side * v, side * v});
        if (i >= sampleCount / 2)
            power += sample.first * sample.first;
    }
    return std::sqrt(4 * power / sampleCount);
}

int main()
{
    try {
        constexpr double rate = 48000;
        Engine effect;
        for (std::size_t count = 2; count <= 5; ++count) {
            Settings settings;
            settings.count = count;
            for (const auto frequency : {80., 120., 250., 420., 920., 1900., 4400., 6200., 10000.}) {
                effect.prepare(rate, settings);
                const auto measured = render(effect, rate, frequency, 0.25, 0);
                check(std::abs(measured - 0.25) < 1e-4, "Combined links must have unity magnitude");
            }
        }
        Settings settings;
        settings.external = true;
        settings.bands[0].ratio = 8;
        settings.bands[0].attack = 0.2;
        settings.bands[0].threshold = -30;
        settings.bands[0].solo = true;
        effect.prepare(rate, settings);
        const auto silentKey = render(effect, rate, 70, 0.2, 0);
        const auto loudKey = render(effect, rate, 70, 0.2, 0.65);
        check(silentKey > 0.15 && loudKey < silentKey * 0.3, "Independent aux signal must reduce selected band");
        check(effect.readings[0] > 6, "Band must report its gain reduction");
        settings.bands[0].mute = true;
        effect.update(settings);
        check(render(effect, rate, 70, 0.2, 0) < silentKey * 0.2, "Band mute must remove that band");
    } catch (const std::exception& e) { std::cerr << e.what() << '\n'; return 1; }
}
