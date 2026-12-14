#pragma once

#include <stddef.h>
#include <d3dx9math.h>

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
    unsigned int unknown0 : 2;
    unsigned int rotationDirty : 1;
    unsigned int scaleDirty : 1;
    unsigned int unknown4 : 18;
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
    unsigned char unknown000[0x18];
    int renderMode; // +0x18
    int anmSlot; // +0x1C
    unsigned char unknown020[4];
    int spriteId; // +0x24
    unsigned char unknown028[0x30 - 0x28];
    Vec3 position; // +0x30
    Vec3 rotation; // +0x3C
    Vec3 angularVelocity; // +0x48
    Vec2 scale; // +0x54
    Vec2 secondaryScale; // +0x5C
    Vec2 scaleVelocity; // +0x64
    unsigned char unknown06C[0x74 - 0x6C];
    Vec2 spriteSize; // +0x74
    Vec2 uvScroll; // +0x7C
    Vec2 anchorOffset; // +0x84
    unsigned char unknown08C[0x140 - 0x8C];
    // Fade channel interpolation state; exact role of individual counters is provisional.
    struct {
        int startAlpha, endAlpha;
        int currentFrame, fractionalFrame;
        int unknown10;
        int previousFrame, elapsedFrames, subframe;
        int timerValue;
        unsigned int timerFlags;
        int duration, interpolationMode;
    } alphaInterpolation; // +0x140
    unsigned char unknown170[0x3AC - 0x170];
    Vec2 spriteUvs[4]; // +0x3AC
    Vec2 uvScrollVelocity; // +0x3CC
    D3DXMATRIX spriteMatrix; // +0x3D4
    D3DXMATRIX worldMatrix; // +0x414
    D3DXMATRIX textureMatrix; // +0x454
    unsigned char unknown494[0x4E4 - 0x494];
    Vec3 positionOffset; // +0x4E4
    unsigned char unknown4F0[0x534 - 0x4F0];
    AnmVmAnchorFlags anchorFlags; // +0x534
    AnmVmRenderFlags renderFlags; // +0x538
    unsigned char unknown53C[0x5BC - 0x53C];
    AnmVm* transformParent; // +0x5BC
    AnmVm* parent; // +0x5C0
    unsigned char unknown5C4[0x5F0 - 0x5C4];
    Vec3 inheritedPosition; // +0x5F0
    unsigned char unknown5FC[4];
    Vec3 combinedRotation; // +0x600

    void SetSprite(int sprite); // 0x00488FA0
    void SetInheritedPosition(const Vec3* position); // 0x00406730
    void SetRenderMode(int mode); // 0x004066B0
    void StartAlphaInterpolation(int duration, int mode, unsigned char start, unsigned char end); // 0x00406630
    void UpdateMotion(); // 0x0047BCE0
    Vec3* GetRotation(); // 0x004097D0

    Vec3* GetPosition(Vec3* result); // 0x004065A0
    Vec3* TransformPosition(Vec3* result); // 0x004063D0
};

static_assert(offsetof(AnmVm, anchorFlags) == 0x534, "ANM anchor flags offset");
static_assert(offsetof(AnmVm, renderFlags) == 0x538, "ANM render flags offset");
static_assert(offsetof(AnmVm, rotation) + offsetof(Vec3, z) == 0x44, "ANM Z rotation offset");
static_assert(offsetof(AnmVm, transformParent) == 0x5BC, "ANM transform parent offset");
static_assert(offsetof(AnmVm, parent) == 0x5C0, "ANM parent offset");
static_assert(offsetof(AnmVm, spriteUvs) == 0x3AC, "ANM sprite UV offset");
static_assert(offsetof(AnmVm, spriteMatrix) == 0x3D4, "ANM sprite matrix offset");
static_assert(offsetof(AnmVm, textureMatrix) == 0x454, "ANM texture matrix offset");
static_assert(offsetof(AnmVm, alphaInterpolation) == 0x140, "ANM alpha interpolation offset");
static_assert(offsetof(AnmVm, combinedRotation) == 0x600, "ANM composed rotation offset");
static_assert(offsetof(AnmVm, inheritedPosition) == 0x5F0, "ANM position offset");

extern float g_QuadAnchorX[3][4]; // 0x004CDB00
extern float g_QuadAnchorY[3][4]; // 0x004CDB30
extern float g_AnmGameSpeed; // 0x004CCBF0
extern float g_ResolutionScale; // 0x0056ACA0

void __stdcall CalculateQuadCorners(AnmVm* vm, Vec3* topLeft, Vec3* topRight,
                                    Vec3* bottomLeft, Vec3* bottomRight); // 0x0047E8F0

void __stdcall CalculateRotatedQuadCorners(AnmVm* vm, Vec3* topLeft, Vec3* topRight,
                                           Vec3* bottomLeft, Vec3* bottomRight); // 0x0047ED50

} // namespace th18
