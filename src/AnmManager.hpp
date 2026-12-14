// ANM (sprite/animation) manager. Only the members used by maintained source
// are declared; padding names carry their offsets. Layout is provisional.
#pragma once

#include <d3d9.h>

namespace th18 {

struct AnmTexture {
    IDirect3DTexture9* texture; // +0x00
    unsigned char unknown04[0x14];
};

struct AnmLoaded {
    unsigned char unknown000[0x124];
    AnmTexture* textures; // +0x124
};

// A pending copy of a back-buffer rectangle into an ANM texture.
struct AnmSurfaceCopy {
    int anmSlot;      // +0x00, negative when unused
    int textureIndex; // +0x04
    int srcX, srcY, srcWidth, srcHeight; // +0x08
    int dstX, dstY, dstWidth, dstHeight; // +0x18
};

struct AnmManager {
    unsigned char unknown0000000[0x20];
    AnmSurfaceCopy surfaceCopies[4]; // +0x20
    unsigned char unknown00000C0[0x312072C - 0xC0];
    AnmLoaded* loaded[1]; // +0x312072C, length unknown

    void FlushSprites(); // 0x0047E730
};

extern AnmManager* g_AnmManager; // 0x0051F65C

} // namespace th18
