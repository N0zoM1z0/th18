#include "CollisionGeometry.hpp"
#include <math.h>

namespace th18 {

float Cos(float angle)
{
    return (float)cos((double)angle);
}

float Sin(float angle)
{
    return (float)sin((double)angle);
}

void Vec3::SetPolar(float angle, float length)
{
    x = (float)(cos((double)angle) * length);
    y = (float)(sin((double)angle) * length);
}

} // namespace th18
