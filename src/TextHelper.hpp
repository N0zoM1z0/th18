#pragma once

#include <windows.h>
#include <d3d9.h>

namespace th18 {

// Shared GDI DIB section used to rasterize text before uploading it to D3D.
struct TextHelper {
    D3DFORMAT format;
    int width;
    int height;
    unsigned int imageSize;
    int pitch;
    HDC dc;
    HGDIOBJ oldBitmap;
    HBITMAP bitmap;
    void* buffer;
};

extern TextHelper g_TextHelper; // 0x004CDAB0

bool __stdcall BleedTextColor(unsigned int rows); // 0x00470010
bool __stdcall InvertTextAlpha(int rows, int y); // 0x004703A0
void __stdcall DrawTextToTexture(RECT* destination, int x, int fontHeight,
                                 COLORREF color, COLORREF shadow, const char* text,
                                 IDirect3DTexture9* texture, int fontId,
                                 int spacing, int outline); // 0x00470A40

} // namespace th18
