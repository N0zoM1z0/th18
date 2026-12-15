#include "Interpolation.hpp"

namespace th18 {

// 0x0047CF40
int IntInterpolator::Step()
{
    if (duration > 0) {
        timer.TickInline();
        if (timer.current >= duration) {
            timer.Set(duration);
            duration = 0;
            return mode == kConstantVelocity || mode == kConstantAcceleration ? initial : goal;
        }
    } else if (duration == 0) {
        return mode == kConstantVelocity || mode == kConstantAcceleration ? initial : goal;
    }

    const int start = initial;
    if (mode == kConstantVelocity) {
        const int next = start + goal;
        initial = next;
        value = next;
        return next;
    }
    if (mode == kConstantAcceleration) {
        const int tangent = tangentEnd;
        tangentEnd = tangent + goal;
        const int next = start + tangent;
        initial = next;
        value = next;
        return next;
    }

    const int finish = goal;
    if (mode == kHermite) {
        const float t = timer.fraction / (float)duration;
        const float twice = t + t;
        const float back = t - 1.0f;
        const float ahead = 1.0f - t;
        const float goalWeight = (t * t) * (3.0f - twice);
        const float startWeight = (back * back) * (twice + 1.0f);
        const float startTangentWeight = (ahead * ahead) * t;
        const float endTangentWeight = (back * t) * t;
        const int next = (int)(goalWeight * (float)finish + startWeight * (float)start
                            + startTangentWeight * (float)tangentStart
                            + endTangentWeight * (float)tangentEnd);
        value = next;
        return next;
    }

    const float factor = InterpolationFactor(mode, timer.fraction, (float)duration);
    const int next = (int)(factor * (float)(finish - start) + (float)start);
    value = next;
    return next;
}

} // namespace th18
