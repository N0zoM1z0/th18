#include "StageMotion.hpp"

namespace th18 {

static inline void HermiteWeights(float t, float& a, float& b, float& c, float& d)
{
    a = (t - 1.0f) * (t - 1.0f) * (t + t + 1.0f);
    b = t * t * (3.0f - (t + t));
    c = (1.0f - t) * (1.0f - t) * t;
    d = (t - 1.0f) * t * t;
}

// 0x00439A10
Vec3* AxisVectorInterpolator::StepInto(Vec3* result)
{
    if (duration > 0) {
        timer.TickInline();
        if (timer.current >= duration) {
            timer.Set(duration);
            duration = 0;
        }
    }
    if (duration == 0) {
        *result = mode == kConstantVelocity || mode == kConstantAcceleration ? initial : goal;
        return result;
    }
    if (!(flags & 1)) {
        if (mode == kConstantVelocity) {
            initial += goal;
            value = initial;
        } else if (mode == kConstantAcceleration) {
            initial += tangentEnd;
            value = initial;
            tangentEnd += goal;
        } else if (mode == kHermite) {
            float a, b, c, d;
            HermiteWeights(timer.fraction / (float)duration, a,b,c,d);
            value.x = initial.x * a + goal.x * b + tangentStart.x * c + d * tangentEnd.x;
            value.y = goal.y * b + initial.y * a + tangentStart.y * c + tangentEnd.y * d;
            value.z = goal.z * b + initial.z * a + tangentStart.z * c + tangentEnd.z * d;
        } else {
            float factor = InterpolationFactor(mode, timer.fraction, (float)duration);
            value.x = (goal.x - initial.x) * factor + initial.x;
            value.y = (goal.y - initial.y) * factor + initial.y;
            value.z = (goal.z - initial.z) * factor + initial.z;
        }
    } else {
        // The vector components are consecutive floats in each field.
        for (int i = 0; i < 3; ++i) {
            float& start = (&initial.x)[i];
            float end = (&goal.x)[i];
            float& velocity = (&tangentEnd.x)[i];
            float next;
            if (axisModes[i] == kConstantVelocity) {
                start += end;
                next = start;
            } else if (axisModes[i] == kConstantAcceleration) {
                start += velocity;
                velocity += end;
                next = start;
            } else if (axisModes[i] == kHermite) {
                float a,b,c,d;
                HermiteWeights(timer.fraction / (float)duration,a,b,c,d);
                next = a * start + b * end + c * (&tangentStart.x)[i] + d * velocity;
            } else {
                float factor = InterpolationFactor(axisModes[i], timer.fraction, (float)duration);
                next = factor * (end - start) + start;
            }
            (&value.x)[i] = next;
        }
    }
    *result = value;
    return result;
}

// 0x00439900
void AxisVectorInterpolator::Stop()
{
    duration = 0;
}

} // namespace th18
