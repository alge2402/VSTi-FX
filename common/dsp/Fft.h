#pragma once

#include "Signal.h"
#include <bit>
#include <complex>
#include <span>

namespace vstifx::dsp {

class Fft {
public:
    // Sizes are powers of two. Use the same prepared size for each transform.
    void prepare(std::size_t count)
    {
        size = count;
        const auto bits = std::bit_width(size) - 1;
        reversed.resize(size);
        for (std::size_t index = 0; index < size; ++index) {
            std::size_t reversedIndex{};
            for (std::size_t bit = 0; bit < bits; ++bit)
                reversedIndex = (reversedIndex << 1) | ((index >> bit) & 1);
            reversed[index] = reversedIndex;
        }
        roots.resize(size / 2);
        for (std::size_t i = 0; i < roots.size(); ++i)
            roots[i] = std::polar(1.0, -2 * std::numbers::pi * static_cast<double>(i) / static_cast<double>(size));
    }

    void transform(std::span<std::complex<double>> buffer, bool inverse = false) const noexcept
    {
        if (buffer.size() != size || size < 2)
            return;
        for (std::size_t i = 0; i < size; ++i)
            if (i < reversed[i])
                std::swap(buffer[i], buffer[reversed[i]]);
        for (std::size_t length = 2; length <= size; length *= 2) {
            const auto half = length / 2, stride = size / length;
            for (std::size_t offset = 0; offset < size; offset += length) {
                for (std::size_t k = 0; k < half; ++k) {
                    const auto root = inverse ? std::conj(roots[k * stride]) : roots[k * stride];
                    const auto odd = root * buffer[offset + k + half];
                    const auto even = buffer[offset + k];
                    buffer[offset + k] = even + odd;
                    buffer[offset + k + half] = even - odd;
                }
            }
        }
        if (inverse)
            for (auto& sample : buffer)
                sample /= static_cast<double>(size);
    }

private:
    std::size_t size{};
    std::vector<std::size_t> reversed;
    std::vector<std::complex<double>> roots;
};

inline double hann(std::size_t index, std::size_t size) noexcept
{
    return 0.5 - 0.5 * std::cos(2 * std::numbers::pi * static_cast<double>(index) / static_cast<double>(size));
}

} // namespace vstifx::dsp
