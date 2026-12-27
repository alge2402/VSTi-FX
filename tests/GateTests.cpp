#include "Gate.h"

#include <iostream>
#include <stdexcept>

using namespace vstifx::gate;

void check(bool value, const char* message)
{
    if (!value)
        throw std::runtime_error(message);
}

int main()
{
    try {
        const auto rate = 48000;
        Engine engine;
        Settings controls;
        controls.threshold = -20;
        controls.attack = controls.release = 1;
        controls.hold = 25;
        engine.prepare(rate, controls);
        check(engine.process({0, 0}) < 0.002, "Quiet signal should start gated");
        for (int i = 0; i < 400; ++i)
            static_cast<void>(engine.process({0.2, 0.2}));
        check(engine.process({0, 0}) > 0.99, "Gate did not honour hold after the attack");
        for (int i = 0; i < 3000; ++i)
            static_cast<void>(engine.process({0.08, 0.08}));
        check(engine.process({0, 0}) > 0.99, "Closing hysteresis chattered near the threshold");
        for (int i = 0; i < 2400; ++i)
            static_cast<void>(engine.process({0, 0}));
        check(engine.process({0, 0}) < 0.002, "Gate failed to release");

        controls.mode = Mode::rhythm;
        engine.startBlock(controls, 0, 0, true);
        for (int i = 0; i < 400; ++i)
            static_cast<void>(engine.process({0, 0}));
        check(engine.process({0, 0}) > 0.99, "Pattern first step is open");
        engine.startBlock(controls, 0.2, 0, true);
        for (int i = 0; i < 600; ++i)
            static_cast<void>(engine.process({0, 0}));
        check(engine.process({0, 0}) < 0.002, "Pattern did not follow host position");
    } catch (const std::exception& e) { std::cerr << e.what() << '\n'; return 1; }
}
