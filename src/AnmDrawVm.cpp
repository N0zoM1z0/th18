#include "AnmRenderContext.hpp"
#include "Supervisor.hpp"
#include <math.h>

namespace th18 {

typedef void (__fastcall *AnmDrawCallback)(AnmVm*);
extern AnmDrawCallback g_AnmDrawCallbacks[]; // 0x004B48D0

namespace {

inline Vec3* QuadPosition(int index)
{
    return reinterpret_cast<Vec3*>(&g_AnmQuad[index].x);
}

inline bool HasColor(AnmVm* vm)
{
    return vm->color.alpha != 0 || vm->secondaryColor.alpha != 0;
}

void ResetQuadRhw()
{
    g_AnmQuad[0].rhw = g_AnmQuad[1].rhw = g_AnmQuad[2].rhw = g_AnmQuad[3].rhw = 1.0f;
}

} // namespace

int AnmManager::DrawVm(AnmVm* vm)
{
    if (vm->drawCallback) {
        g_AnmDrawCallbacks[vm->drawCallback](vm);
    }
    if (!vm->anchorFlags.visible) return -1;
    if (!vm->anchorFlags.hierarchyEnabled) return -1;
    if (vm->renderFlagsRaw & 0x180) return -1;

    g_Supervisor.DisableZWrite();
    unsigned int preparedQuadFlags = 0;
    switch (vm->anchorFlags.primitiveMode) {
    case 0:
        if (!HasColor(vm)) return -1;
        CalculateQuadCorners(vm, QuadPosition(0), QuadPosition(1), QuadPosition(2), QuadPosition(3));
        return SubmitQuad(vm, 1);
    case 1:
    case 3:
        if (!HasColor(vm)) return -1;
        CalculateRotatedQuadCorners(vm, QuadPosition(0), QuadPosition(1), QuadPosition(2), QuadPosition(3));
        return SubmitQuad(vm, 0);
    case 4:
        if (!HasColor(vm)) return -1;
        if (CalculateProjectedQuad(vm) != 0) return -1;
        return SubmitQuad(vm, 0);
    case 5:
        if (!HasColor(vm)) return -1;
        PrepareWorldMatrix(vm);
        goto submitPreparedQuad;
    case 6:
        if (!HasColor(vm)) return -1;
        return DrawProjectedFogQuad(vm);
    case 7: {
        if (!HasColor(vm)) return -1;
        PrepareWorldMatrix(vm);
        float range = g_AnmRenderContext->fogStart - g_AnmRenderContext->fogEnd;
        AnmVm::Color base = (vm->anchorFlagsRaw & 0xe0000) ? vm->secondaryColor : vm->color;
        D3DXVECTOR4 transformed[4];
        for (int i = 0; i < 4; ++i) {
            D3DXVec3Transform(&transformed[i], &worldQuad[i].position, &preparedWorld);
            float x = transformed[i].x - g_AnmRenderContext->cameraPosition.x;
            float y = transformed[i].y - g_AnmRenderContext->cameraPosition.y;
            float z = transformed[i].z - g_AnmRenderContext->cameraPosition.z;
            float distance = (float)sqrt((double)(y * y + x * x + z * z));
            AnmVm::Color color = base;
            if (distance > g_AnmRenderContext->fogStart) {
                float factor = (g_AnmRenderContext->fogStart - distance) / range;
                if (factor >= 1.0f) {
                    color = g_AnmRenderContext->fogColor;
                    color.alpha = base.alpha;
                } else {
                    color.blue -= (int)((base.blue - g_AnmRenderContext->fogBlue) * factor);
                    color.green -= (int)((base.green - g_AnmRenderContext->fogGreen) * factor);
                    color.red -= (int)((base.red - g_AnmRenderContext->fogRed) * factor);
                }
            }
            g_AnmQuad[i].diffuse = color.packed;
        }
        preparedQuadFlags = 2;
        goto submitPreparedQuad;
    }
    case 8:
        if (!HasColor(vm)) return -1;
        return DrawWorldQuad(vm);
    case 15:
        if (!HasColor(vm)) return -1;
        g_Supervisor.EnableFog();
        DrawWorldQuad(vm);
        g_Supervisor.DisableFog();
        return 0;
    case 9:
    case 12:
    case 13:
    case 14:
        return DrawTriangleStrip(vm, static_cast<SpriteVertex*>(vm->customData), vm->intVariables[0] * 2);
    case 11:
        return DrawTriangleFan(vm, static_cast<SpriteVertex*>(vm->customData), vm->intVariables[0] * 2);
    case 24:
    case 25:
        return DrawWorldStrip(vm, vm->customData, vm->intVariables[0] * 2);
    case 2:
        if (!HasColor(vm)) return -1;
        CalculateQuadCorners(vm, QuadPosition(0), QuadPosition(1), QuadPosition(2), QuadPosition(3));
        return SubmitQuad(vm, 0);

    case 16:
    case 20:
    case 21:
    case 22:
    case 26:
    case 27:
    case 28: {
        float angle = vm->rotation.z;
        float width = vm->spriteSize.x * vm->scale.x;
        float height = vm->spriteSize.y * vm->scale.y;
        Vec3 center = {
            vm->position.x + vm->inheritedPosition.x + vm->positionOffset.x,
            vm->inheritedPosition.y + vm->position.y + vm->positionOffset.y,
            vm->inheritedPosition.z + vm->position.z + vm->positionOffset.z,
        };
        vm->TransformPosition(&center);
        const AnmVm* parent = vm->parent;
        if (parent && !vm->renderFlags.ignoreParentScale) {
            width = parent->scale.x * width;
            height = parent->scale.y * height;
            angle = parent->rotation.z + angle;
        }
        ApplyRenderState(vm);
        const unsigned int resolutionMode = vm->renderFlags.resolutionMode;
        if (resolutionMode == 1) {
            const float factor = g_ResolutionScale;
            height = factor * height;
            width = factor * width;
        } else if (resolutionMode == 2) {
            float factor = g_ResolutionScale * 0.5f;
            height = factor * height;
            width = factor * width;
        }
        const unsigned int flags = vm->anchorFlagsRaw;
        const int anchorX = (flags >> 22) & 3;
        const int anchorY = (flags >> 24) & 3;
        const unsigned int primitiveMode = (flags >> 26) & 31;
        const D3DCOLOR first = vm->color.packed;
        switch (primitiveMode) {
        case 16:
        case 20: {
            const D3DCOLOR second = primitiveMode == 20 ? vm->secondaryColor.packed : first;
            DrawColoredQuad(center.x, center.y, width, height, angle, first, second, anchorX, anchorY);
            break;
        }
        case 21:
        case 22: {
            const D3DCOLOR second = primitiveMode == 22 ? vm->secondaryColor.packed : first;
            DrawShadowedQuad(center.x, center.y, width, height, angle, first, second, anchorX, anchorY);
            break;
        }
        case 26: {
            const D3DCOLOR second = flags & 0xe0000 ? vm->secondaryColor.packed : first;
            DrawColoredLine(center.x, center.y, width, angle, first, second, anchorX, first);
            break;
        }
        case 27: {
            const D3DCOLOR second = flags & 0xe0000 ? vm->secondaryColor.packed : first;
            DrawColoredOutline(center.x, center.y, width, height, angle, first, second, anchorX, anchorY);
            break;
        }
        case 28:
            DrawColoredTriangle(center.x, center.y, width, height, angle, first,
                                vm->secondaryColor.packed, anchorX, anchorY);
            break;
        }
        return 0;
    }
    case 17:
    case 18:
    case 19: {
        float angle = vm->rotation.z;
        float radius = vm->spriteSize.x * vm->scale.x;
        float width = vm->spriteSize.y * vm->scale.y;
        Vec3 center = {
            vm->position.x + vm->inheritedPosition.x + vm->positionOffset.x,
            vm->inheritedPosition.y + vm->position.y + vm->positionOffset.y,
            vm->inheritedPosition.z + vm->position.z + vm->positionOffset.z,
        };
        vm->TransformPosition(&center);
        const AnmVm* parent = vm->parent;
        if (parent && !vm->renderFlags.ignoreParentScale) {
            const float parentAngle = parent->rotation.z + angle;
            const float parentRadius = radius * parent->scale.x;
            const float parentWidth = width * parent->scale.y;
            radius = parentRadius;
            angle = parentAngle;
            width = parentWidth;
        }
        const unsigned int resolutionMode = vm->renderFlags.resolutionMode;
        if (resolutionMode == 1 || resolutionMode == 2) {
            const float scale = g_ResolutionScale;
            const float factor = resolutionMode == 1 ? scale : scale * 0.5f;
            width = factor * width;
            radius = factor * radius;
        }
        ApplyRenderState(vm);
        switch (vm->anchorFlags.primitiveMode) {
        case 17: {
            const D3DCOLOR secondary = vm->secondaryColor.packed;
            const D3DCOLOR primary = vm->color.packed;
            const int segments = vm->intVariables[0];
            DrawCircleFan(center.x, center.y, radius, angle, segments, primary, secondary);
            break;
        }
        case 18: {
            const D3DCOLOR primary = vm->color.packed;
            const int segments = vm->intVariables[0];
            DrawCircleOutline(center.x, center.y, radius, angle, segments, primary);
            break;
        }
        case 19: {
            const D3DCOLOR primary = vm->color.packed;
            const int segments = vm->intVariables[0];
            DrawCircleBand(center.x, center.y, radius, width, angle, segments, primary);
            break;
        }
        }
        return 0;
    }
    default:
        return 0;
    }

submitPreparedQuad:
    int result = SubmitQuad(vm, preparedQuadFlags);
    ResetQuadRhw();
    return result;
}

} // namespace th18
