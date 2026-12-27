#pragma once

#include "dsp/Metering.h"
#include <cstdint>
#include <utility>

namespace vstifx::meter {

struct Readings {
    double samplePeak{}, truePeak{}, rms{}, momentary{-120}, shortTerm{-120}, integrated{-120}, lra{}, correlation{};
    std::uint64_t clipped{};
};

class EnergyHistogram {
public:
    void reset() noexcept { entries = {}; }

    void add(double power) noexcept
    {
        const auto level = dsp::loudnessDb(power);
        if (level < -70)
            return;
        auto& bin = entries[index(level)];
        ++bin.count;
        bin.power += power;
    }

    [[nodiscard]] double integrated() const noexcept
    {
        const auto all = total(0);
        if (all.count == 0)
            return -120;
        const auto relative = dsp::loudnessDb(all.power / static_cast<double>(all.count)) - 10;
        const auto gated = total(index(relative));
        return gated.count > 0 ? dsp::loudnessDb(gated.power / static_cast<double>(gated.count)) : -120;
    }

    [[nodiscard]] double range() const noexcept
    {
        const auto all = total(0);
        if (all.count == 0)
            return 0;
        const auto threshold = index(dsp::loudnessDb(all.power / static_cast<double>(all.count)) - 20);
        const auto gated = total(threshold);
        if (gated.count < 2)
            return 0;
        return percentile(threshold, gated.count, 0.95) - percentile(threshold, gated.count, 0.10);
    }

private:
    static constexpr int bins = 1101;
    struct Bin { std::uint64_t count{}; double power{}; };

    [[nodiscard]] static std::size_t index(double level) noexcept
    {
        return static_cast<std::size_t>(std::llround(std::clamp(level + 70, 0.0, 110.0) * 10));
    }

    [[nodiscard]] Bin total(std::size_t first) const noexcept
    {
        Bin sum;
        for (auto i = first; i < entries.size(); ++i) {
            sum.count += entries[i].count;
            sum.power += entries[i].power;
        }
        return sum;
    }

    [[nodiscard]] double percentile(std::size_t first, std::uint64_t count, double fraction) const noexcept
    {
        const auto rank = static_cast<std::uint64_t>(std::ceil(static_cast<double>(count) * fraction));
        std::uint64_t cumulative{};
        for (auto i = first; i < entries.size(); ++i) {
            cumulative += entries[i].count;
            if (cumulative >= rank)
                return static_cast<double>(i) * 0.1 - 70;
        }
        return 40;
    }

    std::array<Bin, bins> entries{};
};

class Engine {
public:
    void prepare(double rate)
    {
        step = static_cast<std::size_t>(std::llround(rate * 0.1));
        for (auto& f : weighting)
            f.prepare(rate);
        for (auto* filter : {&momentary, &leftPower, &rightPower, &crossPower})
            filter->prepare(step * 4);
        shortTerm.prepare(step * 30);
        reset();
    }

    void reset() noexcept
    {
        for (auto& f : weighting)
            f.reset();
        for (auto& p : truePeakDetector)
            p.reset();
        for (auto* w : {&momentary, &shortTerm, &leftPower, &rightPower, &crossPower})
            w->reset();
        programme.reset();
        distribution.reset();
        elapsed = 0;
        values = {};
        published = true;
    }

    void process(dsp::Stereo<double> audio, bool mono) noexcept
    {
        const auto peak = std::max(std::abs(audio.first), std::abs(audio.second));
        values.samplePeak = std::max(values.samplePeak, peak);
        if (peak >= 1.0)
            ++values.clipped;
        const auto first = weighting[0].process(audio.first);
        const auto second = mono ? 0.0 : weighting[1].process(audio.second);
        const auto power = first * first + second * second;
        momentary.push(power);
        shortTerm.push(power);
        leftPower.push(audio.first * audio.first);
        rightPower.push(audio.second * audio.second);
        crossPower.push(audio.first * audio.second);
        const auto l = truePeakDetector[0].process(audio.first);
        const auto r = mono ? 0.0 : truePeakDetector[1].process(audio.second);
        values.truePeak = std::max({values.truePeak, l, r});

        ++elapsed;
        if (elapsed % step != 0)
            return;
        const auto m = momentary.mean();
        const auto s = shortTerm.mean();
        if (elapsed >= step * 4) {
            programme.add(m);
            values.momentary = dsp::loudnessDb(m);
            values.integrated = programme.integrated();
        }
        if (elapsed >= step * 30) {
            values.shortTerm = dsp::loudnessDb(s);
            distribution.add(s);
            values.lra = distribution.range();
        }
        values.rms = std::sqrt(mono ? leftPower.mean() : 0.5 * (leftPower.mean() + rightPower.mean()));
        const auto denom = std::sqrt(leftPower.mean() * rightPower.mean());
        values.correlation = denom > 1e-12 ? std::clamp(crossPower.average() / denom, -1.0, 1.0) : 0.0;
        published = true;
    }

    [[nodiscard]] Readings readings() const noexcept { return values; }
    [[nodiscard]] bool hasUpdate() noexcept { return std::exchange(published, false); }

private:
    std::array<dsp::LoudnessWeighting, 2> weighting;
    std::array<dsp::TruePeak, 2> truePeakDetector;
    dsp::PowerWindow momentary, shortTerm, leftPower, rightPower, crossPower;
    EnergyHistogram programme, distribution;
    Readings values;
    std::size_t step{4800};
    std::uint64_t elapsed{};
    bool published{};
};

} // namespace vstifx::meter
