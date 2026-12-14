#include "AnmRing.hpp"
#include <math.h>

namespace th18 {

// 0x00483800. Standard C++ candidate; the original uses x87 fsincos.
void RingVertex::SetPolarPosition(float angle, float radius)
{
    position.x = (float)(cos((double)angle) * radius);
    position.y = (float)(sin((double)angle) * radius);
}

} // namespace th18
