#pragma once

#include "Signal.h"

namespace vstifx::dsp {

class FractionalDelay {
public:
    void prepare(std::size_t maximum) { line.assign(maximum + 2, 0.0); write = 0; }
    void reset() noexcept { std::fill(line.begin(), line.end(), 0.0); write = 0; }

    void push(double value) noexcept
    {
        line[write] = value;
        if (++write == line.size())
            write = 0;
    }

    // Zero reads the most recent pushed sample.
    [[nodiscard]] double at(double delay) const noexcept
    {
        const auto d = std::clamp(delay, 0.0, static_cast<double>(line.size() - 2));
        const auto offset = static_cast<std::size_t>(d);
        const auto base = write + line.size() - 1 - offset;
        const auto newer = base < line.size() ? base : base - line.size();
        const auto older = newer == 0 ? line.size() - 1 : newer - 1;
        return std::lerp(line[newer], line[older], d - static_cast<double>(offset));
    }

private:
    std::vector<double> line;
    std::size_t write{};
};

} // namespace vstifx::dsp
