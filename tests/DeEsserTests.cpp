#include "DeEsser.h"
#include <iostream>

int main()
{
    using namespace vstifx::deesser;
    constexpr double rate = 48000;
    const auto measure = [&](Settings controls) {
        Engine engine;
        engine.prepare(rate, controls);
        double low{}, high{};
        for (int i = 0; i < 24000; ++i) {
            const auto a = std::sin(2 * std::numbers::pi * 300 * i / rate);
            const auto b = std::sin(2 * std::numbers::pi * 7000 * i / rate);
            const auto input = 0.25 * (a + b);
            const auto result = engine.process({input, input});
            if (i >= 19200) {
                low += result.first * a;
                high += result.first * b;
            }
        }
        return std::array{low / 600, high / 600, engine.reduction()};
    };
    Settings broadband;
    broadband.split = false;
    const auto broad = measure(broadband);
    if (broad[0] > 0.42 || broad[1] > 0.42 || broad[2] < 8)
        return 1;
    Settings split;
    const auto sharp = measure(split);
    if (sharp[0] < 0.97 || sharp[1] > 0.62 || sharp[2] < 8) {
        std::cerr << "Split lower band " << sharp[0] << " upper band " << sharp[1] << " attenuation " << sharp[2] << '\n';
        return 1;
    }
    split.listen = true;
    const auto listen = measure(split);
    return listen[0] < 0.01 && listen[1] > 0.60 ? 0 : 1;
}
