#include "Interpolation.hpp"

namespace th18 {

__declspec(noinline) void Vec3Interpolator::SetDuration(int frames)
{
    duration = frames;
}

__declspec(noinline) void Vec3Interpolator::SetMode(int interpolationMode)
{
    mode = interpolationMode;
}

__declspec(noinline) void Vec3Interpolator::SetInitial(const Vec3& position)
{
    initial = position;
}

__declspec(noinline) void Vec3Interpolator::SetGoal(const Vec3& position)
{
    goal = position;
}

__declspec(noinline) void Vec3Interpolator::SetTangentStart(const Vec3& tangent)
{
    tangentStart = tangent;
}

__declspec(noinline) void Vec3Interpolator::SetTangentEnd(const Vec3& tangent)
{
    tangentEnd = tangent;
}

__declspec(noinline) void Vec3Interpolator::Reset()
{
    timer.Reset();
}

} // namespace th18
