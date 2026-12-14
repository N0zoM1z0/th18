#include "Interpolation.hpp"

namespace th18 {

void Vec3Interpolator::SetDuration(int frames)
{
    duration = frames;
}

void Vec3Interpolator::SetMode(int interpolationMode)
{
    mode = interpolationMode;
}

void Vec3Interpolator::SetInitial(const Vec3& position)
{
    initial = position;
}

void Vec3Interpolator::SetGoal(const Vec3& position)
{
    goal = position;
}

void Vec3Interpolator::SetTangentStart(const Vec3& tangent)
{
    tangentStart = tangent;
}

void Vec3Interpolator::SetTangentEnd(const Vec3& tangent)
{
    tangentEnd = tangent;
}

void Vec3Interpolator::Reset()
{
    timer.Reset();
}

} // namespace th18
