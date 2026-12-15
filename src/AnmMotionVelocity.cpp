#include "AnmVm.hpp"

namespace th18 {

__declspec(noinline) void AnmVm::SetScaleVelocity(float x, float y)
{
    renderFlagsRaw |= 0x04000000;
    scaleVelocity.x = x;
    scaleVelocity.y = y;
}

__declspec(noinline) void AnmVm::SetAngularVelocity(float x, float y, float z)
{
    renderFlagsRaw |= 0x04000000;
    angularVelocity.x = x;
    angularVelocity.y = y;
    angularVelocity.z = z;
}

} // namespace th18
