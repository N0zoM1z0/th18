#pragma once
#include "AnmManager.hpp"

namespace th18 {

// Partial camera/render-context layout established by the native
// projected-quad, clipping, and distance-color paths.
struct AnmRenderContext {
    D3DXVECTOR3 cameraPosition; // +0x00
    D3DXVECTOR3 targetPosition; // +0x0C (provisional name)
    D3DXVECTOR3 up; // +0x18
    unsigned char unknown024[0x30 - 0x24];
    D3DXVECTOR3 projectionReference; // +0x30
    D3DXVECTOR3 unknown03C;
    D3DXVECTOR3 unknown048;
    float fieldOfView; // +0x54
    int screenWidth, screenHeight;
    D3DXMATRIX view; // +0x60
    D3DXMATRIX projection; // +0xA0
    D3DVIEWPORT9 projectionViewport; // +0xE0
    int viewportMode; // +0xF8
    Vec2 drawOffset; // +0xFC
    struct { int x, y; } clipOffset; // +0x104, converted to float when applying camera
    D3DVIEWPORT9 viewport; // +0x10C
    D3DVIEWPORT9 gameViewport; // +0x124
    unsigned char unknown13C[0x148 - 0x13C];
    float fogStart, fogEnd;
    float fogBlue, fogGreen, fogRed;
    float unknown15C;
    AnmVm::Color fogColor;
};
static_assert(sizeof(AnmRenderContext) == 0x164, "Render context extent");
static_assert(offsetof(AnmRenderContext, fieldOfView) == 0x54, "Camera FOV");
static_assert(offsetof(AnmRenderContext, view) == 0x60, "View matrix");
static_assert(offsetof(AnmRenderContext, viewport) == 0x10C, "Clip viewport");
static_assert(offsetof(AnmRenderContext, fogColor) == 0x160, "Fog color");

void __stdcall BuildAnmCameraMatrices(AnmRenderContext* context); // 0x00454950
float CameraTangent(float angle); // 0x00456240, native LTCG XMM convention
void __stdcall SetAnmCameraTransforms(const AnmRenderContext* context); // 0x004548E0

int __fastcall DrawCenteredCamera(void* argument);
int __fastcall DrawShiftedLayer20(void* argument);
int __fastcall DrawShiftedLayer23(void* argument);
int __fastcall DrawFullScreenLayer24(void* argument);
int __fastcall DrawFullScreenLayer37(void* argument);
int __fastcall DrawGameAreaLayer28(void* argument);
int __fastcall DrawGameAreaLayer29(void* argument);
int __fastcall DrawGameAreaLayer41(void* argument);
int __fastcall DrawGameAreaLayer41Again(void* argument);

void __stdcall SetGameAreaCamera(void* unused); // 0x0041B3B0
extern AnmRenderContext* g_AnmRenderContext; // 0x004CD5DC
extern SpriteVertex g_AnmQuad[4]; // 0x00570520
int __stdcall CalculateProjectedQuad(AnmVm* vm); // 0x0047F090

} // namespace th18
