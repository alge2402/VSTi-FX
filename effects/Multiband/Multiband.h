#pragma once

#include "dsp/LinkwitzRiley.h"

namespace vstifx::multiband {

constexpr std::size_t maximumBands = 5;

struct BandSettings {
    double threshold{-18}, ratio{1}, attack{15}, release{110}, makeup{}, expansion{1};
    bool solo{}, mute{};
    bool operator==(const BandSettings&) const = default;
};

struct Settings {
    std::array<BandSettings, maximumBands> bands{};
    std::array<double, maximumBands - 1> crossover{120, 420, 1900, 6200};
    std::size_t count{3};
    double link{1};
    bool external{}, bypass{};
    bool operator==(const Settings&) const = default;
};

class Crossover {
public:
    using Coefficients = std::array<dsp::LinkwitzRiley::Coefficients, maximumBands - 1>;
    using Bands = std::array<double, maximumBands>;

    void reset() noexcept { split = {}; align = {}; }

    [[nodiscard]] Bands process(double input, const Coefficients& coefficients, std::size_t count) noexcept
    {
        Bands result{};
        for (std::size_t cut = 0; cut + 1 < count; ++cut) {
            const auto& c = coefficients[cut];
            for (std::size_t band = 0; band < cut; ++band)
                result[band] = align[band][cut].process(result[band], c.alignment);
            const auto pair = split[cut].process(input, c);
            result[cut] = pair[0];
            input = pair[1];
        }
        result[count - 1] = input;
        return result;
    }

private:
    std::array<dsp::LinkwitzRiley, maximumBands - 1> split;
    std::array<std::array<dsp::Biquad, maximumBands - 1>, maximumBands - 2> align;
};

class Engine {
public:
    using Stereo = dsp::Stereo<double>;

    void prepare(double rate, const Settings& initial) noexcept
    {
        sampleRate = rate;
        activeBands = initial.count;
        for (auto& f : main)
            f.reset();
        for (auto& f : side)
            f.reset();
        for (std::size_t i = 0; i < bands.size(); ++i) {
            auto& band = bands[i];
            band.reduction = {};
            band.makeup.prepare(rate, 0.015, dsp::gainFromDb(initial.bands[i].makeup));
            band.audible.prepare(rate, 0.01, bandLevel(initial, i));
        }
        crossfade.prepare(rate, 0.012, initial.bypass ? 0.0 : 1.0);
        link.prepare(rate, 0.015, initial.link);
        external.prepare(rate, 0.015, initial.external ? 1.0 : 0.0);
        update(initial, true);
        current = target;
        filterFade = 0;
        readings = {};
    }

    void update(const Settings& settings, bool force = false) noexcept
    {
        if (!force && settings == configured)
            return;
        if (force || settings.crossover != configured.crossover) {
            double previous = 30;
            for (std::size_t i = 0; i < target.size(); ++i) {
                const auto max = 0.45 * sampleRate / std::pow(1.1, static_cast<double>(target.size() - i - 1));
                const auto cutoff = std::clamp(settings.crossover[i], previous, max);
                target[i] = dsp::LinkwitzRiley::Coefficients::design(sampleRate, cutoff);
                previous = cutoff * 1.1;
            }
            filterFade = static_cast<std::size_t>(0.018 * sampleRate);
        }
        for (std::size_t i = 0; i < bands.size(); ++i) {
            auto& band = bands[i];
            const auto& control = settings.bands[i];
            if (force || control != configured.bands[i]) {
                band.attack = coefficient(control.attack);
                band.release = coefficient(control.release);
                band.makeup.setTarget(dsp::gainFromDb(control.makeup));
            }
            band.audible.setTarget(bandLevel(settings, i));
        }
        external.setTarget(settings.external ? 1.0 : 0.0);
        link.setTarget(settings.link);
        crossfade.setTarget(settings.bypass || settings.count != activeBands ? 0.0 : 1.0);
        configured = settings;
    }

    [[nodiscard]] Stereo process(Stereo input, Stereo trigger) noexcept
    {
        const auto mix = crossfade.next();
        if (mix == 0.0 && activeBands != configured.count) {
            activeBands = configured.count;
            for (auto* split : {&main, &side})
                for (auto& channel : *split)
                    channel.reset();
            for (auto& band : bands)
                band.reduction = {};
            readings = {};
            crossfade.setTarget(configured.bypass ? 0.0 : 1.0);
        }
        if (filterFade > 0) {
            for (std::size_t i = 0; i < current.size(); ++i)
                current[i] = current[i].towards(target[i], 1.0 / static_cast<double>(filterFade));
            --filterFade;
        }
        const auto useExternal = external.next(), stereoLink = link.next();
        const auto left = main[0].process(input.first, current, activeBands);
        const auto right = main[1].process(input.second, current, activeBands);
        const auto keyLeft = side[0].process(std::lerp(input.first, trigger.first, useExternal), current, activeBands);
        const auto keyRight = side[1].process(std::lerp(input.second, trigger.second, useExternal), current, activeBands);
        Stereo signal;
        for (std::size_t i = 0; i < activeBands; ++i) {
            auto& band = bands[i];
            const auto& controls = configured.bands[i];
            const auto max = std::max(std::abs(keyLeft[i]), std::abs(keyRight[i]));
            const auto gain = [&](double value, std::size_t channel) {
                const auto level = 20 * std::log10(std::max(1e-12, std::lerp(std::abs(value), max, stereoLink)));
                const auto over = level - controls.threshold;
                const auto reduction = std::clamp(over >= 0 ? over * (1 - 1 / controls.ratio)
                    : -over * (controls.expansion - 1), 0.0, 60.0);
                auto& smooth = band.reduction[channel];
                smooth = std::lerp(smooth, reduction, reduction > smooth ? band.attack : band.release);
                return dsp::gainFromDb(-smooth);
            };
            const auto makeup = band.makeup.next() * band.audible.next();
            signal.first += left[i] * gain(keyLeft[i], 0) * makeup;
            signal.second += right[i] * gain(keyRight[i], 1) * makeup;
            readings[i] = std::max(band.reduction[0], band.reduction[1]);
        }
        return {std::lerp(input.first, signal.first, mix), std::lerp(input.second, signal.second, mix)};
    }

    std::array<double, maximumBands> readings{};

private:
    struct Band {
        dsp::LinearSmoother<double> makeup, audible;
        std::array<double, 2> reduction{};
        double attack{}, release{};
    };

    [[nodiscard]] static double bandLevel(const Settings& settings, std::size_t index) noexcept
    {
        const auto solo = std::any_of(settings.bands.begin(), settings.bands.begin() + settings.count,
                                      [](const auto& band) { return band.solo && !band.mute; });
        const auto& band = settings.bands[index];
        return band.mute || (solo && !band.solo) ? 0.0 : 1.0;
    }

    [[nodiscard]] double coefficient(double ms) const noexcept { return -std::expm1(-1000 / (ms * sampleRate)); }
    Settings configured;
    std::array<Band, maximumBands> bands;
    std::array<Crossover, 2> main, side;
    Crossover::Coefficients current, target;
    dsp::LinearSmoother<double> crossfade, external, link;
    std::size_t activeBands{3}, filterFade{};
    double sampleRate{48000};
};

} // namespace vstifx::multiband
