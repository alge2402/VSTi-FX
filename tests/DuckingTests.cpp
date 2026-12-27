#include "Parameters.h"

#include <iostream>
#include <stdexcept>

using namespace vstifx::ducking;

namespace {

void check(bool value, const char* message)
{
    if (!value)
        throw std::runtime_error(message);
}

void testEnvelope()
{
    auto nodes = defaultCurve;
    nodes[2].time = nodes[3].time = 0.6;
    const auto model = ordered(nodes);
    for (std::size_t i = 1; i < model.size(); ++i)
        check(model[i].time > model[i - 1].time, "Coincident nodes must be deterministic and strictly ordered");
    check(std::abs(beatsFor(0, 1, 4) - 1.0 / 12) < 1e-12, "Triplet length");
    check(beatsFor(6, 2, 3) == 9, "Dotted two-bar length in 3/4");

    Engine engine;
    Settings settings;
    settings.attack = settings.release = 0.1;
    engine.prepare(48000, settings);
    engine.begin(settings, {0, 120, 1, true, true});
    double level{};
    for (int i = 0; i < 128; ++i)
        level = engine.gain(defaultCurve, false, 0);
    check(level < 0.06, "Tempo mode must duck without a trigger bus");
    engine.begin(settings, {0.8, 92, 1, true, true});
    for (int i = 0; i < 128; ++i)
        level = engine.gain(defaultCurve, false, 0);
    check(level > 0.99, "Tempo/PPQ seek did not reposition the envelope");

    settings.mode = Mode::midi;
    engine.begin(settings, {});
    check(engine.gain(defaultCurve, false, 0) > 0.99, "MIDI mode ducked before a note");
    static_cast<void>(engine.gain(defaultCurve, true, 0));
    for (int i = 0; i < 128; ++i)
        level = engine.gain(defaultCurve, false, 0);
    check(level < 0.06, "MIDI note did not trigger ducking");

    settings.mode = Mode::audio;
    engine.begin(settings, {});
    for (int i = 0; i < 128; ++i)
        level = engine.gain(defaultCurve, false, 0.01);
    check(level > 0.99, "Subthreshold audio triggered ducking");
    for (int i = 0; i < 128; ++i)
        level = engine.gain(defaultCurve, false, 0.5);
    check(level < 0.06, "Above-threshold audio did not trigger ducking");
}

} // namespace

int main()
{
    try { testEnvelope(); }
    catch (const std::exception& e) { std::cerr << e.what() << '\n'; return 1; }
}
