#include "Equalizer.h"
#include "Parameters.h"

#include <iostream>
#include <set>
#include <stdexcept>

using namespace vstifx::eq;

namespace {

void check(bool value, const char* message)
{
    if (!value)
        throw std::runtime_error(message);
}

void testRouting()
{
    constexpr double rate = 48000, hz = 1000;
    for (const auto route : {Route::stereo, Route::left, Route::right, Route::mid, Route::side}) {
        Settings settings;
        settings.strips[0] = {true, FilterType::bell, route, hz, 12, 0.75, 1};
        const auto expected = transfer(settings, rate, hz, {1.0, -0.5});
        Engine engine;
        engine.prepare(rate, settings);
        double l{}, r{}, power{};
        for (int i = 0; i < 9600; ++i) {
            const auto input = std::sin(2 * std::numbers::pi * hz * i / rate);
            const auto output = engine.process({input, -0.5 * input}, false);
            if (i >= 4800) {
                l += output.first * input;
                r += output.second * input;
                power += input * input;
            }
        }
        check(std::abs(l / power - expected[0].real()) < 1e-10, "Left routing mismatch");
        check(std::abs(r / power - expected[1].real()) < 1e-10, "Right routing mismatch");
    }
}

void testCutsAndBypass()
{
    for (const auto rate : {44100.0, 48000.0, 96000.0, 192000.0}) {
        for (std::size_t stages = 1; stages <= 4; ++stages) {
            Settings settings;
            settings.strips[bandCount] = {true, FilterType::highPass, Route::stereo, 1000, 0, defaultQ, stages};
            settings.strips[bandCount + 1] = {true, FilterType::lowPass, Route::stereo, 10000, 0, defaultQ, stages};
            const auto low = transfer(settings, rate, 1000, {1.0, 1.0});
            const auto at100 = transfer(settings, rate, 100, {1.0, 1.0});
            check(std::abs(20 * std::log10(std::abs(low[0])) + 3.0103) < 0.05, "Cut must be near -3 dB at corner");
            check(20 * std::log10(std::abs(at100[0])) < -39.9 * stages, "Cut cascade slope");
            Engine engine;
            engine.prepare(rate, settings);
            for (int i = 0; i < 1000; ++i) {
                const auto sample = engine.process({i == 0 ? 1.0 : 0.0, 0.0}, false);
                check(std::isfinite(sample.first) && std::abs(sample.first) <= 1.0, "Unstable cut impulse");
            }
            const auto prior = engine.process({0.2, 0.2}, true).first;
            settings.bypass = true;
            engine.update(settings);
            const auto next = engine.process({0.2, 0.2}, true).first;
            check(std::abs(next - prior) < 0.2, "Bypass change must begin with a fade");
            for (int i = 0; i < static_cast<int>(rate * 0.01); ++i)
                static_cast<void>(engine.process({0.2, 0.2}, true));
            check(engine.process({0.2, 0.2}, true).first == 0.2, "Settled bypass must be dry");
        }
    }
}

void testRegistry()
{
    std::set<std::uint32_t> ids;
    const auto& specs = parameterSpecs();
    check(specs.size() == parameterCount, "Unexpected number of parameters");
    for (const auto& spec : specs) {
        check(ids.insert(vstifx::vst3ParameterId(spec.id)).second, "VST3 parameter collision");
        check(spec.minimum <= spec.initial && spec.initial <= spec.maximum, "Default out of range");
    }
    check(specs[bandIndex(0, gain)].id == "band1_db", "Band parameter ID changed");
}

} // namespace

int main()
{
    try {
        testRouting();
        testCutsAndBypass();
        testRegistry();
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}
