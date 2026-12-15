#include "AnmRenderContext.hpp"
#include <math.h>

namespace th18 {

__declspec(noinline) float CameraTangent(float angle)
{
    return (float)tan((double)angle);
}

} // namespace th18
