// Global graphics supervisor at 0x004CCDF0. Only members used by maintained
// source are declared; the layout is provisional.
#pragma once

#include <d3d9.h>
#include <stddef.h>
#include "AnmRenderContext.hpp"

namespace th18 {

struct Supervisor {
    unsigned char unknown000[0x8];
    IDirect3DDevice9* device; // +0x008
    unsigned char unknown00C[0xF4 - 0xC];
    D3DPRESENT_PARAMETERS presentParameters; // +0x0F4
    unsigned char unknown12C[0x1B0 - 0x12C];
    IDirect3DSurface9* captureSource; // +0x1B0
    IDirect3DSurface9* backBuffer; // +0x1B4
    unsigned char unknown1B8[0x25C - 0x1B8];
    AnmRenderContext cameras[4]; // +0x25C
    AnmRenderContext* activeCamera; // +0x7EC
    int activeCameraMode; // +0x7F0
    unsigned char unknown7F4[0x834 - 0x7F4];
    unsigned int resourceWaitFlags; // +0x834
    unsigned char unknown838[0xB28 - 0x838];
    int fogEnabled; // +0xB28
    int zWriteEnabled; // +0xB2C

    void InitializeCameras(); // 0x00454B20
    HRESULT EnableFog(); // 0x00454760
    HRESULT DisableFog(); // 0x004547A0
    HRESULT EnableZWrite(); // 0x004547E0
    HRESULT DisableZWrite(); // 0x00454820
};

static_assert(offsetof(Supervisor, cameras) == 0x25C, "Camera array");
static_assert(offsetof(Supervisor, resourceWaitFlags) == 0x834, "Resource wait flags");
static_assert(offsetof(Supervisor, zWriteEnabled) == 0xB2C, "Z-write cache");
static_assert(offsetof(Supervisor, presentParameters) == 0xF4, "Presentation parameter offset");
static_assert(offsetof(Supervisor, backBuffer) == 0x1B4, "Back buffer offset");

extern Supervisor g_Supervisor; // 0x004CCDF0

} // namespace th18
