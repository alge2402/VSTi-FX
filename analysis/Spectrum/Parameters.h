#pragma once

#include "parameters/Parameters.h"

namespace vstifx::spectrum {

enum Index : std::size_t { size, channels, smoothing, hold, range, top };

inline const std::vector<ParameterSpec>& parameterSpecs()
{
    using enum Scale;
    static const std::vector<ParameterSpec> specs{
        {"fft_size", "FFT Size", "Transform length in samples", {}, 0, 4, 2, choice, {"512", "1024", "2048", "4096", "8192"}},
        {"channels", "Channels", "Display left/right, mid/side or mono sum", {}, 0, 2, 0, choice, {"Left / Right", "Mid / Side", "Mid"}},
        {"smoothing_ms", "Smoothing", "Average recent bin powers", "ms", 0, 1500, 140, linear, {}},
        {"peak_hold", "Peak Hold", "Hold spectral maxima before slow decay", {}, 0, 1, 1, toggle, {"Off", "On"}},
        {"range_db", "Display Range", "Vertical level span", "dB", 24, 132, 90, linear, {}},
        {"top_db", "Top of Display", "Highest plotted level", "dBFS", -30, 18, 3, linear, {}}
    };
    return specs;
}

} // namespace vstifx::spectrum
