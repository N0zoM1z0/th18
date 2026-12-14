#include "AnmManager.hpp"
#include "AnmFileFormat.hpp"
#include "AnmInstruction.hpp"
#include "AnmResourceMessages.hpp"
#include "Supervisor.hpp"
#include "DebugLog.hpp"

namespace th18 {

extern int g_AnmFormatBytes[];
extern D3DFORMAT g_AnmTextureFormats[];
extern int g_RenderOriginX, g_RenderOriginY;

int AnmManager::LoadFileEntry(AnmLoaded* file, int entryIndex, int spriteBase,
                               int scriptBase, AnmFileEntry* entry)
{
    if (!entry) {
        g_LogBuffer.PrintError(ANM_BAD_FILE);
        return -1;
    }
    if (entry->version != 8) {
        g_LogBuffer.PrintError(ANM_BAD_VERSION);
        return -1;
    }

    AnmTexture* texture = &file->textures[entryIndex];
    texture->entry = entry;
    int bytes;
    if (!entry->hasData) {
        const char* name = entry->Name();
        if (name[0] == '@') {
            if (name[1] == 'R') {
                entry->width = (unsigned short)g_RenderOriginX;
                entry->height = (unsigned short)g_RenderOriginY;
                CreateRenderTargetTexture(texture, g_RenderOriginX, g_RenderOriginY);
                goto readSprites;
            }
            texture->flags &= ~1u;
            unsigned int width = entry->width;
            unsigned int height = entry->height;
            int format = entry->format;
            D3DXCreateTexture(g_Supervisor.device, width, height, 1, 0,
                g_AnmTextureFormats[format], D3DPOOL_MANAGED, &texture->texture);
            texture->bytesPerPixel = g_AnmFormatBytes[format];
            bytes = texture->bytesPerPixel * width * height;
        } else {
            bytes = CreateTextureFromImage(texture, entry->format,
                entryIndex * sizeof(AnmTexture), entry->width, entry->height,
                entry->sourceX, entry->sourceY);
            if (bytes < 0) {
                g_LogBuffer.PrintError(ANM_IMAGE_ERROR, name);
                return -1;
            }
        }
    } else {
        const AnmTextureData* data = reinterpret_cast<const AnmTextureData*>(
            reinterpret_cast<const char*>(entry) + entry->textureOffset);
        bytes = CreateTextureFromPixels(texture, data, entry->format, entry->width, entry->height);
        if (bytes < 0) {
            g_LogBuffer.PrintError(ANM_PIXELS_ERROR);
            return -1;
        }
    }
    file->textureBytes += bytes;

readSprites:
    D3DSURFACE_DESC desc;
    texture->texture->GetLevelDesc(0, &desc);
    unsigned int* offset = entry->offsets;
    for (int i = 0; i < entry->spriteCount; ++i, ++offset) {
        const AnmFileSprite* data = reinterpret_cast<const AnmFileSprite*>(
            reinterpret_cast<const char*>(entry) + *offset);
        float width = (float)desc.Width;
        float height = (float)desc.Height;
        float scaleX = width / (float)entry->width;
        float scaleY = height / (float)entry->height;
        AnmLoadedSprite& sprite = file->sprites[spriteBase + i];
        sprite.anmSlot = file->slot;
        sprite.textureIndex = entryIndex;
        sprite.textureId = (file->slot << 8) | entryIndex;
        sprite.pixelRect[0] = data->x * scaleX;
        sprite.pixelRect[1] = data->y * scaleY;
        sprite.pixelRect[2] = (data->width + data->x) * scaleX;
        sprite.pixelRect[3] = (data->height + data->y) * scaleY;
        sprite.bitmapHeight = height;
        sprite.bitmapWidth = width;
        sprite.pixelScaleX = scaleX;
        sprite.pixelScaleY = scaleY;
        sprite.uStart = sprite.pixelRect[0] / sprite.bitmapWidth;
        sprite.uEnd = sprite.pixelRect[2] / sprite.bitmapWidth;
        sprite.vStart = sprite.pixelRect[1] / sprite.bitmapHeight;
        sprite.vEnd = sprite.pixelRect[3] / sprite.bitmapHeight;
        sprite.spriteWidth = (sprite.pixelRect[2] - sprite.pixelRect[0]) / scaleX;
        sprite.spriteHeight = (sprite.pixelRect[3] - sprite.pixelRect[1]) / scaleY;
    }
    const AnmFileScriptOffset* script = reinterpret_cast<const AnmFileScriptOffset*>(offset);
    for (int i = 0; i < entry->scriptCount; ++i, ++script) {
        file->scripts[scriptBase + i] = reinterpret_cast<AnmInstruction*>(
            reinterpret_cast<char*>(entry) + script->offset);
    }
    return 1;
}

} // namespace th18
