// Global graphics supervisor at 0x004CCDF0. Only members used by maintained
// source are declared; the layout is provisional.
#pragma once

#include <d3d9.h>

namespace th18 {

struct Supervisor {
    unsigned char unknown000[0x8];
    IDirect3DDevice9* device; // +0x008
    unsigned char unknown00C[0x1B4 - 0xC];
    IDirect3DSurface9* backBuffer; // +0x1B4
};

extern Supervisor g_Supervisor; // 0x004CCDF0

} // namespace th18
