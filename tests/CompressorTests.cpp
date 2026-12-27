#include "Compressor.h"

#include <iostream>
#include <stdexcept>

using namespace vstifx::compressor;

namespace {

void check(bool value, const char* message)
{
    if (!value)
        throw std::runtime_error(message);
}

void testKnee()
{
    check(reductionDb(-20, -18, 0.75, 0) == 0, "Hard knee below threshold");
    check(reductionDb(-6, -18, 0.75, 0) == 9, "4:1 compression curve");
    check(reductionDb(-18, -18, 0.75, 8) == 0.75, "Soft knee at threshold");
    for (const auto offset : {-4.0, 4.0})
        check(std::abs(reductionDb(-18 + offset - 1e-6, -18, 0.75, 8)
                       - reductionDb(-18 + offset + 1e-6, -18, 0.75, 8)) < 2e-6, "Soft knee continuity");
}

void testAux()
{
    for (const auto rate : {44100.0, 48000.0, 192000.0}) {
        Settings settings;
        settings.external = true;
        settings.threshold = -24;
        settings.knee = 0;
        settings.attack = 1;
        settings.link = 0;
        Engine engine;
        engine.prepare(rate, settings);
        check(engine.latency() == static_cast<std::size_t>(std::ceil(0.02 * rate)), "Incorrect delay budget");
        for (std::size_t i = 0; i < engine.latency(); ++i)
            check(engine.process({0.1, 0.1}, {}).first == 0, "Main signal arrived before reported latency");
        check(engine.process({0.1, 0.1}, {}).first == 0.1, "Silent aux must leave main dry");
        Engine::Stereo out;
        for (int i = 0; i < rate * 0.08; ++i)
            out = engine.process({0.1, 0.1}, {0.5, 0});
        check(out.first < 0.024 && out.second == 0.1, "Left-only aux must reduce only left when link is off");
        settings.link = 1;
        engine.update(settings);
        for (int i = 0; i < rate * 0.08; ++i)
            out = engine.process({0.1, 0.1}, {0.5, 0});
        check(std::abs(out.first - out.second) < 1e-8, "Stereo link failed");
        settings.listen = true;
        engine.update(settings);
        for (int i = 0; i < rate * 0.03; ++i)
            out = engine.process({0.1, 0.1}, {0.5, 0});
        check(out.first == 0.5 && out.second == 0, "Listen must emit the aux input");
        settings.bypass = true;
        engine.update(settings);
        for (int i = 0; i < rate * 0.03; ++i)
            out = engine.process({0.1, 0.1}, {0.5, 0});
        check(out.first == 0.1 && out.second == 0.1, "Bypass must emit latency-aligned main signal");
    }
}

} // namespace

int main()
{
    try {
        testKnee();
        testAux();
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}
