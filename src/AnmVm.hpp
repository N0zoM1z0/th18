#pragma once

#include <stddef.h>

namespace th18 {

struct Vec2 {
    float x, y;
};

struct Vec3 {
    float x, y, z;

    Vec3& operator+=(const Vec3& rhs)
    {
        x += rhs.x;
        y += rhs.y;
        z += rhs.z;
        return *this;
    }
};

struct AnmVmAnchorFlags {
    unsigned int unknown0 : 22;
    unsigned int anchorX : 2;
    unsigned int anchorY : 2;
    unsigned int unknown26 : 6;
};

struct AnmVmRenderFlags {
    unsigned int unknown0 : 18;
    unsigned int ignoreParentScale : 1;
    unsigned int unknown19 : 1;
    unsigned int coordinateMode : 2;
    unsigned int resolutionMode : 3;
    unsigned int rotateWithParent : 1;
    unsigned int unknown26 : 6;
};

// Only the members used by quad geometry and position composition are mapped.
struct AnmVm {
    unsigned char unknown000[0x30];
    Vec3 position; // +0x30
    unsigned char unknown03C[0x44 - 0x3C];
    float rotationZ; // +0x44
    unsigned char unknown048[0x54 - 0x48];
    Vec2 scale; // +0x54
    Vec2 secondaryScale; // +0x5C
    unsigned char unknown064[0x74 - 0x64];
    Vec2 spriteSize; // +0x74
    unsigned char unknown07C[0x84 - 0x7C];
    Vec2 anchorOffset; // +0x84
    unsigned char unknown08C[0x4E4 - 0x8C];
    Vec3 positionOffset; // +0x4E4
    unsigned char unknown4F0[0x534 - 0x4F0];
    AnmVmAnchorFlags anchorFlags; // +0x534
    AnmVmRenderFlags renderFlags; // +0x538
    unsigned char unknown53C[0x5BC - 0x53C];
    AnmVm* transformParent; // +0x5BC
    AnmVm* parent; // +0x5C0
    unsigned char unknown5C4[0x5F0 - 0x5C4];
    Vec3 inheritedPosition; // +0x5F0

    Vec3* GetPosition(Vec3* result); // 0x004065A0
    Vec3* TransformPosition(Vec3* result); // 0x004063D0
};

static_assert(offsetof(AnmVm, anchorFlags) == 0x534, "ANM anchor flags offset");
static_assert(offsetof(AnmVm, renderFlags) == 0x538, "ANM render flags offset");
static_assert(offsetof(AnmVm, rotationZ) == 0x44, "ANM Z rotation offset");
static_assert(offsetof(AnmVm, transformParent) == 0x5BC, "ANM transform parent offset");
static_assert(offsetof(AnmVm, parent) == 0x5C0, "ANM parent offset");
static_assert(offsetof(AnmVm, inheritedPosition) == 0x5F0, "ANM position offset");

extern float g_QuadAnchorX[3][4]; // 0x004CDB00
extern float g_QuadAnchorY[3][4]; // 0x004CDB30
extern float g_ResolutionScale; // 0x0056ACA0

void __stdcall CalculateQuadCorners(AnmVm* vm, Vec3* topLeft, Vec3* topRight,
                                    Vec3* bottomLeft, Vec3* bottomRight); // 0x0047E8F0

} // namespace th18
