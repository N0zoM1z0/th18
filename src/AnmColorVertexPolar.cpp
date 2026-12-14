#include "AnmColorVertex.hpp"
#include <math.h>

namespace th18 {

void AnmColorVertex::SetPolar(float angle, float radius)
{
    position.x = (float)(cos((double)angle) * radius);
    position.y = (float)(sin((double)angle) * radius);
}

} // namespace th18
