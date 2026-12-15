#include "Interpolation.hpp"

namespace th18 {

// 0x0041F5D0
void FloatInterpolator::Reset()
{
    timer.Reset();
}

// 0x0041F600
void FloatInterpolator::SetDuration(int frames)
{
    duration = frames;
}

// 0x0041F610
void FloatInterpolator::SetGoal(const float& next)
{
    goal = next;
}

// 0x0041F620
void FloatInterpolator::SetInitial(const float& start)
{
    initial = start;
}

// 0x0041F630
void FloatInterpolator::SetMode(int interpolationMode)
{
    mode = interpolationMode;
}

// 0x00429A60
void FloatInterpolator::SetTangentEnd(const float& tangent)
{
    tangentEnd = tangent;
}

// 0x00429A70
void FloatInterpolator::SetTangentStart(const float& tangent)
{
    tangentStart = tangent;
}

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
