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

void PolarVector(Vec2* result, float angle, float length)
{
    result->x = (float)(cos((double)angle) * length);
    result->y = (float)(sin((double)angle) * length);
}

} // namespace th18
