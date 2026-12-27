#include "Shapers.h"

#include <array>
#include <iostream>

using namespace vstifx::saturation;

int main()
{
    constexpr std::array modes{Shape::tube, Shape::tape, Shape::transistor, Shape::soft, Shape::hard, Shape::cubic};
    std::array<double, 6> negative{};
    for (std::size_t i = 0; i < modes.size(); ++i) {
        const auto type = modes[i];
        if (std::abs(shape(type, 0)) > 1e-12 || !std::isfinite(shape(type, 1e12)) || !std::isfinite(shape(type, -1e12))) {
            std::cerr << "Unstable saturation curve\n";
            return 1;
        }
        negative[i] = shape(type, -2.0);
        for (std::size_t j = 0; j < i; ++j)
            if (std::abs(negative[i] - negative[j]) < 0.01) {
                std::cerr << "Two saturation curves have identical hard-drive readings\n";
                return 1;
            }
    }
    if (shape(Shape::hard, 2) != 1 || shape(Shape::hard, -2) != -1) {
        std::cerr << "Hard clip transfer incorrect\n";
        return 1;
    }
}
