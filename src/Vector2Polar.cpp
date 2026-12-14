#include "Vector.hpp"
#include <math.h>

namespace th18 {

void Vec2::SetPolar(float angle, float radius)
{
    x = (float)(cos((double)angle) * radius);
    y = (float)(sin((double)angle) * radius);
}

} // namespace th18
