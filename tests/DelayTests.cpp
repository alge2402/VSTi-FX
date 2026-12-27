#include "Delay.h"

#include <iostream>
#include <stdexcept>

using namespace vstifx::delay;

void check(bool value, const char* message)
{
    if (!value)
        throw std::runtime_error(message);
}

int main()
{
    try {
        for (const auto rate : {44100.0, 48000.0, 192000.0}) {
            const auto time = static_cast<int>(rate) / 100;
            Settings settings;
            settings.milliseconds = 10;
            settings.routing = 2;
            settings.feedback = 0.5;
            settings.wet = 1;
            Engine delay;
            delay.prepare(rate, settings);
            for (int i = 0; i <= time * 5; ++i) {
                const auto input = i == 0 ? 1.0 : 0.0;
                const auto output = delay.process({input, input});
                if (i < time)
                    check(output.first == 0 && output.second == 0, "Delay output arrived too early");
                if (i == time)
                    check(std::abs(output.first - 1) < 1e-10 && std::abs(output.second) < 1e-10, "First ping-pong echo");
                if (i == time * 2)
                    check(std::abs(output.first) < 1e-10 && std::abs(output.second - 0.5) < 1e-10, "Cross feedback echo");
                if (i == time * 3)
                    check(std::abs(output.first - 0.25) < 1e-10, "Third repeat should return to the left channel");
            }
            settings.freeze = settings.tape = true;
            settings.mod = 1;
            delay.update(settings);
            for (int i = 0; i < rate * 0.5; ++i) {
                const auto output = delay.process({0, 0});
                check(std::isfinite(output.first) && std::abs(output.first) <= 1, "Unstable feedback in Freeze");
            }
        }
    } catch (const std::exception& e) { std::cerr << e.what() << '\n'; return 1; }
}
