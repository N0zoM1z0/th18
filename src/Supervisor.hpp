// Global graphics supervisor at 0x004CCDF0. Only members used by maintained
// source are declared; the layout is provisional.
#pragma once

#include <d3d9.h>
#include <stddef.h>

namespace th18 {

struct Supervisor {
    unsigned char unknown000[0x8];
    IDirect3DDevice9* device; // +0x008
    unsigned char unknown00C[0xF4 - 0xC];
    D3DPRESENT_PARAMETERS presentParameters; // +0x0F4
    unsigned char unknown12C[0x1B4 - 0x12C];
    IDirect3DSurface9* backBuffer; // +0x1B4
};

static_assert(offsetof(Supervisor, presentParameters) == 0xF4, "Presentation parameter offset");
static_assert(offsetof(Supervisor, backBuffer) == 0x1B4, "Back buffer offset");

extern Supervisor g_Supervisor; // 0x004CCDF0

} // namespace th18
