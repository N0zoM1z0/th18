#include "Interpolation.hpp"

namespace th18 {

// 0x004396A0
void Vec2Interpolator::StepInto(Vec2* result)
{
    if (duration > 0) {
        timer.TickInline();
        if (timer.current >= duration) {
            timer.Set(duration);
            duration = 0;
            if (mode == kConstantVelocity || mode == kConstantAcceleration) {
                *result = initial;
            } else {
                *result = goal;
            }
            return;
        }
    } else if (duration == 0) {
        if (mode == kConstantVelocity || mode == kConstantAcceleration) {
            *result = initial;
        } else {
            *result = goal;
        }
        return;
    }

    Vec2 next;
    if (mode == kConstantVelocity) {
        next = Vec2(goal.x + initial.x, goal.y + initial.y);
        initial = next;
    } else if (mode == kConstantAcceleration) {
        const float tangentX = tangentEnd.x;
        next.x = tangentX + initial.x;
        next.y = tangentEnd.y + initial.y;
        initial.x = next.x;
        initial.y = next.y;
        const float tangentY = tangentEnd.y;
        tangentEnd.x = tangentX + goal.x;
        tangentEnd.y = tangentY + goal.y;
    } else if (mode == kHermite) {
        float t = timer.fraction / (float)duration;
        float a = (t - 1.0f) * (t - 1.0f) * (t + t + 1.0f);
        float b = t * t * (3.0f - (t + t));
        float c = (1.0f - t) * (1.0f - t) * t;
        float d = (t - 1.0f) * t * t;
        next.x = goal.x * b + initial.x * a + c * tangentStart.x + tangentEnd.x * d;
        next.y = goal.y * b + initial.y * a + tangentStart.y * c + tangentEnd.y * d;
    } else {
        float factor = InterpolationFactor(mode, timer.fraction, (float)duration);
        next = Vec2((goal.x - initial.x) * factor + initial.x,
                    (goal.y - initial.y) * factor + initial.y);
    }
    value = next;
    *result = value;
}

} // namespace th18
