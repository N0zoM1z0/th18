#pragma once

#include <stddef.h>

namespace th18 {

// Version 8 ANM archive records. Only fields used by the recovered
// texture and preload routines are named; offsets are relative to the entry.
struct AnmFileEntry {
    int version;
    unsigned short spriteCount, scriptCount;
    short unknown08;
    unsigned short width, height, format;
    unsigned int nameOffset;
    short sourceX, sourceY;
    unsigned char unknown18[4];
    unsigned int textureOffset;
    unsigned char hasData, unknown21, lowResolution, unknown23;
    unsigned int nextOffset;
    unsigned char unknown28[0x40 - 0x28];
    unsigned int offsets[1];

    AnmFileEntry* Next()
    {
        return nextOffset ? reinterpret_cast<AnmFileEntry*>(
            reinterpret_cast<char*>(this) + nextOffset) : 0;
    }

    const char* Name() const
    {
        return reinterpret_cast<const char*>(this) + nameOffset;
    }
};
static_assert(offsetof(AnmFileEntry, offsets) == 0x40, "ANM entry header");
static_assert(offsetof(AnmFileEntry, lowResolution) == 0x22, "ANM resolution flag");

struct AnmFileSprite {
    int index;
    float x, y, width, height;
};
struct AnmFileScriptOffset {
    int id;
    unsigned int offset;
};
static_assert(sizeof(AnmFileSprite) == 20, "ANM file sprite extent");
static_assert(sizeof(AnmFileScriptOffset) == 8, "ANM script offset record");

struct AnmTextureData {
    char magic[4];
    unsigned short unknown04;
    short format, width, height;
    unsigned int dataSize;
    unsigned char pixels[1];
};
static_assert(offsetof(AnmTextureData, pixels) == 0x10, "ANM embedded pixel data");

} // namespace th18
