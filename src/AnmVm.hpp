#pragma once

#include <stddef.h>
#include <d3dx9math.h>
#include "Vector.hpp"
#include "Interpolation.hpp"
#include "AngleInterpolator.hpp"

namespace th18 {

struct AnmVm;
struct AnmLoaded;

// The script interpolation helpers use a three-byte BGR value, not
// a packed ARGB color. The fourth byte is intentionally not copied.
struct AnmRgb {
    unsigned char blue, green, red;
    AnmRgb(unsigned char red, unsigned char green, unsigned char blue); // 0x0047D870
};
static_assert(sizeof(AnmRgb) == 3, "ANM interpolation RGB extent");
struct AnmVmNode {
    AnmVm* vm;
    AnmVmNode* next;
    AnmVmNode* previous;
    AnmVmNode* unknown0C;

    void Init(AnmVm* owner)
    {
        vm = owner;
        next = NULL;
        previous = NULL;
        unknown0C = NULL;
    }
};

struct AnmVmAnchorFlags {
    unsigned int visible : 1;
    unsigned int hierarchyEnabled : 1;
    unsigned int rotationDirty : 1;
    unsigned int scaleDirty : 1;
    unsigned int uvScaleDirty : 1;
    unsigned int blendMode : 4;
    unsigned int unknown9 : 1;
    unsigned int interpolatePositionOffset : 1;
    unsigned int unknown11 : 2;
    unsigned int unknown13 : 9;
    unsigned int anchorX : 2;
    unsigned int anchorY : 2;
    unsigned int primitiveMode : 5;
    unsigned int unknown31 : 1;
};

struct AnmVmRenderFlags {
    unsigned int unknown0 : 7;
    unsigned int pendingDeletion : 1;
    unsigned int unknown8Flag : 1;
    unsigned int unknown9 : 3;
    unsigned int activeScript : 1;
    unsigned int unknown13 : 1;
    unsigned int textNoOutline : 1;
    unsigned int unknown15 : 1;
    unsigned int freezesWithWorld : 1;
    unsigned int freezesAfterFirstRun : 1;
    unsigned int ignoreParentScale : 1;
    unsigned int unknown19 : 1;
    unsigned int coordinateMode : 2;
    unsigned int resolutionMode : 3;
    unsigned int rotateWithParent : 1;
    unsigned int unknown26 : 2;
    unsigned int preventDeletion : 1;
    unsigned int unknown29 : 3;
};

// Only the members used by quad geometry and position composition are mapped.
struct AnmVm {
    FrameTimer interruptReturnTime;
    int interruptReturnOffset;
    int renderMode; // +0x18
    int anmSlot; // +0x1C
    int spriteAnmSlot; // +0x20
    int spriteId; // +0x24
    int scriptIndex;
    int instructionOffset;
    Vec3 position; // +0x30
    Vec3 rotation; // +0x3C
    Vec3 angularVelocity; // +0x48
    Vec2 scale; // +0x54
    Vec2 secondaryScale; // +0x5C
    Vec2 scaleVelocity; // +0x64
    Vec2 uvScale; // +0x6C
    Vec2 spriteSize; // +0x74
    Vec2 uvScroll; // +0x7C
    Vec2 anchorOffset; // +0x84
    unsigned char unknown08C[4];
    Vec3Interpolator positionInterpolation; // +0x90
    Int3Interpolator colorInterpolation; // +0xE8
    IntInterpolator alphaInterpolation; // +0x140
    Vec3Interpolator rotationInterpolation; // +0x170
    AngleInterpolator angleInterpolation; // +0x1C8
    Vec2Interpolator scaleInterpolation; // +0x1F8
    Vec2Interpolator secondaryScaleInterpolation; // +0x23C
    Vec2Interpolator uvScaleInterpolation; // +0x280
    Int3Interpolator secondaryColorInterpolation; // +0x2C4
    IntInterpolator secondaryAlphaInterpolation; // +0x31C
    FloatInterpolator uScrollInterpolation; // +0x34C
    FloatInterpolator vScrollInterpolation; // +0x37C
    Vec2 spriteUvs[4]; // +0x3AC
    Vec2 uvScrollVelocity; // +0x3CC
    D3DXMATRIX spriteMatrix; // +0x3D4
    D3DXMATRIX worldMatrix; // +0x414
    D3DXMATRIX textureMatrix; // +0x454
    int interrupt; // +0x494
    int spriteSetFrame; // +0x498
    unsigned char unknown49C[4];
    short scriptId; // +0x4A0
    unsigned char unknown4A2[2];
    int intVariables[4]; // +0x4A4
    float floatVariables[7]; // +0x4B4
    int additionalIntVariables[2]; // +0x4D0
    float randomScaleOne; // +0x4D8
    float randomScalePi;
    int textureCycles;
    Vec3 positionOffset; // +0x4E4
    Vec3 drawnCorners[4]; // +0x4F0
    int createMode; // +0x520
    union Color {
        D3DCOLOR packed;
        struct {
            unsigned char blue, green, red, alpha;
        };
    };
    Color color, secondaryColor; // +0x524, +0x528
    Color composedColor; // +0x52C
    unsigned char unknown530[4];
    union {
        AnmVmAnchorFlags anchorFlags; // +0x534
        unsigned int anchorFlagsRaw;
        unsigned short anchorFlagsLow;
    };
    union {
        AnmVmRenderFlags renderFlags; // +0x538
        unsigned int renderFlagsRaw;
    };
    float unknown53C, unknown540;
    unsigned int id; // +0x544
    unsigned int poolIndex; // +0x548
    FrameTimer scriptTime; // +0x54C
    FrameTimer elapsedTime; // +0x560
    AnmVmNode globalNode; // +0x574
    AnmVmNode parentNode; // +0x584
    AnmVmNode childList; // +0x594
    AnmVmNode deleteNode; // +0x5A4
    void* unknown5B4;
    void* unknown5B8;
    AnmVm* transformParent; // +0x5BC
    AnmVm* parent; // +0x5C0
    float timeSlowdown; // +0x5C4
    void* customData; // +0x5C8
    unsigned int customDataSize;
    int postTickCallback; // +0x5D0
    int tickCallback; // +0x5D4
    int drawCallback; // +0x5D8
    int releaseCallback; // +0x5DC
    int interruptCallback; // +0x5E0
    int unknown5E4, unknown5E8;
    int spriteCallback; // +0x5EC
    Vec3 inheritedPosition; // +0x5F0
    unsigned char unknown5FC[4];
    Vec3 combinedRotation; // +0x600

