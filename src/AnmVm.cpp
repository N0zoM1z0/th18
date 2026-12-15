#include "CollisionGeometry.hpp"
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

// 0x00406630
void AnmVm::StartAlphaInterpolation(int duration, int mode, unsigned char start, unsigned char end)
{
    alphaInterpolation.duration = duration;
    alphaInterpolation.mode = mode;
    alphaInterpolation.initial = start;
    alphaInterpolation.tangentStart = 0;
    alphaInterpolation.tangentEnd = 0;
    alphaInterpolation.goal = end;
    alphaInterpolation.timer.Reset();
}

// 0x004066B0
__declspec(noinline) void AnmVm::SetRenderMode(int mode)
{
    renderMode = mode;
    unsigned int flags = renderFlagsRaw;
    if (mode >= 3 && mode <= 19) {
        flags = (flags & ~0x00200000u) | 0x00100000u;
        renderFlagsRaw = flags;
    } else {
        if (static_cast<unsigned>(mode) - 20 <= 3) {
            flags = (flags & ~0x00100000u) | 0x00200000u;
        } else {
            flags &= ~0x00300000u;
        }
        renderFlagsRaw = flags;
        if (mode >= 20 && mode <= 32) {
            renderFlagsRaw = (flags & ~0x01800000u) | 0x00400000u;
            return;
        }
    }
    if (static_cast<unsigned>(mode) - 37 <= 8) {
        renderFlagsRaw = (flags & ~0x01800000u) | 0x00400000u;
    }
}

// 0x00406730
void AnmVm::SetInheritedPosition(const Vec3* value)
{
    inheritedPosition = *value;
}

static inline float NormalizeRotation(float angle)
{
    int i = 0;
    while (angle > 3.1415927f) {
        angle -= 6.2831855f;
        if (i++ > 32) break;
    }
    while (angle < -3.1415927f) {
        angle += 6.2831855f;
        if (i++ > 32) break;
    }
    return angle;
}

// 0x0047BCE0
__declspec(noinline) void AnmVm::UpdateMotion()
{
    if (angularVelocity.x != 0.0f) {
        const float angle = NormalizeRotation(angularVelocity.x * g_AnmGameSpeed + rotation.x);
        anchorFlags.rotationDirty = 1;
        rotation.x = angle;
    }
    if (angularVelocity.y != 0.0f) {
        const float angle = NormalizeRotation(angularVelocity.y * g_AnmGameSpeed + rotation.y);
        anchorFlags.rotationDirty = 1;
        rotation.y = angle;
    }
    if (angularVelocity.z != 0.0f) {
        const float angle = NormalizeRotation(angularVelocity.z * g_AnmGameSpeed + rotation.z);
        anchorFlags.rotationDirty = 1;
        rotation.z = angle;
    }
    if (scaleVelocity.y != 0.0f) {
        const float next = scaleVelocity.y * g_AnmGameSpeed + scale.y;
        anchorFlags.scaleDirty = 1;
        scale.y = next;
    }
    if (scaleVelocity.x != 0.0f) {
        const float next = scaleVelocity.x * g_AnmGameSpeed + scale.x;
        anchorFlags.scaleDirty = 1;
        scale.x = next;
    }
    if (uvScrollVelocity.x != 0.0f) {
        const float next = uvScrollVelocity.x * g_AnmGameSpeed + uvScroll.x;
        uvScroll.x = next;
        if (next >= 2.0f) {
            uvScroll.x = next - 2.0f;
        } else if (next < 0.0f) {
            uvScroll.x = next + 2.0f;
        }
    }
    if (uvScrollVelocity.y != 0.0f) {
        const float next = uvScrollVelocity.y * g_AnmGameSpeed + uvScroll.y;
        uvScroll.y = next;
        if (next >= 2.0f) {
            uvScroll.y = next - 2.0f;
        } else if (next < 0.0f) {
            uvScroll.y = next + 2.0f;
        }
    }
}

// 0x004097D0
Vec3* AnmVm::GetRotation()
{
    Vec3* combined = &combinedRotation;
    Vec3 localRotation = rotation;
    AnmVm* ancestor = transformParent;
    *combined = localRotation;
    if (ancestor != NULL && !renderFlags.ignoreParentScale) {
        const Vec3* parentRotation = ancestor->GetRotation();
        combined->x = parentRotation->x + combined->x;
        combined->y = parentRotation->y + combined->y;
        combined->z = parentRotation->z + combined->z;
        rotation.x = NormalizeRotation(rotation.x);
        rotation.y = NormalizeRotation(rotation.y);
        rotation.z = NormalizeRotation(rotation.z);
    }
    return combined;
}

// 0x004063D0
__declspec(noinline) Vec3* AnmVm::TransformPosition(Vec3* result)
{
    const unsigned mode = renderFlags.resolutionMode;
    float scale;
    if (mode == 1 || mode == 3) {
        scale = g_ResolutionScale;
    } else if (mode == 2 || mode == 4) {
        scale = g_ResolutionScale * 0.5f;
    } else {
        goto applyParent;
    }
    result->x *= scale;
    result->y *= scale;
    result->z *= scale;

applyParent:
    AnmVm* ancestor = transformParent;
    if (ancestor != NULL && !renderFlags.ignoreParentScale) {
        if (renderFlags.rotateWithParent) {
            const float sine = Sin(ancestor->rotation.z);
            const float cosine = Cos(ancestor->rotation.z);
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
        result->x = (float)g_AlternateOriginX + result->x;
        result->y = (float)g_AlternateOriginY + result->y;
    } else if (renderFlags.coordinateMode != 0) {
        result->x = (float)g_DisplayOriginX + result->x;
        result->y = (float)g_DisplayOriginY + result->y;
    }
    return result;
}

// 0x004065A0
__declspec(noinline) Vec3* AnmVm::GetPosition(Vec3* result)
{
    const float x = position.x + inheritedPosition.x + positionOffset.x;
    const float y = position.y + inheritedPosition.y + positionOffset.y;
    const float z = position.z + inheritedPosition.z + positionOffset.z;
    result->x = x;
    result->y = y;
    result->z = z;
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
    topLeft->x += position.x;
    topLeft->y = position.y + topLeft->y;
    topLeft->z += position.z;
    *topRight += position;
    bottomLeft->x += position.x;
    bottomLeft->y = position.y + bottomLeft->y;
    bottomLeft->z += position.z;
    *bottomRight += position;

    const float z = vm->inheritedPosition.z + vm->position.z + vm->positionOffset.z;
    topLeft->z = topRight->z = bottomLeft->z = bottomRight->z = z;
}

} // namespace th18
