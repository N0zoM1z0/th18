#include "AnmManager.hpp"
#include "AnmFileFormat.hpp"
#include "AnmResourceMessages.hpp"
#include "ArchiveFile.hpp"
#include "DebugLog.hpp"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

namespace th18 {

int AnmLoaded::Preload(const char* path)
{
    char filenameBuffer[260];
    sprintf(filenameBuffer, "%s", path);
    AnmFileEntry* first = reinterpret_cast<AnmFileEntry*>(ReadGameFile(filenameBuffer, NULL, 0));
    if (!first) return -1;

    anmFile = first;
    strcpy(filename, path);

    int spriteCount = first->spriteCount;
    int scriptCount = first->scriptCount;
    int entryCount = 1;
    AnmFileEntry* entry = first;
    unsigned int nextOffset = entry->nextOffset;
    while (nextOffset) {
        entry = reinterpret_cast<AnmFileEntry*>(reinterpret_cast<char*>(entry) + nextOffset);
        ++entryCount;
        scriptCount += entry->scriptCount;
        spriteCount += entry->spriteCount;
        nextOffset = entry->nextOffset;
    }
    numEntries = entryCount;
    textures = static_cast<AnmTexture*>(malloc(entryCount * sizeof(AnmTexture)));
    memset(textures, 0, entryCount * sizeof(AnmTexture));
    sprites = static_cast<AnmLoadedSprite*>(malloc(spriteCount * sizeof(AnmLoadedSprite)));
    scripts = static_cast<AnmInstruction**>(malloc(scriptCount * sizeof(AnmInstruction*)));
    numScripts = scriptCount;
    numSprites = spriteCount;

    int index = 0;
    entry = first;
    for (;;) {
        if (!entry) {
            g_LogBuffer.PrintError(ANM_BAD_FILE);
            break;
        }
        if (entry->version != 8) {
            g_LogBuffer.PrintError(ANM_BAD_VERSION);
            break;
        }
        if (!entry->hasData) {
            const char* name = entry->Name();
            if (name[0] != '@') {
                char imagePath[260];
                sprintf(imagePath, "%s", name);
                unsigned int size;
                unsigned char* data = ReadGameFile(imagePath, &size, 1);
                if (!data) {
                    g_LogBuffer.PrintError(ANM_MISSING_TEXTURE, name);
                    break;
                }
                textures[index].fileSize = size;
                textures[index].fileData = data;
            }
        }
        nextOffset = entry->nextOffset;
        ++index;
        if (!nextOffset) {
            prototypes = static_cast<AnmVm*>(malloc(scriptCount * sizeof(AnmVm)));
            memset(prototypes, 0, scriptCount * sizeof(AnmVm));
            break;
        }
        entry = reinterpret_cast<AnmFileEntry*>(reinterpret_cast<char*>(entry) + nextOffset);
    }
    return 0;
}

} // namespace th18
