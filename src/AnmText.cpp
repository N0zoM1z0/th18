#include "AnmManager.hpp"
#include "AnmVm.hpp"
#include "TextHelper.hpp"

#include <stdarg.h>
#include <stdio.h>
#include <string.h>

namespace th18 {

extern const float g_TextFontHeights[12] = {
    16.5f, 16.5f, 16.5f, 16.5f, 20.5f, 20.5f,
    20.5f, 20.5f, 14.0f, 12.0f, 32.0f, 32.0f
};

// 0x00487140
void AnmManager::DrawFormattedText(AnmVm* vm, D3DCOLOR color, D3DCOLOR shadow,
                          int fontId, int x, int spacing, const char* format, ...)
{
    char buffer[128];
    RECT rect;
    va_list args;
    float fontHeight = g_TextFontHeights[fontId];
    va_start(args, format);
    vsprintf(buffer, format, args);
    va_end(args);

    AnmLoadedSprite* sprite = &g_AnmManager->loaded[vm->spriteAnmSlot]->sprites[vm->spriteId];
    for (int i = 0; i < 4; ++i) {
        (&rect.left)[i] = (int)sprite->pixelRect[i];
    }
    int textureId = sprite->textureId;
    IDirect3DTexture9* texture = loaded[textureId >> 8]->textures[textureId & 0xff].texture;
    spacing *= 2;
    x *= 2;
    int height = (int)fontHeight;
    if (height <= 0) {
        height = 17;
    }
    if (height > 8) {
        if (!vm->renderFlags.textNoOutline) {
            DrawTextToTexture(&rect, x, height, color, shadow, buffer, texture, fontId, spacing, 1);
        } else {
            DrawTextToTexture(&rect, x, height, color, 0, buffer, texture, fontId, spacing, 0);
        }
    }
    vm->anchorFlags.visible = 1;
}

// 0x00487270
void AnmManager::DrawTextRight(AnmVm* vm, D3DCOLOR color, D3DCOLOR shadow,
                               int fontId, int spacing, const char* format, ...)
{
    char buffer[1280];
    RECT rect;
    va_list args;
    float fontHeight = g_TextFontHeights[fontId];
    va_start(args, format);
    vsprintf(buffer, format, args);
    va_end(args);

    AnmLoadedSprite* sprite = &g_AnmManager->loaded[vm->spriteAnmSlot]->sprites[vm->spriteId];
    for (int i = 0; i < 4; ++i) {
        (&rect.left)[i] = (int)sprite->pixelRect[i];
    }
    size_t length = strlen(buffer);
    int textureId = sprite->textureId;
    IDirect3DTexture9* texture = loaded[textureId >> 8]->textures[textureId & 0xff].texture;
    spacing *= 2;
    int height = (int)fontHeight;
    if (height <= 0) {
        height = 17;
    }
    if (height > 8) {
        int x = (int)(sprite->spriteWidth - (fontHeight * 2.0f - 1.0f) * (float)length * 0.5f);
        if (!vm->renderFlags.textNoOutline) {
            DrawTextToTexture(&rect, x, height, color, shadow, buffer, texture, fontId, spacing, 1);
        } else {
            DrawTextToTexture(&rect, x, height, color, 0, buffer, texture, fontId, spacing, 0);
        }
    }
    vm->anchorFlags.visible = 1;
}

// 0x004873F0
void AnmManager::DrawTextCentered(AnmVm* vm, D3DCOLOR color, D3DCOLOR shadow,
                                  int fontId, int spacing, const char* format, ...)
{
    char buffer[1280];
    RECT rect;
    va_list args;
    float fontHeight = g_TextFontHeights[fontId];
    va_start(args, format);
    vsprintf(buffer, format, args);
    va_end(args);

    AnmLoadedSprite* sprite = &g_AnmManager->loaded[vm->spriteAnmSlot]->sprites[vm->spriteId];
    for (int i = 0; i < 4; ++i) {
        (&rect.left)[i] = (int)sprite->pixelRect[i];
    }
    size_t length = strlen(buffer);
    int textureId = sprite->textureId;
    IDirect3DTexture9* texture = loaded[textureId >> 8]->textures[textureId & 0xff].texture;
    spacing *= 2;
    int height = (int)fontHeight;
    if (height <= 0) {
        height = 17;
    }
    if (height > 8) {
        int x = (int)(sprite->spriteWidth * 0.5f - (fontHeight * 2.0f - 1.0f) * (float)length * 0.25f);
        if (!vm->renderFlags.textNoOutline) {
            DrawTextToTexture(&rect, x, height, color, shadow, buffer, texture, fontId, spacing, 1);
        } else {
            DrawTextToTexture(&rect, x, height, color, 0, buffer, texture, fontId, spacing, 0);
        }
    }
    vm->anchorFlags.visible = 1;
}

} // namespace th18
