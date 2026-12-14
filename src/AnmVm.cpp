#include "AnmVm.hpp"
#include <math.h>

namespace th18 {

float g_QuadAnchorX[3][4] = {
    { -0.5f, 0.5f, -0.5f, 0.5f },
    { 0.0f, 1.0f, 0.0f, 1.0f },
    { -1.0f, 0.0f, -1.0f, 0.0f },
};

float g_QuadAnchorY[3][4] = {
    { -0.5f, -0.5f, 0.5f, 0.5f },
    { 0.0f, 0.0f, 1.0f, 1.0f },
    { -1.0f, -1.0f, 0.0f, 0.0f },
};

// Display origin offsets used by the two coordinate modes.
extern int g_DisplayOriginX; // 0x0056ACB4
extern int g_DisplayOriginY; // 0x0056ACB8
extern int g_AlternateOriginX; // 0x0056ACBC
extern int g_AlternateOriginY; // 0x0056ACC0

// 0x004063D0
Vec3* AnmVm::TransformPosition(Vec3* result)
{
    const unsigned mode = renderFlags.resolutionMode;
    if (mode == 1 || mode == 3 || mode == 2 || mode == 4) {
        const float factor = (mode == 2 || mode == 4)
            ? g_ResolutionScale * 0.5f : g_ResolutionScale;
        result->x *= factor;
        result->y *= factor;
        result->z *= factor;
    }

    AnmVm* ancestor = transformParent;
    if (ancestor != NULL && !renderFlags.ignoreParentScale) {
        if (renderFlags.rotateWithParent) {
            const float sine = (float)sin((double)ancestor->rotationZ);
            const float cosine = (float)cos((double)ancestor->rotationZ);
            const float x = result->x;
            const float y = result->y;
            result->y = y * cosine + x * sine;
            result->x = x * cosine - y * sine;
            ancestor = transformParent;
        }
        Vec3 parentPosition;
        ancestor->GetPosition(&parentPosition);
        *result += parentPosition;
    } else if (renderFlags.coordinateMode == 1) {
        result->x += (float)g_AlternateOriginX;
        result->y += (float)g_AlternateOriginY;
    } else if (renderFlags.coordinateMode != 0) {
        result->x += (float)g_DisplayOriginX;
        result->y += (float)g_DisplayOriginY;
    }
    return result;
}

// 0x004065A0
Vec3* AnmVm::GetPosition(Vec3* result)
{
    Vec3 sum = {
        position.x + inheritedPosition.x + positionOffset.x,
        position.y + inheritedPosition.y + positionOffset.y,
        position.z + inheritedPosition.z + positionOffset.z,
    };
    *result = sum;
    TransformPosition(result);
    return result;
}

// 0x0047E8F0
void __stdcall CalculateQuadCorners(AnmVm* vm, Vec3* topLeft, Vec3* topRight,
                                    Vec3* bottomLeft, Vec3* bottomRight)
{
    const float* x = g_QuadAnchorX[vm->anchorFlags.anchorX];
    topLeft->x = x[0];
    topRight->x = x[1];
    bottomLeft->x = x[2];
    bottomRight->x = x[3];

    const float* y = g_QuadAnchorY[vm->anchorFlags.anchorY];
    topLeft->y = y[0];
    topRight->y = y[1];
    bottomLeft->y = y[2];
    bottomRight->y = y[3];

    topLeft->x *= vm->spriteSize.x;
    topRight->x *= vm->spriteSize.x;
    bottomLeft->x *= vm->spriteSize.x;
    bottomRight->x *= vm->spriteSize.x;
    topLeft->y = vm->spriteSize.y * topLeft->y;
    topRight->y = vm->spriteSize.y * topRight->y;
    bottomLeft->y = vm->spriteSize.y * bottomLeft->y;
    bottomRight->y = vm->spriteSize.y * bottomRight->y;

    topLeft->x -= vm->anchorOffset.x;
    topRight->x -= vm->anchorOffset.x;
    bottomLeft->x -= vm->anchorOffset.x;
    bottomRight->x -= vm->anchorOffset.x;
    topLeft->y -= vm->anchorOffset.y;
    topRight->y -= vm->anchorOffset.y;
    bottomLeft->y -= vm->anchorOffset.y;
    bottomRight->y -= vm->anchorOffset.y;

    if (vm->renderFlags.resolutionMode == 1) {
        topLeft->x *= g_ResolutionScale;
        topRight->x *= g_ResolutionScale;
        bottomLeft->x *= g_ResolutionScale;
        bottomRight->x *= g_ResolutionScale;
        topLeft->y = g_ResolutionScale * topLeft->y;
        topRight->y *= g_ResolutionScale;
        bottomLeft->y = g_ResolutionScale * bottomLeft->y;
        bottomRight->y *= g_ResolutionScale;
    } else if (vm->renderFlags.resolutionMode == 2) {
        topLeft->x = g_ResolutionScale * 0.5f * topLeft->x;
        topRight->x = g_ResolutionScale * 0.5f * topRight->x;
        bottomLeft->x = g_ResolutionScale * 0.5f * bottomLeft->x;
        bottomRight->x = g_ResolutionScale * 0.5f * bottomRight->x;
        topLeft->y = g_ResolutionScale * 0.5f * topLeft->y;
        topRight->y = g_ResolutionScale * 0.5f * topRight->y;
        bottomLeft->y = g_ResolutionScale * 0.5f * bottomLeft->y;
        bottomRight->y = g_ResolutionScale * 0.5f * bottomRight->y;
    }

    float scaleX = vm->secondaryScale.x * vm->scale.x;
    float scaleY = vm->secondaryScale.y * vm->scale.y;
    AnmVm* parent = vm->parent;
    if (parent != NULL && !vm->renderFlags.ignoreParentScale) {
        scaleX *= parent->secondaryScale.x * parent->scale.x;
        scaleY *= parent->secondaryScale.y * parent->scale.y;
    }

    topLeft->x *= scaleX;
    topRight->x *= scaleX;
    bottomLeft->x *= scaleX;
    bottomRight->x *= scaleX;
    topLeft->y = scaleY * topLeft->y;
    topRight->y *= scaleY;
    bottomLeft->y = scaleY * bottomLeft->y;
    bottomRight->y *= scaleY;

    Vec3 position;
    vm->GetPosition(&position);
    *topLeft += position;
    *topRight += position;
    *bottomLeft += position;
    *bottomRight += position;

    const float z = vm->inheritedPosition.z + vm->position.z + vm->positionOffset.z;
    topLeft->z = topRight->z = bottomLeft->z = bottomRight->z = z;
}

} // namespace th18
