#pragma once

#include "dsp/Signal.h"
#include <array>

namespace vstifx::ducking {

constexpr std::size_t nodeCount = 8;
struct Node { double time{}, gain{1}, curvature{}; };
using Nodes = std::array<Node, nodeCount>;

enum class Mode { sync, free, midi, audio };

[[nodiscard]] inline Nodes ordered(Nodes nodes) noexcept
{
    for (std::size_t i = 2; i < nodes.size() - 1; ++i) {
        const auto next = nodes[i];
        auto position = i;
        while (position > 1 && next.time < nodes[position - 1].time) {
            nodes[position] = nodes[position - 1];
            --position;
        }
        nodes[position] = next;
    }
    constexpr double gap = 0.0001;
    for (std::size_t i = 1; i < nodes.size() - 1; ++i)
        nodes[i].time = std::clamp(nodes[i].time, nodes[i - 1].time + gap,
                                  1.0 - (nodes.size() - 1 - i) * gap);
    return nodes;
}

[[nodiscard]] inline double curveAt(const Nodes& nodes, double phase) noexcept
{
    if (phase <= 0)
        return nodes.front().gain;
    for (std::size_t i = 1; i < nodes.size(); ++i) {
        const auto& left = nodes[i - 1];
        const auto& right = nodes[i];
        if (phase <= right.time) {
            auto t = (phase - left.time) / (right.time - left.time);
            if (left.curvature > 0)
                t = std::pow(t, 1 + 3 * left.curvature);
            else if (left.curvature < 0)
                t = 1 - std::pow(1 - t, 1 - 3 * left.curvature);
            return std::lerp(left.gain, right.gain, t);
        }
    }
    return nodes.back().gain;
}

[[nodiscard]] inline double beatsFor(int value, int modifier, double beatsPerBar) noexcept
{
    constexpr std::array lengths{0.125, 0.25, 0.5, 1.0, 2.0};
    const auto normal = value < static_cast<int>(lengths.size()) ? lengths[static_cast<std::size_t>(value)]
        : beatsPerBar * static_cast<double>(1 << (value - static_cast<int>(lengths.size())));
    return normal * (modifier == 1 ? 2.0 / 3.0 : modifier == 2 ? 1.5 : 1.0);
}

struct Settings {
    Mode mode{};
    double seconds{0.5}, phase{}, depth{1}, wet{1}, attack{1}, release{4}, triggerThreshold{-24};
    bool bypass{};
};

struct Transport {
    double ppq{}, bpm{120}, beats{1};
    bool anchored{}, playing{};
};

class Engine {
public:
    void prepare(double rate, const Settings& initial) noexcept
    {
        sampleRate = rate;
        phase = 0;
        shot = 1;
        envelope = 1;
        audioHigh = false;
        attack = release = trigger = 0;
        blend.prepare(rate, 0.008, initial.bypass ? 0.0 : initial.wet);
        depth.prepare(rate, 0.008, initial.depth);
        settings = initial;
        begin(initial, {});
    }

    void begin(const Settings& next, Transport position) noexcept
    {
        if (next.attack != settings.attack || attack == 0)
            attack = coefficient(next.attack);
        if (next.release != settings.release || release == 0)
            release = coefficient(next.release);
        if (next.triggerThreshold != settings.triggerThreshold || trigger == 0)
            trigger = dsp::gainFromDb(next.triggerThreshold);
        if (next.mode != settings.mode)
            shot = 1;
        settings = next;
        blend.setTarget(next.bypass ? 0.0 : next.wet);
        depth.setTarget(next.depth);
        tempoStep = position.bpm / (60 * sampleRate * position.beats);
        freeStep = 1 / (sampleRate * settings.seconds);
        if (settings.mode == Mode::sync && position.anchored) {
            phase = fractional(position.ppq / position.beats);
            if (!position.playing)
                tempoStep = 0;
        }
    }

    [[nodiscard]] double gain(const Nodes& curve, bool midi, double audioTrigger) noexcept
    {
        bool fire = settings.mode == Mode::midi && midi;
        if (settings.mode == Mode::audio) {
            if (audioHigh && audioTrigger < trigger * 0.65)
                audioHigh = false;
            if (!audioHigh && audioTrigger >= trigger) {
                audioHigh = true;
                fire = true;
            }
        }
        double value{};
        if (settings.mode == Mode::sync || settings.mode == Mode::free) {
            value = curveAt(curve, fractional(phase + settings.phase));
            phase = fractional(phase + (settings.mode == Mode::sync ? tempoStep : freeStep));
        } else {
            if (fire)
                shot = 0;
            value = shot < 1 ? curveAt(curve, fractional(shot + settings.phase)) : 1.0;
            shot = std::min(1.0, shot + freeStep);
        }
        const auto target = std::lerp(1.0, value, depth.next());
        envelope = std::lerp(envelope, target, target < envelope ? attack : release);
        return std::lerp(1.0, envelope, blend.next());
    }

private:
    [[nodiscard]] static double fractional(double x) noexcept { return x - std::floor(x); }
    [[nodiscard]] double coefficient(double ms) const noexcept { return -std::expm1(-1000 / (ms * sampleRate)); }
    Settings settings;
    dsp::LinearSmoother<double> blend, depth;
    double sampleRate{48000}, phase{}, shot{1}, envelope{1}, attack{}, release{}, trigger{}, tempoStep{}, freeStep{};
    bool audioHigh{};
};

} // namespace vstifx::ducking
