#pragma once

#include <windows.h>
#include <d3d9.h>
#include <stddef.h>

namespace th18 {

// Shared GDI DIB section used to rasterize text before uploading it to D3D.
struct TextHelper {
    unsigned char randomBytes[256]; // +0x000
    D3DFORMAT format;
    int width;
    int height;
    unsigned int imageSize;
    int pitch;
    HDC dc;
    HGDIOBJ oldBitmap;
    HBITMAP bitmap;
    void* buffer;

    bool ReleaseBuffer(); // 0x0046FE00
};

static_assert(offsetof(TextHelper, format) == 0x100, "Text helper format offset");
static_assert(offsetof(TextHelper, dc) == 0x114, "Text helper DC offset");
static_assert(offsetof(TextHelper, buffer) == 0x120, "Text helper pixel buffer offset");

extern TextHelper g_TextHelper; // 0x004CD9B0

struct TextFormatInfo {
    D3DFORMAT format;
    int bitCount;
    DWORD alphaMask, redMask, greenMask, blueMask;
};

extern TextFormatInfo g_TextFormatInfo[7]; // 0x004C9AD0
bool __stdcall AllocateTextBuffer(int width, int height, D3DFORMAT format); // 0x0046FE80

extern HFONT g_TextFontDefault; // 0x00570928
extern HFONT g_TextFont8;
extern HFONT g_TextFont0;
extern HFONT g_TextFont1;
extern HFONT g_TextFont2;
extern HFONT g_TextFont3;
extern HFONT g_TextFont4;
extern HFONT g_TextFont5;
extern HFONT g_TextFont6;
extern HFONT g_TextFont7;
extern HFONT g_TextFont10;
extern HFONT g_TextFont11;
void InitializeTextFonts(); // 0x004704C0

extern int g_MeiryoAvailable; // 0x00570958
int CALLBACK FindMeiryo(const LOGFONTA* font, const TEXTMETRICA* metric, DWORD type, LPARAM param); // 0x00470470

bool __stdcall BleedTextColor(unsigned int rows); // 0x00470010
bool __stdcall InvertTextAlpha(int rows, int y); // 0x004703A0
void __stdcall DrawTextToTexture(RECT* destination, int x, int fontHeight,
                                 COLORREF color, COLORREF shadow, const char* text,
                                 IDirect3DTexture9* texture, int fontId,
                                 int spacing, int outline); // 0x00470A40

} // namespace th18
