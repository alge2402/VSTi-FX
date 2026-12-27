#pragma once

#include "dsp/Fft.h"
#include <array>

namespace vstifx::pitch {

class Shifter {
public:
    void prepare(double rate, std::size_t frameSize, std::size_t overlap, std::size_t fixedLatency)
    {
        size = frameSize;
        hop = size / overlap;
        latency = fixedLatency;
        envelopeWidth = std::clamp(static_cast<std::size_t>(std::llround(230 * static_cast<double>(size) / rate)),
                                   std::size_t(3), size / 8);
        fft.prepare(size);
        work.resize(size);
        window.resize(size);
        envelope.resize(bins());
        magnitudes.resize(bins());
        prefix.resize(bins() + 1);
        target.resize(bins());
        for (std::size_t i = 0; i < size; ++i)
            window[i] = std::sqrt(dsp::hann(i, size));
        normalizer = 2.0 / static_cast<double>(overlap);
        for (auto& channel : channels) {
            channel.input.resize(size);
            channel.output.resize(latency + size + 1);
            channel.phase.resize(bins());
        }
        reset();
    }

    void reset() noexcept
    {
        for (auto& channel : channels) {
            std::fill(channel.input.begin(), channel.input.end(), 0.0);
            std::fill(channel.output.begin(), channel.output.end(), 0.0);
            std::fill(channel.phase.begin(), channel.phase.end(), Phase{});
        }
        inputCursor = outputCursor = count = 0;
        first = true;
    }

    [[nodiscard]] dsp::Stereo<double> process(dsp::Stereo<double> input, double ratio, double formants) noexcept
    {
        channels[0].input[inputCursor] = input.first;
        channels[1].input[inputCursor] = input.second;
        auto output = dsp::Stereo<double>{channels[0].output[outputCursor], channels[1].output[outputCursor]};
        channels[0].output[outputCursor] = channels[1].output[outputCursor] = 0;
        inputCursor = (inputCursor + 1) & (size - 1);
        const auto capacity = channels[0].output.size();
        if (++outputCursor == capacity)
            outputCursor = 0;
        if (++count == hop) {
            count = 0;
            for (auto& channel : channels)
                transform(channel, ratio, formants);
            first = false;
        }
        return output;
    }

private:
    struct Phase { double input{}, output{}; bool active{}; };
    struct Target { double magnitude{}, frequency{}, initialPhase{}, strongest{}; };
    struct Channel {
        std::vector<double> input, output;
        std::vector<Phase> phase;
    };

    [[nodiscard]] std::size_t bins() const noexcept { return size / 2 + 1; }

    void findEnvelope() noexcept
    {
        prefix[0] = 0;
        for (std::size_t bin = 0; bin < bins(); ++bin)
            prefix[bin + 1] = prefix[bin] + std::log(std::max(1e-10, magnitudes[bin]));
        for (std::size_t bin = 0; bin < bins(); ++bin) {
            const auto begin = bin > envelopeWidth ? bin - envelopeWidth : 0;
            const auto end = std::min(bins(), bin + envelopeWidth + 1);
            envelope[bin] = (prefix[end] - prefix[begin]) / static_cast<double>(end - begin);
        }
    }

    void remap(Channel& channel, double ratio, double formants) noexcept
    {
        constexpr auto fullTurn = 2 * std::numbers::pi;
        const auto hopPhase = fullTurn * static_cast<double>(hop) / static_cast<double>(size);
        const auto preserve = formants > 0 && std::abs(1 - ratio) > 0.001;
        if (preserve) {
            for (std::size_t bin = 0; bin < bins(); ++bin)
                magnitudes[bin] = std::abs(work[bin]);
            findEnvelope();
        }
        std::fill(target.begin(), target.end(), Target{});
        for (std::size_t source = 0; source < bins(); ++source) {
            auto& history = channel.phase[source];
            const auto inputPhase = std::arg(work[source]);
            const auto expected = hopPhase * static_cast<double>(source);
            const auto offset = first ? 0.0 : std::remainder(inputPhase - history.input - expected, fullTurn);
            history.input = inputPhase;
            const auto mapped = static_cast<std::size_t>(std::llround(static_cast<double>(source) * ratio));
            if (mapped >= bins())
                continue;
            auto magnitude = preserve ? magnitudes[source] : std::abs(work[source]);
            if (preserve) {
                constexpr double maxim = 1.38;
                const auto shape = std::clamp(envelope[mapped] - envelope[source], -maxim, maxim);
                magnitude *= std::exp(shape * formants);
            }
            auto& bin = target[mapped];
            bin.magnitude += magnitude;
            if (magnitude > bin.strongest) {
                bin.strongest = magnitude;
                bin.frequency = (expected + offset) * ratio;
                bin.initialPhase = inputPhase;
            }
        }
        for (std::size_t bin = 0; bin < bins(); ++bin) {
            auto& state = channel.phase[bin];
            const auto& data = target[bin];
            const auto active = data.magnitude >= 1e-10;
            state.output = state.active && active ? std::remainder(state.output + data.frequency, fullTurn) : data.initialPhase;
            state.active = active;
            work[bin] = std::polar(data.magnitude, state.output);
        }
        work[0] = work[0].real();
        work[size / 2] = work[size / 2].real();
        for (std::size_t bin = 1; bin < size / 2; ++bin)
            work[size - bin] = std::conj(work[bin]);
    }

    void transform(Channel& channel, double ratio, double formants) noexcept
    {
        for (std::size_t i = 0; i < size; ++i)
            work[i] = channel.input[(inputCursor + i) & (size - 1)] * window[i];
        fft.transform(work);
        remap(channel, ratio, formants);
        fft.transform(work, true);
        auto output = outputCursor + latency - size;
        const auto capacity = channel.output.size();
        if (output >= capacity)
            output -= capacity;
        for (std::size_t i = 0; i < size; ++i) {
            channel.output[output] += work[i].real() * window[i] * normalizer;
            if (++output == capacity)
                output = 0;
        }
    }

    dsp::Fft fft;
    std::array<Channel, 2> channels;
    std::vector<std::complex<double>> work;
    std::vector<double> window, envelope, magnitudes, prefix;
    std::vector<Target> target;
    std::size_t size{}, hop{}, latency{}, envelopeWidth{}, inputCursor{}, outputCursor{}, count{};
    double normalizer{};
    bool first{true};
};

} // namespace vstifx::pitch
