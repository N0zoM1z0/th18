#include "Interpolation.hpp"

namespace th18 {

// 0x0041F640
float FloatInterpolator::Step()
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

    if (mode == kConstantVelocity) {
        initial += goal;
        value = initial;
    } else if (mode == kConstantAcceleration) {
        initial += tangentEnd;
        tangentEnd += goal;
        value = initial;
    } else if (mode == kHermite) {
        const float t = timer.fraction / (float)duration;
        value = initial * (t - 1.0f) * (t - 1.0f) * (2.0f * t + 1.0f)
              + t * t * (3.0f - 2.0f * t) * goal
              + (1.0f - t) * (1.0f - t) * t * tangentStart
              + (t - 1.0f) * t * t * tangentEnd;
    } else {
        const float start = initial;
        const float factor = InterpolationFactor(mode, timer.fraction, (float)duration);
        value = start + factor * (goal - start);
    }
    return value;
}

} // namespace th18
