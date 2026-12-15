#include "AnmVm.hpp"
#include "PosVel.hpp"
#include <new>

namespace th18 {

namespace {

union StripScratch {
    Vec3 center;
    Vec2 polar;

    StripScratch() {}
};

// Screen-space strips store a planar position, depth, RHW, color and UV.
struct ScreenStripVertex {
    Vec2 position;
    float z, rhw;
    AnmVm::Color color;
    float u, v;
};

static_assert(sizeof(ScreenStripVertex) == 28, "Screen strip vertex stride");

// The 3D strips use untransformed XYZ/color/UV vertices, without RHW.
struct StripVertex {
    Vec3 position;
    AnmVm::Color color;
    float u, v;
};

static_assert(sizeof(StripVertex) == 24, "3D strip vertex stride");

inline float WrapAngle(float angle)
{
    int attempts = 0;
    do {
        if (angle <= 3.1415927f) {
            break;
        }
        angle -= 6.2831855f;
    } while (attempts++ < 33);
    do {
        if (angle >= -3.1415927f) {
            break;
        }
        angle += 6.2831855f;
    } while (attempts++ < 33);
    return angle;
}



inline void SetStripRadii(const AnmVm* vm, float& outer, float& inner)
{
    float halfWidth = vm->scale.x * 0.5f;
    outer = vm->scale.y + halfWidth;
    inner = vm->scale.y - halfWidth;
    if (vm->parent && !vm->renderFlags.ignoreParentScale) {
        outer *= vm->parent->scale.x;
        inner *= vm->parent->scale.y;
    }
    if (vm->renderFlags.resolutionMode == 1) {
        outer *= g_ResolutionScale;
        inner *= g_ResolutionScale;
    } else if (vm->renderFlags.resolutionMode == 2) {
        float factor = g_ResolutionScale * 0.5f;
        inner *= factor;
        outer *= factor;
    }
}

} // namespace

// 0x0047BEF0. All five primitive modes and their native vertex layouts.
__declspec(safebuffers) void AnmVm::UpdateStripVertices()
{
    int count;
    float angle, angleStep, vStep, v;
    float outer, inner, halfWidth;
    StripScratch scratch;
    float* vertex;
    Color outerColor, innerColor, tint;

    switch (anchorFlags.primitiveMode) {
    case 9:
        count = intVariables[0] - 1;
        angle = rotation.z;
        angleStep = 6.2831855f / (float)count;
        vStep = (float)intVariables[1] / (float)count;
        vertex = (float*)customData;
        scratch.center.x = position.x + inheritedPosition.x + positionOffset.x;
        scratch.center.y = position.y + inheritedPosition.y + positionOffset.y;
        scratch.center.z = position.z + inheritedPosition.z + positionOffset.z;
        TransformPosition(&scratch.center);
        outerColor = color;
        innerColor = (anchorFlagsRaw & 0xe0000) ? secondaryColor : color;
        SetStripRadii(this, outer, inner);
        v = 0.0f;
        for (int i = 0; i < count; ++i) {
            reinterpret_cast<Vec2*>(vertex)->SetPolar(angle, outer);
            vertex[0] += scratch.center.x;
            vertex[1] += scratch.center.y;
            vertex[2] = scratch.center.z;
            vertex[3] = 1.0f;
            *reinterpret_cast<Color*>(vertex + 4) = outerColor;
            vertex[5] = spriteUvs[0].x + uvScroll.x;
            vertex[6] = v + uvScroll.y;

            reinterpret_cast<Vec2*>(vertex + 7)->SetPolar(angle, inner);
            vertex[7] += scratch.center.x;
            vertex[8] += scratch.center.y;
            vertex[9] = scratch.center.z;
            vertex[10] = 1.0f;
            *reinterpret_cast<Color*>(vertex + 11) = innerColor;
            vertex[12] = spriteUvs[1].x + uvScroll.x;
            vertex[13] = v + uvScroll.y;
            angle = WrapAngle(angle + angleStep);
            v += vStep;
            vertex += 14;
        }
        {
            ScreenStripVertex* last = reinterpret_cast<ScreenStripVertex*>(vertex);
            ScreenStripVertex* first = static_cast<ScreenStripVertex*>(customData);
            last[0] = first[0];
            last[0].v = v + uvScroll.y;
            last[1] = first[1];
            last[1].v = v + uvScroll.y;
        }
        return;

    case 13:
    case 14:
        count = intVariables[0];
        angle = rotation.z - rotation.x * 0.5f;
        angle = NormalizeAngle(angle);
        angleStep = rotation.x / (float)(count - 1);
        vStep = (float)intVariables[1] / (float)(count - 1);
        vertex = (float*)customData;
        scratch.center.x = inheritedPosition.x + position.x + positionOffset.x;
        scratch.center.y = position.y + inheritedPosition.y + positionOffset.y;
        scratch.center.z = position.z + inheritedPosition.z + positionOffset.z;
        TransformPosition(&scratch.center);
        if (anchorFlags.primitiveMode == 14) {
            angle = NormalizeAngle(rotation.z);
        }
        tint = (anchorFlagsRaw & 0xe0000) ? secondaryColor : color;
        SetStripRadii(this, outer, inner);
        v = 0.0f;
        for (int i = 0; i < count; ++i) {
            reinterpret_cast<Vec2*>(vertex)->SetPolar(angle, outer);
            vertex[0] += scratch.center.x;
            vertex[1] += scratch.center.y;
            vertex[2] = scratch.center.z;
            vertex[3] = 1.0f;
            *reinterpret_cast<Color*>(vertex + 4) = tint;
            vertex[5] = spriteUvs[0].x + uvScroll.x;
            vertex[6] = v + uvScroll.y;

            reinterpret_cast<Vec2*>(vertex + 7)->SetPolar(angle, inner);
            vertex[7] += scratch.center.x;
            vertex[8] += scratch.center.y;
            vertex[9] = scratch.center.z;
            vertex[10] = 1.0f;
            *reinterpret_cast<Color*>(vertex + 11) = tint;
            vertex[12] = spriteUvs[1].x + uvScroll.x;
            vertex[13] = v + uvScroll.y;
            angle = WrapAngle(angle + angleStep);
            v += vStep;
            vertex += 14;
        }
        return;

    case 24:
    case 25:
        count = intVariables[0];
        angle = floatVariables[3] - floatVariables[0] * 0.5f;
        angle = NormalizeAngle(angle);
        angleStep = floatVariables[0] / (float)(count - 1);
        vStep = (float)intVariables[1] / (float)(count - 1);
        vertex = (float*)customData;
        halfWidth = floatVariables[1] * 0.5f;
        inner = floatVariables[2];
        outer = inner;
        if (anchorFlags.primitiveMode == 25) {
            inner -= halfWidth;
            outer += halfWidth;
            halfWidth = 0.0f;
        }
        tint = (anchorFlagsRaw & 0xe0000) ? secondaryColor : color;
        v = 0.0f;
        for (int i = 0; i < count; ++i) {
            new (&scratch.polar) Vec2();
            scratch.polar.SetPolar(angle, inner);
            vertex[0] = scratch.polar.x;
            vertex[1] = halfWidth;
            vertex[2] = scratch.polar.y;
            *reinterpret_cast<Color*>(vertex + 3) = tint;
            vertex[4] = spriteUvs[0].x + uvScroll.x;
            vertex[5] = v + uvScroll.y;

            scratch.polar.SetPolar(angle, outer);
            vertex[6] = scratch.polar.x;
            vertex[7] = -halfWidth;
            vertex[8] = scratch.polar.y;
            *reinterpret_cast<Color*>(vertex + 9) = tint;
            vertex[10] = spriteUvs[1].x + uvScroll.x;
            vertex[11] = v + uvScroll.y;
            v += vStep;
            angle = WrapAngle(angle + angleStep);
            vertex += 12;
        }
        return;
    }
}

} // namespace th18
