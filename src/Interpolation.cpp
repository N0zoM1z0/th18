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

    if (mode == kConstantVelocity) {
        initial += goal;
        value = initial;
    } else if (mode == kConstantAcceleration) {
        initial += tangentEnd;
        tangentEnd += goal;
        value = initial;
    } else if (mode == kHermite) {
        const float t = timer.fraction / (float)duration;
        value = (int)(t * t * (3.0f - 2.0f * t) * (float)goal
                    + (t - 1.0f) * (t - 1.0f) * (2.0f * t + 1.0f) * (float)initial
                    + (1.0f - t) * (1.0f - t) * t * (float)tangentStart
                    + (t - 1.0f) * t * t * (float)tangentEnd);
    } else {
        const float factor = InterpolationFactor(mode, timer.fraction, (float)duration);
        value = (int)(factor * (float)(goal - initial) + (float)initial);
    }
    return value;
}

} // namespace th18
