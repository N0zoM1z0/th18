#include "TextHelper.hpp"

#include <d3dx9.h>
#include <stdlib.h>
#include <string.h>

namespace th18 {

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

// 0x00470A40
void __stdcall DrawTextToTexture(RECT* destination, int x, int fontHeight,
                                 COLORREF color, COLORREF shadow, const char* text,
                                 IDirect3DTexture9* texture, int fontId,
                                 int spacing, int outline)
{
    HFONT font;
    switch (fontId) {
    case 8: font = g_TextFont8; break;
    case 0: font = g_TextFont0; break;
    case 2: font = g_TextFont2; break;
    case 1: font = g_TextFont1; break;
    case 3: font = g_TextFont3; break;
    case 4: font = g_TextFont4; break;
    case 6: font = g_TextFont6; break;
    case 5: font = g_TextFont5; break;
    case 7: font = g_TextFont7; break;
    case 10: font = g_TextFont10; break;
    case 11: font = g_TextFont11; break;
    default: font = g_TextFontDefault; break;
    }

    memset(g_TextHelper.buffer, 0, g_TextHelper.imageSize);
    HDC dc = g_TextHelper.dc;
    HGDIOBJ oldFont = SelectObject(dc, font);
    int rows = (fontHeight < 17 ? 17 : fontHeight) * 2 + 12;
    InvertTextAlpha(rows, 0);
    SetBkMode(dc, TRANSPARENT);
    int length = (int)strlen(text);
    if (spacing == 0) {
        x += 2;
        if (outline) {
            SetTextColor(dc, shadow);
            TextOutA(dc, x + 1, 1, text, length);
            TextOutA(dc, x - 1, 1, text, length);
            TextOutA(dc, x + 1, 3, text, length);
            TextOutA(dc, x - 1, 3, text, length);
            TextOutA(dc, x + 2, 2, text, length);
            TextOutA(dc, x - 2, 2, text, length);
            TextOutA(dc, x, 0, text, length);
            TextOutA(dc, x, 4, text, length);
        }
        SetTextColor(dc, color);
        TextOutA(dc, x, 2, text, length);
    } else {
        char glyph[3];
        glyph[2] = 0;
        for (int i = 0; i < length; i += 2) {
            glyph[0] = text[i];
            glyph[1] = text[i + 1];
            if (outline) {
                SetTextColor(dc, shadow);
                TextOutA(dc, x + 2, 4, glyph, 2);
                TextOutA(dc, x - 2, 4, glyph, 2);
                TextOutA(dc, x + 2, 0, glyph, 2);
                TextOutA(dc, x - 2, 0, glyph, 2);
            }
            SetTextColor(dc, color);
            TextOutA(dc, x, 2, glyph, 2);
            x += spacing;
        }
    }

    SelectObject(dc, oldFont);
    InvertTextAlpha(rows, 0);

    // Spread alpha into transparent 4444 pixels using the original image.
    unsigned short* pixels = static_cast<unsigned short*>(g_TextHelper.buffer);
    if (g_TextHelper.format == D3DFMT_A4R4G4B4) {
        unsigned short* copy = static_cast<unsigned short*>(
            malloc(rows * g_TextHelper.width * 2 + 1));
        memcpy(copy, pixels, rows * g_TextHelper.width * 2);
        int width = g_TextHelper.width;
        int up = -width;
        int upRight = 1 - width;
        int upLeft = -1 - width;
        int downRight = width + 1;
        int downLeft = width - 1;
        unsigned short* source = copy + width;
        unsigned short* target = pixels + width;
        for (int i = 0; i < (rows - 2) * g_TextHelper.width; ++i, ++source, ++target) {
            if (*source < 0x1000 && i % g_TextHelper.width != 0) {
                unsigned int alpha = (source[up] >> 12) + (source[width] >> 12)
                                   + (source[-1] >> 12) + (source[1] >> 12);
                alpha = alpha * 2 + (source[downLeft] >> 12) + (source[downRight] >> 12)
                                  + (source[upLeft] >> 12) + (source[upRight] >> 12);
                *target = (unsigned short)((*target & 0xfff) | ((alpha / 14) << 12));
            }
        }
        if (copy != NULL) {
            free(copy);
        }
    }

    BleedTextColor(rows);
    SelectObject(dc, oldFont);
    RECT source;
    source.left = 0;
    source.top = 0;
    source.right = destination->right - destination->left;
    source.bottom = destination->bottom - destination->top;
    if (source.right > 1024) {
        source.right = 1024;
    }
    if (g_MeiryoAvailable && fontId != 6 && fontId != 2) {
        source.top = 6;
        source.bottom += 6;
    }

    IDirect3DSurface9* surface;
    texture->GetSurfaceLevel(0, &surface);
    D3DXLoadSurfaceFromMemory(surface, NULL, destination, g_TextHelper.buffer,
                              g_TextHelper.format, g_TextHelper.pitch, NULL,
                              &source, D3DX_FILTER_NONE, 0);
    if (surface != NULL) {
        surface->Release();
    }
}

} // namespace th18
