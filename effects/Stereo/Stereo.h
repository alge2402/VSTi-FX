#pragma once

#include "dsp/LinkwitzRiley.h"

namespace vstifx::stereo {

struct Settings {
    double width{1}, balance{}, mid{}, side{}, bassFrequency{125};
    int audition{};
    bool bassMono{}, swap{}, invertLeft{}, invertRight{}, bypass{};
    bool operator==(const Settings&) const = default;
};

class Engine {
public:
    using Stereo = dsp::Stereo<double>;

    void prepare(double rate, const Settings& initial) noexcept
    {
        sampleRate = rate;
        filters = {};
        leftPower = rightPower = product = 0;
        coefficient = -std::expm1(-1.0 / (0.32 * sampleRate));
        width.prepare(rate, 0.015, initial.width);
        midGain.prepare(rate, 0.015, dsp::gainFromDb(initial.mid));
        sideGain.prepare(rate, 0.015, dsp::gainFromDb(initial.side));
        lowMono.prepare(rate, 0.02, initial.bassMono ? 1.0 : 0.0);
        balance.prepare(rate, 0.015, initial.balance);
        swap.prepare(rate, 0.015, initial.swap ? 1.0 : 0.0);
        flipL.prepare(rate, 0.015, initial.invertLeft ? -1.0 : 1.0);
        flipR.prepare(rate, 0.015, initial.invertRight ? -1.0 : 1.0);
        hearMid.prepare(rate, 0.015, initial.audition == 2 ? 0.0 : 1.0);
        hearSide.prepare(rate, 0.015, initial.audition == 1 ? 0.0 : 1.0);
        wet.prepare(rate, 0.009, initial.bypass ? 0.0 : 1.0);
        update(initial, true);
        current = target;
        remaining = 0;
    }

    void update(const Settings& next, bool force = false) noexcept
    {
        if (!force && settings == next)
            return;
        if (force || next.bassFrequency != settings.bassFrequency) {
            target = dsp::LinkwitzRiley::Coefficients::design(sampleRate, next.bassFrequency);
            remaining = static_cast<std::size_t>(0.016 * sampleRate);
        }
        width.setTarget(next.width);
        midGain.setTarget(dsp::gainFromDb(next.mid));
        sideGain.setTarget(dsp::gainFromDb(next.side));
        lowMono.setTarget(next.bassMono ? 1.0 : 0.0);
        balance.setTarget(next.balance);
        swap.setTarget(next.swap ? 1.0 : 0.0);
        flipL.setTarget(next.invertLeft ? -1.0 : 1.0);
        flipR.setTarget(next.invertRight ? -1.0 : 1.0);
        hearMid.setTarget(next.audition == 2 ? 0.0 : 1.0);
        hearSide.setTarget(next.audition == 1 ? 0.0 : 1.0);
        wet.setTarget(next.bypass ? 0.0 : 1.0);
        settings = next;
    }

    [[nodiscard]] Stereo process(Stereo input) noexcept
    {
        if (remaining > 0) {
            current = current.towards(target, 1.0 / static_cast<double>(remaining));
            --remaining;
        }
        const auto swapAmount = swap.next();
        const Stereo swapped{std::lerp(input.first, input.second, swapAmount) * flipL.next(),
            std::lerp(input.second, input.first, swapAmount) * flipR.next()};
        const auto components = swapped.sumAndDifference();
        const auto blend = lowMono.next();
        const auto mid = std::lerp(components.first, filters.mid.process(components.first, current.alignment), blend) * midGain.next() * hearMid.next();
        const auto high = filters.side.process(components.second, current)[1];
        const auto side = std::lerp(components.second, high, blend) * width.next() * sideGain.next() * hearSide.next();
        const auto processed = Stereo{mid, side}.sumAndDifference();
        const auto pan = balance.next(), mix = wet.next();
        const Stereo output{std::lerp(input.first, processed.first * (1 - std::max(0.0, pan)), mix),
                            std::lerp(input.second, processed.second * (1 + std::min(0.0, pan)), mix)};
        leftPower = dsp::finiteSample(std::lerp(leftPower, output.first * output.first, coefficient));
        rightPower = dsp::finiteSample(std::lerp(rightPower, output.second * output.second, coefficient));
        product = dsp::finiteSample(std::lerp(product, output.first * output.second, coefficient));
        return output;
    }

    [[nodiscard]] double correlation() const noexcept
    {
        const auto denom = std::sqrt(leftPower * rightPower);
        return denom > 1e-12 ? std::clamp(product / denom, -1.0, 1.0) : 0.0;
    }

private:
    struct Filters { dsp::Biquad mid; dsp::LinkwitzRiley side; };
    Filters filters;
    Settings settings;
    dsp::LinkwitzRiley::Coefficients current, target;
    dsp::LinearSmoother<double> width, midGain, sideGain, lowMono, balance, swap, flipL, flipR, hearMid, hearSide, wet;
    double sampleRate{48000}, leftPower{}, rightPower{}, product{}, coefficient{};
    std::size_t remaining{};
};

} // namespace vstifx::stereo
