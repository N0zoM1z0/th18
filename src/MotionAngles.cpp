#include "PosVel.hpp"

namespace th18 {

// 0x00402890
__declspec(noinline) float AddNormalizedAngle(float a, float b)
{
    return Angle::Normalize(a + b);
}

// 0x004028F0
float NormalizeAngle(float radians)
{
    return Angle::Normalize(radians);
}

// 0x00404D10
Angle& Angle::operator+=(float delta)
{
    value = Normalize(value + delta);
    return *this;
}

// 0x00404D70
Angle& Angle::operator=(float radians)
{
    value = Normalize(radians);
    return *this;
}

} // namespace th18
