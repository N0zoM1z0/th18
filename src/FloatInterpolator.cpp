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

    const float start = initial;
    if (mode == kConstantVelocity) {
        const float next = start + goal;
        initial = next;
        value = next;
        return next;
    }
    if (mode == kConstantAcceleration) {
        const float tangent = tangentEnd;
        const float nextTangent = tangent + goal;
        const float next = start + tangent;
        tangentEnd = nextTangent;
        initial = next;
        value = next;
        return next;
    }

    if (mode == kHermite) {
        const float t = timer.fraction / (float)duration;
        const float twice = t + t;
        const float back = t - 1.0f;
        const float ahead = 1.0f - t;
        const float startWeight = (back * back) * (twice + 1.0f);
        const float goalWeight = (t * t) * (3.0f - twice);
        const float startTangentWeight = (ahead * ahead) * t;
        const float endTangentWeight = (back * t) * t;
        const float next = start * startWeight + goalWeight * goal
                         + startTangentWeight * tangentStart
                         + endTangentWeight * tangentEnd;
        value = next;
        return next;
    }

    const float factor = InterpolationFactor(mode, timer.fraction, (float)duration);
    const float next = start + factor * (goal - start);
    value = next;
    return next;
}

} // namespace th18