    AnmVm(); // 0x0041B760 (optimized constructor)
    ~AnmVm() noexcept(false) { ReleaseCustomData(); }

    void AllocateCustomData(unsigned int size); // 0x00405D40
    void ReleaseCustomData(); // 0x0041B6F0
    int InitializeRing(); // 0x004832F0
    int UpdateRing(); // 0x00483560
    AnmLoaded* GetLoadedFile(); // 0x004894D0
    float ReadFloatOperand(float operand); // 0x00477EA0 (private LTCG float ABI)
    int ReadIntOperand(int operand); // 0x004781E0
    float* ResolveFloatOperand(float* operand, unsigned short variableMask, int argument); // 0x00478340
    int* ResolveIntOperand(int* operand, unsigned short variableMask, int unused); // 0x00478480
    void GetQuadCorners(Vec3* corners); // 0x00481D20
    float GetTimeSlowdown(); // 0x00405BB0
    float GetScaledSpriteWidth() const; // 0x0043A250
    float GetScaledSpriteHeight() const; // 0x0043A260
    int DrawCustomLines(); // 0x00406090
    void UpdateStripVertices(); // 0x0047BEF0
    int RunScript(); // 0x00478580
    void Reset(); // 0x0041B430
    void InterruptSelf(int interrupt); // 0x00412F20
    void EnableHierarchy(); // 0x00488EF0
    void DisableHierarchy(); // 0x00488F20
    AnmVm* FindChild(int script, int occurrence); // 0x004890B0
    void SetSprite(int sprite); // 0x00488FA0
    void SetInheritedPosition(const Vec3* position); // 0x00406730
    void SetRenderMode(int mode); // 0x004066B0
    void StartColorInterpolation(int duration, int mode, const AnmRgb& start, const AnmRgb& end); // 0x0047D790
    void StartSecondaryColorInterpolation(int duration, int mode, const AnmRgb& start, const AnmRgb& end); // 0x0047D690
    void StartScaleInterpolation(int duration, int mode, const Vec2& start, const Vec2& end); // 0x004614B0
    void StartSecondaryScaleInterpolation(int duration, int mode, const Vec2& start, const Vec2& end); // 0x0047D580
    void StartUvScaleInterpolation(int duration, int mode, const Vec2& start, const Vec2& end); // 0x0047D500
    void StartSecondaryAlphaInterpolation(int duration, int mode, unsigned char start, unsigned char end); // 0x0047D600
    void StartAlphaInterpolation(int duration, int mode, unsigned char start, unsigned char end); // 0x00406630
    void UpdateInterpolators(); // 0x0047C750
    void UpdateMotion(); // 0x0047BCE0
    void SetScaleVelocity(float x, float y); // 0x0047D8B0
    void SetAngularVelocity(float x, float y, float z); // 0x0047D8D0
    Vec3* GetRotation(); // 0x004097D0

