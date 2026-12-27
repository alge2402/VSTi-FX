#include "dsp/Signal.h"
#include "dsp/Biquad.h"
#include "utilities/SpscQueue.h"

#include <cmath>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <thread>

namespace {

void check(bool condition, const char* message)
{
    if (!condition)
        throw std::runtime_error(message);
}

void testSignal()
{
    using namespace vstifx::dsp;
    check(finiteSample(std::numeric_limits<float>::infinity()) == 0, "Inf guard");
    check(finiteSample(std::numeric_limits<double>::quiet_NaN()) == 0, "NaN guard");
    check(finiteSample(std::numeric_limits<double>::denorm_min()) == 0, "Denormal guard");
    check(finiteSample(-0.2) == -0.2, "Finite input must pass");
    check(std::abs(gainFromDb(6.020599913279624) - 2.0) < 1e-12, "dB conversion");
    const auto stereo = Stereo<double>{0.2, -0.4}.sumAndDifference().sumAndDifference();
    check(std::abs(stereo.first - 0.2) < 1e-12 && std::abs(stereo.second + 0.4) < 1e-12, "M/S round trip");

    LinearSmoother<double> smoother;
    smoother.prepare(48000, 4.0 / 48000.0, 0.0);
    smoother.setTarget(1.0);
    check(smoother.next() == 0.25, "Ramp first step");
    smoother.setTarget(1.0);
    check(smoother.next() == 0.5 && smoother.next() == 0.75, "Unchanged target must not restart ramp");
    check(smoother.next() == 1.0 && smoother.next() == 1.0, "Ramp reaches exact target");

    DelayLine<float> delay;
    delay.prepare(8);
    for (int i = 0; i < 32; ++i)
        check(delay.process(i == 0 ? 1.0f : 0.0f, 8) == (i == 8 ? 1.0f : 0.0f), "Impulse delay and wraparound");
    check(delay.process(0.5f, 0) == 0.5f, "Zero delay");
    delay.reset();
    check(delay.process(0.0f, 1) == 0, "Cleared delay history");
}

void testQueue()
{
    vstifx::SpscQueue<int, 7> queue;
    for (int i = 0; i < 7; ++i)
        check(queue.push(i), "Advertised queue capacity");
    check(!queue.push(7), "Full queue must reject a new item");
    int item{};
    for (int i = 0; i < 7; ++i)
        check(queue.pop(item) && item == i, "Queue FIFO order");
    check(!queue.pop(item), "Queue must be empty after draining");

    constexpr int count = 50000;
    std::jthread producer([&] {
        for (int i = 0; i < count; ++i)
            while (!queue.push(i))
                std::this_thread::yield();
    });
    bool ordered = true;
    for (int i = 0; i < count; ++i) {
        while (!queue.pop(item))
            std::this_thread::yield();
        ordered &= item == i;
    }
    check(ordered, "Concurrent FIFO order");
}

void testBiquad()
{
    using namespace vstifx::dsp;
    constexpr double rate = 48000, centre = 1200, q = 0.7071067811865476;
    const auto bell = BiquadCoefficients::design(FilterType::bell, rate, centre, 12, q);
    check(std::abs(std::abs(bell.response(rate, centre)) - gainFromDb(12.0)) < 1e-10,
          "Bell centre frequency gain");
    const auto notch = BiquadCoefficients::design(FilterType::notch, rate, centre, 0, q);
    check(std::abs(notch.response(rate, centre)) < 1e-10, "Notch rejection");
    const auto lowShelf = BiquadCoefficients::design(FilterType::lowShelf, rate, centre, 6, q);
    check(std::abs(std::abs(lowShelf.response(rate, 0)) - gainFromDb(6.0)) < 1e-10, "Low shelf DC gain");
    const auto highShelf = BiquadCoefficients::design(FilterType::highShelf, rate, centre, -6, q);
    check(std::abs(std::abs(highShelf.response(rate, rate / 2)) - gainFromDb(-6.0)) < 1e-10,
          "High shelf Nyquist gain");
    Biquad f;
    double measured{}, reference{};
    for (int i = 0; i < 4800; ++i) {
        const auto input = std::sin(2 * std::numbers::pi * centre * i / rate);
        const auto output = f.process(input, bell);
        if (i >= 2400) {
            measured += output * output;
            reference += input * input;
        }
    }
    check(std::abs(10 * std::log10(measured / reference) - 12) < 1e-9, "Biquad implementation gain");
}

} // namespace

int main()
{
    try {
        testSignal();
        testBiquad();
        testQueue();
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
