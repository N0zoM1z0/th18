#include "AngleInterpolator.hpp"

namespace th18 {

__declspec(noinline) void AngleInterpolator::Reset()
{
    timer.Reset();
}

__declspec(noinline) void AngleInterpolator::SetDuration(int frames)
{
    duration = frames;
}

__declspec(noinline) void AngleInterpolator::SetTangentEnd(const Angle& angle)
{
    tangentEnd = angle;
}

__declspec(noinline) void AngleInterpolator::SetTangentStart(const Angle& angle)
{
    tangentStart = angle;
}

__declspec(noinline) void AngleInterpolator::SetGoal(const Angle& angle)
{
    goal = angle;
}

__declspec(noinline) void AngleInterpolator::SetInitial(const Angle& angle)
{
    initial = angle;
}

__declspec(noinline) void AngleInterpolator::SetMode(int interpolationMode)
{
    mode = interpolationMode;
}

// 0x0047CC50
Angle AngleInterpolator::Step()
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
        initial.value = Angle::Normalize(goal.value + initial.value);
        value = initial;
    } else if (mode == kConstantAcceleration) {
        initial.value = Angle::Normalize(tangentEnd.value + initial.value);
        tangentEnd = tangentEnd + goal;
        value = initial;
    } else if (mode == kHermite) {
        const float t = timer.fraction / (float)duration;
        const float startWeight = (t - 1.0f) * (t - 1.0f) * (2.0f * t + 1.0f);
        const float goalWeight = t * t * (3.0f - 2.0f * t);
        const float startTangentWeight = (1.0f - t) * (1.0f - t) * t;
        const float endTangentWeight = (t - 1.0f) * t * t;
        value = initial * startWeight + goal * goalWeight +
                tangentStart * startTangentWeight + tangentEnd * endTangentWeight;
    } else {
        const float factor = InterpolationFactor(mode, timer.fraction, (float)duration);
        value = (goal - initial) * factor + initial;
    }
    return value;
}

} // namespace th18