    Vec3* GetPosition(Vec3* result); // 0x004065A0
    Vec3* TransformPosition(Vec3* result); // 0x004063D0
};

static_assert(offsetof(AnmVm, drawnCorners) == 0x4F0, "Cached drawn corners");
static_assert(offsetof(AnmVm, composedColor) == 0x52C, "Composed color");
static_assert(sizeof(AnmVm) == 0x60C, "ANM VM extent");
static_assert(offsetof(AnmVm, id) == 0x544, "ANM VM id");
static_assert(offsetof(AnmVm, poolIndex) == 0x548, "ANM pool index");
static_assert(offsetof(AnmVm, scriptTime) == 0x54C, "ANM script timer");
static_assert(offsetof(AnmVm, globalNode) == 0x574, "ANM global node");
static_assert(offsetof(AnmVm, deleteNode) == 0x5A4, "ANM delete node");
static_assert(offsetof(AnmVm, childList) == 0x594, "ANM child list");
static_assert(offsetof(AnmVm, anchorFlags) == 0x534, "ANM anchor flags offset");
static_assert(offsetof(AnmVm, renderFlags) == 0x538, "ANM render flags offset");
static_assert(offsetof(AnmVm, rotation) + offsetof(Vec3, z) == 0x44, "ANM Z rotation offset");
static_assert(offsetof(AnmVm, transformParent) == 0x5BC, "ANM transform parent offset");
static_assert(offsetof(AnmVm, parent) == 0x5C0, "ANM parent offset");
static_assert(offsetof(AnmVm, spriteUvs) == 0x3AC, "ANM sprite UV offset");
static_assert(offsetof(AnmVm, spriteMatrix) == 0x3D4, "ANM sprite matrix offset");
static_assert(offsetof(AnmVm, textureMatrix) == 0x454, "ANM texture matrix offset");
static_assert(offsetof(AnmVm, positionInterpolation) == 0x90, "ANM position interpolation offset");
static_assert(offsetof(AnmVm, angleInterpolation) == 0x1C8, "ANM angle interpolation offset");
static_assert(offsetof(AnmVm, uvScaleInterpolation) == 0x280, "ANM UV interpolation offset");
static_assert(offsetof(AnmVm, vScrollInterpolation) == 0x37C, "ANM scroll interpolation offset");
static_assert(offsetof(AnmVm, color) == 0x524, "ANM color offset");
static_assert(offsetof(AnmVm, alphaInterpolation) == 0x140, "ANM alpha interpolation offset");
static_assert(offsetof(AnmVm, combinedRotation) == 0x600, "ANM composed rotation offset");
static_assert(offsetof(AnmVm, inheritedPosition) == 0x5F0, "ANM position offset");

extern float g_QuadAnchorX[3][4]; // 0x004CDB00
extern float g_QuadAnchorY[3][4]; // 0x004CDB30
extern float g_AnmGameSpeed; // 0x004CCBF0
void SetAnmGameSpeed(float& state, float value); // 0x0043A200
extern float g_ResolutionScale; // 0x0056ACA0

void __fastcall NormalizeTexturePoint(Vec2* destination, const Vec3* pixel); // 0x00478540

void __stdcall CalculateQuadCorners(AnmVm* vm, Vec3* topLeft, Vec3* topRight,
                                    Vec3* bottomLeft, Vec3* bottomRight); // 0x0047E8F0

void __stdcall CalculateRotatedQuadCorners(AnmVm* vm, Vec3* topLeft, Vec3* topRight,
                                           Vec3* bottomLeft, Vec3* bottomRight); // 0x0047ED50

} // namespace th18
