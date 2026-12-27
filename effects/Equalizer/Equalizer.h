#pragma once

#include "dsp/Biquad.h"

#include <array>

namespace vstifx::eq {

using dsp::BiquadCoefficients;
using dsp::FilterType;

constexpr std::size_t bandCount = 8;
constexpr std::size_t stripCount = bandCount + 2;
constexpr double defaultQ = 0.7071067811865476;
constexpr std::array<double, bandCount> initialFrequencies{60, 120, 250, 500, 1000, 2500, 6000, 12000};

enum class Route { stereo, left, right, mid, side };

struct Band {
    bool enabled{};
    FilterType type{FilterType::bell};
    Route route{Route::stereo};
    double frequency{1000}, db{}, q{defaultQ};
    std::size_t stages{1};

    bool operator==(const Band&) const = default;
};

struct Settings {
    std::array<Band, stripCount> strips{};
    double outputDb{};
    bool autoGain{}, bypass{};
};

struct Matrix {
    double left{}, right{}, cross{};

    [[nodiscard]] static Matrix project(Route route) noexcept
    {
        switch (route) {
            case Route::stereo: return {1, 1, 0};
            case Route::left:   return {1, 0, 0};
            case Route::right:  return {0, 1, 0};
            case Route::mid:    return {0.5, 0.5, 0.5};
            case Route::side:   return {0.5, 0.5, -0.5};
        }
        return {};
    }
};

[[nodiscard]] inline auto design(const Band& band, double rate) noexcept
{
    std::array<BiquadCoefficients, 4> coefficients{};
    for (std::size_t i = 0; i < band.stages; ++i) {
        auto q = band.q;
        if (band.type == FilterType::highPass || band.type == FilterType::lowPass) {
            const auto theta = std::numbers::pi * static_cast<double>(2 * i + 1)
                               / static_cast<double>(4 * band.stages);
            q = 0.5 / std::cos(theta);
        }
        coefficients[i] = BiquadCoefficients::design(band.type, rate, band.frequency, band.db, q);
    }
    return coefficients;
}

void forEachStrip(const Settings& settings, const auto& fn) noexcept
{
    fn(bandCount, settings.strips[bandCount]); // Low cut before the parametric section.
    for (std::size_t i = 0; i < bandCount; ++i)
        fn(i, settings.strips[i]);
    fn(bandCount + 1, settings.strips[bandCount + 1]);
}

using Transfer = std::array<std::complex<double>, 2>;

[[nodiscard]] inline Transfer transfer(const Settings& settings, double rate, double hz, Transfer input) noexcept
{
    forEachStrip(settings, [&](std::size_t, const Band& band) {
        if (!band.enabled)
            return;
        std::complex<double> delta{1.0, 0.0};
        const auto stages = design(band, rate);
        for (std::size_t i = 0; i < band.stages; ++i)
            delta *= stages[i].response(rate, hz);
        delta -= 1.0;
        const auto projection = Matrix::project(band.route);
        const auto [l, r] = input;
        input = {l + delta * (projection.left * l + projection.cross * r),
                 r + delta * (projection.cross * l + projection.right * r)};
    });
    return input;
}

class Engine {
public:
    void prepare(double rate, const Settings& initial) noexcept
    {
        sampleRate = rate;
        ramp = 1.0 - std::exp(-1.0 / (0.003 * sampleRate));
        states = {};
        compensation = 1.0;
        cooldown = 0;
        settingsChanged = true;
        update(initial, true);
        output.prepare(rate, 0.012, dsp::gainFromDb(initial.outputDb) * compensation);
        mix.prepare(rate, 0.008, initial.bypass ? 0.0 : 1.0);
    }

    void update(const Settings& next, bool immediate = false) noexcept
    {
        forEachStrip(next, [&](std::size_t i, const Band& band) {
            if (immediate || band != settings.strips[i]) {
                auto& strip = states[i];
                strip.target = design(band, sampleRate);
                const auto matrix = band.enabled ? Matrix::project(band.route) : Matrix{};
                strip.route = matrix;
                strip.remaining = static_cast<std::size_t>(0.025 * sampleRate);
                if (immediate) {
                    strip.current = strip.target;
                    strip.blend = matrix;
                    strip.remaining = 0;
                }
                settingsChanged = true;
            }
        });
        const auto outputChanged = settings.outputDb != next.outputDb || settings.autoGain != next.autoGain;
        settingsChanged |= settings.autoGain != next.autoGain;
        settings = next;
        mix.setTarget(settings.bypass ? 0.0 : 1.0);
        if (outputChanged)
            output.setTarget(dsp::gainFromDb(settings.outputDb) * (settings.autoGain ? compensation : 1.0));
    }

