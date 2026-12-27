#pragma once

#include "parameters/Parameters.h"

namespace vstifx::meter {

[[nodiscard]] inline const std::vector<ParameterSpec>& parameterSpecs()
{
    static const std::vector<ParameterSpec> specs{
        {"reset", "Reset", "Reset measurement on the rising edge", {}, 0, 1, 0, Scale::toggle, {"Off", "On"}},
        {"bypass", "Bypass", "Pass through audio and pause measurement", {}, 0, 1, 0, Scale::toggle, {"Off", "On"}}
    };
    return specs;
}

} // namespace vstifx::meter
