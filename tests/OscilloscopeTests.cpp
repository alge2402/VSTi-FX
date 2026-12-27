#include "Scope.h"

int main()
{
    using namespace vstifx::scope;
    Settings settings{2048, Trigger::normal, Channels::midSide, 0, 0, false, false};
    Capture detector;
    detector.reset(48000);
    detector.update(settings);
    for (int i = 0; i < 2048; ++i)
        if (detector.capture({-0.1f, 0.1f}))
            return 1;
    for (int i = 0; i < 2048; ++i) {
        const auto sample = i % 4 == 2 ? 0.75f : 0.25f;
        if (detector.capture({sample, -sample}) != (i == 2047))
            return 1;
    }
    const auto& trace = detector.get();
    if (!trace.triggered || trace.count != Trace::width || trace.buckets[0].lo.first != 0
        || trace.buckets[0].hi.second < 0.7f || trace.buckets[0].lo.second != 0.25f)
        return 1;
    settings.freeze = true;
    detector.update(settings);
    for (int i = 0; i < 4096; ++i)
        if (detector.capture({0.7f, 0.1f}))
            return 1;
}
