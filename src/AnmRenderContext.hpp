#pragma once
#include "AnmManager.hpp"

namespace th18 {

// Partial camera/render-context layout established by the native
// projected-quad, clipping, and distance-color paths.
struct AnmRenderContext {
    D3DXVECTOR3 cameraPosition; // +0x00
    unsigned char unknown00C[0x30 - 0xC];
    D3DXVECTOR3 projectionReference; // +0x30
    unsigned char unknown03C[0x60 - 0x3C];
    D3DXMATRIX view; // +0x60
    D3DXMATRIX projection; // +0xA0
    D3DVIEWPORT9 projectionViewport; // +0xE0
    unsigned char unknown0F8[4];
    Vec2 drawOffset; // +0xFC
    unsigned char unknown104[8];
    D3DVIEWPORT9 viewport; // +0x10C
    unsigned char unknown124[0x148 - 0x124];
    float fogStart, fogEnd;
    float fogBlue, fogGreen, fogRed;
    float unknown15C;
    AnmVm::Color fogColor;
};
static_assert(offsetof(AnmRenderContext, view) == 0x60, "View matrix");
static_assert(offsetof(AnmRenderContext, viewport) == 0x10C, "Clip viewport");
static_assert(offsetof(AnmRenderContext, fogColor) == 0x160, "Fog color");

void __stdcall SetAnmCameraTransforms(const AnmRenderContext* context); // 0x004548E0

extern AnmRenderContext* g_AnmRenderContext; // 0x004CD5DC
extern SpriteVertex g_AnmQuad[4]; // 0x00570520
int __stdcall CalculateProjectedQuad(AnmVm* vm); // 0x0047F090

} // namespace th18
