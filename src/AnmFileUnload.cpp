#include "AnmManager.hpp"
#include <stdlib.h>

namespace th18 {

void AnmManager::UnloadFile(int slot)
{
    if (slot < 0) return;
    if ((unsigned int)slot >= 33) return;
    AnmLoaded** entry = &loaded[slot];
    AnmLoaded* file = *entry;
    if (!file) return;
    if (file->anmFile) {
        g_AnmManager->DeleteFileVms(file);
        for (int i = 0; i < file->numEntries; ++i) {
            AnmTexture* texture = &file->textures[i];
            if (texture->texture) {
                texture->texture->Release();
                texture->texture = NULL;
            }
            if (texture->fileData) {
                free(texture->fileData);
                texture->fileData = NULL;
            }
        }
        if (file->textures) {
            free(file->textures);
            file->textures = NULL;
        }
        if (file->sprites) {
            free(file->sprites);
            file->sprites = NULL;
        }
        if (file->scripts) {
            free(file->scripts);
            file->scripts = NULL;
        }
        if (file->unknown138) {
            free(file->unknown138);
            file->unknown138 = NULL;
        }
        if (file->anmFile) {
            free(file->anmFile);
            file->anmFile = NULL;
        }
        if (file->prototypes) {
            free(file->prototypes);
            file->prototypes = NULL;
        }
    }
    delete *entry;
    *entry = NULL;
}

} // namespace th18