    [[nodiscard]] dsp::Stereo<double> process(dsp::Stereo<double> input, bool mono) noexcept
    {
        if (settings.autoGain && settingsChanged && cooldown == 0) {
            compensation = normalise(settings, sampleRate, states, mono);
            output.setTarget(dsp::gainFromDb(settings.outputDb) * compensation);
            cooldown = 1024;
            settingsChanged = false;
        }
        if (cooldown > 0)
            --cooldown;
        auto sample = input;
        forEachStrip(settings, [&](std::size_t i, const Band&) { states[i].process(sample, ramp, mono); });
        const auto gain = output.next();
        const auto wet = mix.next();
        return {std::lerp(input.first, sample.first * gain, wet),
                std::lerp(input.second, sample.second * gain, wet)};
    }

private:
    struct Strip {
        std::array<BiquadCoefficients, 4> current{}, target{};
        std::array<dsp::Biquad, 4> left{}, right{};
        Matrix blend{}, route{};
        std::size_t remaining{};

        void process(dsp::Stereo<double>& sample, double ramp, bool mono) noexcept
        {
            if (remaining > 0) {
                blend = {std::lerp(blend.left, route.left, ramp), std::lerp(blend.right, route.right, ramp),
                         std::lerp(blend.cross, route.cross, ramp)};
                for (std::size_t i = 0; i < current.size(); ++i)
                    current[i] = current[i].towards(target[i], ramp);
                if (--remaining == 0) {
                    blend = route;
                    current = target;
                }
            }
            if (blend.left == 0 && blend.right == 0 && blend.cross == 0) {
                if (!silent) {
                    left = {};
                    right = {};
                    silent = true;
                }
                return;
            }
            silent = false;
            auto filtered = sample;
            for (std::size_t i = 0; i < current.size(); ++i) {
                filtered.first = left[i].process(filtered.first, current[i]);
                if (!mono)
                    filtered.second = right[i].process(filtered.second, current[i]);
            }
            const auto dl = filtered.first - sample.first;
            if (mono) {
                sample.first += (blend.left + blend.cross) * dl;
                sample.second = sample.first;
                return;
            }
            const auto dr = filtered.second - sample.second;
            sample.first += blend.left * dl + blend.cross * dr;
            sample.second += blend.cross * dl + blend.right * dr;
        }

        bool silent{true};
    };

    static double normalise(const Settings& settings, double rate,
                            const std::array<Strip, stripCount>& strips, bool mono) noexcept
    {
        // Estimate average spectral power for a flat-per-octave input model.
        constexpr int bins = 16;
        double sum{};
        for (int bin = 0; bin < bins; ++bin) {
            const auto hz = 70.0 * std::pow(14000.0 / 70.0, (bin + 0.5) / bins);
            Transfer left{1.0, mono ? 1.0 : 0.0}, right{0.0, 1.0};
            forEachStrip(settings, [&](std::size_t i, const Band& band) {
                if (!band.enabled)
                    return;
                std::complex<double> delta{1.0};
                for (std::size_t stage = 0; stage < band.stages; ++stage)
                    delta *= strips[i].target[stage].response(rate, hz);
                delta -= 1.0;
                const auto p = strips[i].route;
                for (auto* pair : {&left, &right}) {
                    const auto [a, b] = *pair;
                    *pair = {a + delta * (p.left * a + p.cross * b), b + delta * (p.cross * a + p.right * b)};
                }
            });
            sum += mono ? std::norm(left[0]) : 0.5 * (std::norm(left[0]) + std::norm(left[1])
                                                      + std::norm(right[0]) + std::norm(right[1]));
        }
        return std::clamp(std::sqrt(bins / std::max(sum, 0.01)), 0.25, 4.0);
    }

    std::array<Strip, stripCount> states{};
    Settings settings{};
    dsp::LinearSmoother<double> output, mix;
    double sampleRate{48000}, ramp{}, compensation{1.0};
    int cooldown{};
    bool settingsChanged{true};
};

} // namespace vstifx::eq
