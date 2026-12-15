#include "PlayerOptionAngles.hpp"
#include <math.h>

namespace th18 {

// Natural C++ candidate; the original computes both components with x87.
void OptionPolarOffset::Set(float angle, float radius)
{
    x = (float)(cos((double)angle) * radius);
    y = (float)(sin((double)angle) * radius);
}

} // namespace th18
