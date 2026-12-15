#include "AnmVm.hpp"

namespace th18 {

void AnmVm::GetQuadCorners(Vec3* corners)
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
    AnmVm* current = this;
    AnmVm* parent = current->transformParent;
    while (parent && !current->renderFlags.ignoreParentScale) {
        current = parent;
        parent = current->transformParent;
    }
    return current->timeSlowdown;
}

} // namespace th18
