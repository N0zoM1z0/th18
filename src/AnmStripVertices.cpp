#include "AnmVm.hpp"
#include "PosVel.hpp"

namespace th18 {

namespace {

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
    while (angle > 3.1415927f) {
        angle -= 6.2831855f;
        if (attempts++ > 32) {
            break;
        }
    }
    while (angle < -3.1415927f) {
        angle += 6.2831855f;
        if (attempts++ > 32) {
            break;
        }
    }
    return angle;
}

inline void SetStripPoint(ScreenStripVertex& vertex, float angle, float radius,
                          const Vec3& center, AnmVm::Color color, float u, float v)
{
    vertex.rhw = 1.0f;
    vertex.color = color;
    vertex.u = u;
    vertex.v = v;
    vertex.position.SetPolar(angle, radius);
    vertex.position.x += center.x;
    vertex.position.y += center.y;
    vertex.z = center.z;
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
void AnmVm::UpdateStripVertices()
{
    unsigned int mode = anchorFlags.primitiveMode;
    switch (mode) {
    case 9: {
        int segments = intVariables[0] - 1;
        float angle = rotation.z;
        float angleStep = 6.2831855f / (float)segments;
        float vStep = (float)intVariables[1] / (float)segments;
        ScreenStripVertex* vertices = static_cast<ScreenStripVertex*>(customData);
        Vec3 center = {
            position.x + inheritedPosition.x + positionOffset.x,
            position.y + inheritedPosition.y + positionOffset.y,
            position.z + inheritedPosition.z + positionOffset.z,
        };
        TransformPosition(&center);
        Color outerColor = color;
        Color innerColor = (anchorFlagsRaw & 0xe0000) ? secondaryColor : color;
        float outer, inner;
        SetStripRadii(this, outer, inner);
        float v = 0.0f;
        for (int i = 0; i < segments; ++i) {
            SetStripPoint(vertices[0], angle, outer, center, outerColor,
                          spriteUvs[0].x + uvScroll.x, v + uvScroll.y);
            SetStripPoint(vertices[1], angle, inner, center, innerColor,
                          spriteUvs[1].x + uvScroll.x, v + uvScroll.y);
            angle = WrapAngle(angle + angleStep);
            v += vStep;
            vertices += 2;
        }
        ScreenStripVertex* first = static_cast<ScreenStripVertex*>(customData);
        vertices[0] = first[0];
        vertices[0].v = v + uvScroll.y;
        vertices[1] = first[1];
        vertices[1].v = v + uvScroll.y;
        return;
    }
    case 13:
    case 14: {
        int count = intVariables[0];
        float sweep = rotation.x;
        float angle = NormalizeAngle(rotation.z - sweep * 0.5f);
        float angleStep = sweep / (float)(count - 1);
        float vStep = (float)intVariables[1] / (float)(count - 1);
        ScreenStripVertex* vertices = static_cast<ScreenStripVertex*>(customData);
        Vec3 center = {
            inheritedPosition.x + position.x + positionOffset.x,
            position.y + inheritedPosition.y + positionOffset.y,
            position.z + inheritedPosition.z + positionOffset.z,
        };
        TransformPosition(&center);
        if (mode == 14) {
            angle = NormalizeAngle(rotation.z);
        }
        Color tint = (anchorFlagsRaw & 0xe0000) ? secondaryColor : color;
        float outer, inner;
        SetStripRadii(this, outer, inner);
        float v = 0.0f;
        for (int i = 0; i < count; ++i) {
            SetStripPoint(vertices[0], angle, outer, center, tint,
                          spriteUvs[0].x + uvScroll.x, v + uvScroll.y);
            SetStripPoint(vertices[1], angle, inner, center, tint,
                          spriteUvs[1].x + uvScroll.x, v + uvScroll.y);
            angle = WrapAngle(angle + angleStep);
            v += vStep;
            vertices += 2;
        }
        return;
    }
    case 24:
    case 25: {
        int count = intVariables[0];
        float sweep = floatVariables[0];
        float angle = NormalizeAngle(floatVariables[3] - sweep * 0.5f);
        float angleStep = sweep / (float)(count - 1);
        float vStep = (float)intVariables[1] / (float)(count - 1);
        StripVertex* vertices = static_cast<StripVertex*>(customData);
        Color tint = (anchorFlagsRaw & 0xe0000) ? secondaryColor : color;
        float halfWidth = floatVariables[1] * 0.5f;
        float inner = floatVariables[2];
        float outer = inner;
        if (mode == 25) {
            inner -= halfWidth;
            outer += halfWidth;
            halfWidth = 0.0f;
        }
        float v = 0.0f;
        for (int i = 0; i < count; ++i) {
            Vec2 polar;
            polar.SetPolar(angle, inner);
            vertices[0].position.x = polar.x;
            vertices[0].position.y = halfWidth;
            vertices[0].position.z = polar.y;
            vertices[0].color = tint;
            vertices[0].u = spriteUvs[0].x + uvScroll.x;
            vertices[0].v = v + uvScroll.y;
            polar.SetPolar(angle, outer);
            vertices[1].position.x = polar.x;
            vertices[1].position.y = -halfWidth;
            vertices[1].position.z = polar.y;
            vertices[1].color = tint;
            vertices[1].u = spriteUvs[1].x + uvScroll.x;
            vertices[1].v = v + uvScroll.y;
            v += vStep;
            angle = WrapAngle(angle + angleStep);
            vertices += 2;
        }
        return;
    }
    }
}

} // namespace th18
