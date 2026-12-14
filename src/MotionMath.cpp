#include "PosVel.hpp"
#include <math.h>

namespace th18 {

float FloorCoordinate(float value)
{
    return (float)floor((double)value);
}

float DirectionAngle(float y, float x)
{
    return (float)atan2((double)y, (double)x);
}

} // namespace th18
