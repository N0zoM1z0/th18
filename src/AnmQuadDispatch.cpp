#include "AnmVm.hpp"

namespace th18 {

__declspec(noinline) void AnmVm::GetQuadCorners(Vec3* corners)
{
    switch (anchorFlags.primitiveMode) {
    case 1:
        CalculateRotatedQuadCorners(this, &corners[0], &corners[1], &corners[2], &corners[3]);
        break;
    case 0:
    case 2:
    case 3:
        CalculateQuadCorners(this, &corners[0], &corners[1], &corners[2], &corners[3]);
        break;
    }
}

float AnmVm::GetTimeSlowdown()
{
    if (transformParent && !renderFlags.ignoreParentScale) {
        return transformParent->GetTimeSlowdown();
    }
    return timeSlowdown;
}
} // namespace th18
