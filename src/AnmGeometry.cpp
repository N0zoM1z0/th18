#include "AnmVm.hpp"

#include <math.h>

namespace th18 {

// 0x0047ED50
void __stdcall CalculateRotatedQuadCorners(AnmVm* vm, Vec3* topLeft, Vec3* topRight,
                                           Vec3* bottomLeft, Vec3* bottomRight)
{
    const float angle = vm->GetRotation()->z;
    const float cosine = cosf(angle);
    const float sine = sinf(angle);

    float x[4];
    float y[4];
    for (int i = 0; i < 4; ++i) {
        x[i] = g_QuadAnchorX[vm->anchorFlags.anchorX][i];
        y[i] = g_QuadAnchorY[vm->anchorFlags.anchorY][i];
    }
    for (int i = 0; i < 4; ++i) {
        x[i] = vm->spriteSize.x * x[i] - vm->anchorOffset.x;
        y[i] = vm->spriteSize.y * y[i] - vm->anchorOffset.y;
    }
    if (vm->renderFlags.resolutionMode == 1) {
        for (int i = 0; i < 4; ++i) {
            y[i] *= g_ResolutionScale;
            x[i] *= g_ResolutionScale;
        }
    } else if (vm->renderFlags.resolutionMode == 2) {
        for (int i = 0; i < 4; ++i) {
            y[i] *= 0.5f * g_ResolutionScale;
            x[i] *= 0.5f * g_ResolutionScale;
        }
    }

    Vec3 position = {
        vm->inheritedPosition.x + vm->position.x + vm->positionOffset.x,
        vm->position.y + vm->inheritedPosition.y + vm->positionOffset.y,
        vm->position.z + vm->inheritedPosition.z + vm->positionOffset.z,
    };
    vm->TransformPosition(&position);

    float scaleX = vm->secondaryScale.x * vm->scale.x;
    float scaleY = vm->secondaryScale.y * vm->scale.y;
    AnmVm* parent = vm->parent;
    if (parent != NULL && !vm->renderFlags.ignoreParentScale) {
        scaleX *= parent->secondaryScale.x * parent->scale.x;
        scaleY *= parent->secondaryScale.y * parent->scale.y;
    }
    for (int i = 0; i < 4; ++i) {
        x[i] *= scaleX;
        y[i] *= scaleY;
    }

    topLeft->x = x[0] * cosine - y[0] * sine + position.x;
    topLeft->y = y[0] * cosine + x[0] * sine + position.y;
    topRight->x = x[1] * cosine - y[1] * sine + position.x;
    topRight->y = y[1] * cosine + x[1] * sine + position.y;
    bottomLeft->y = y[2] * cosine + x[2] * sine + position.y;
    bottomLeft->x = x[2] * cosine - y[2] * sine + position.x;
    bottomRight->x = x[3] * cosine - y[3] * sine + position.x;
    bottomRight->y = y[3] * cosine + x[3] * sine + position.y;

    const float z = vm->inheritedPosition.z + vm->position.z + vm->positionOffset.z;
    topLeft->z = topRight->z = bottomLeft->z = bottomRight->z = z;
}

} // namespace th18
