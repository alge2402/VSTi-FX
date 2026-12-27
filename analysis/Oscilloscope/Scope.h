#pragma once

#include "dsp/Signal.h"
#include <array>

namespace vstifx::scope {

enum class Trigger { free, autoSync, normal };
enum class Channels { overlay, stacked, midSide, left, right };

struct Settings {
    int samples{960};
    Trigger trigger{Trigger::autoSync};
    Channels channels{Channels::overlay};
    int source{};
    float level{};
    bool falling{}, freeze{};
};

struct Bucket { dsp::Stereo<float> lo, hi; };

struct Trace {
    static constexpr int width = 512;
    std::array<Bucket, width> buckets{};
    int count{}, sampleCount{};
    float rate{48000};
    Channels channels{};
    bool triggered{};
};

class Capture {
public:
    void reset(double sampleRate) noexcept
    {
        trace.rate = static_cast<float>(sampleRate);
        trace.count = cursor = wait = 0;
        last = 0;
    }

    void update(Settings next) noexcept
    {
        if (next.samples != controls.samples || next.trigger != controls.trigger || next.channels != controls.channels
            || next.source != controls.source || next.falling != controls.falling || next.freeze != controls.freeze)
            cursor = wait = 0;
        controls = next;
    }

    [[nodiscard]] bool capture(dsp::Stereo<float> frame) noexcept
    {
        if (controls.freeze)
            return false;
        const auto mid = (frame.first + frame.second) * 0.5f;
        const auto key = controls.source == 0 ? frame.first : controls.source == 1 ? frame.second : mid;
        const auto crossed = controls.falling ? last > controls.level && key <= controls.level
            : last < controls.level && key >= controls.level;
        last = key;
        if (cursor == 0) {
            if (!crossed && controls.trigger != Trigger::free) {
                if (controls.trigger == Trigger::normal)
                    return false;
                if (++wait < controls.samples)
                    return false;
            }
            trace.triggered = crossed && controls.trigger != Trigger::free;
            trace.channels = controls.channels;
            trace.sampleCount = controls.samples;
            trace.count = std::min(Trace::width, controls.samples);
        }
        const auto value = controls.channels == Channels::midSide ? dsp::Stereo<float>{mid, (frame.first - frame.second) * 0.5f} : frame;
        const auto bucketAt = [&](int sample) { return sample * trace.count / trace.sampleCount; };
        const auto index = bucketAt(cursor);
        auto& bucket = trace.buckets[static_cast<std::size_t>(index)];
        if (cursor == 0 || bucketAt(cursor - 1) != index) {
            bucket = {value, value};
        } else {
            bucket.lo.first = std::min(bucket.lo.first, value.first);
            bucket.lo.second = std::min(bucket.lo.second, value.second);
            bucket.hi.first = std::max(bucket.hi.first, value.first);
            bucket.hi.second = std::max(bucket.hi.second, value.second);
        }
        if (++cursor == controls.samples) {
            cursor = wait = 0;
            return true;
        }
        return false;
    }

    [[nodiscard]] const Trace& get() const noexcept { return trace; }

private:
    Settings controls;
    Trace trace;
    int cursor{}, wait{};
    float last{};
};

} // namespace vstifx::scope
