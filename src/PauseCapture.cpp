#include "GameThread.hpp"
#include "AnmManager.hpp"
#include "Supervisor.hpp"

namespace th18 {

extern AnmLoaded* g_CardTextAnm; // 0x004CD61C
extern int g_DisplayOriginX; // 0x0056ACB4
extern int g_DisplayOriginY; // 0x0056ACB8

void PauseController::CaptureBackground()
{
    DeleteAnm(captureAnmId.value);
    captureAnmId.value = 0;
    captureAnmId.value = g_CardTextAnm->CreateOverlayScript(59, 0).value;

    AnmManager* manager = g_AnmManager;
    AnmVm* vm = manager->FindVm(captureAnmId.value);
    if (!vm) {
        captureAnmId.value = 0;
    }

    const AnmLoadedSprite& sprite = manager->loaded[vm->spriteAnmSlot]->sprites[vm->spriteId];
    RECT destination;
    destination.left = (int)sprite.pixelRect[0];
    destination.top = (int)sprite.pixelRect[1];
    destination.right = (int)(sprite.pixelRect[0] + sprite.spriteWidth - 1.0f);
    destination.bottom = (int)(sprite.pixelRect[1] + sprite.spriteHeight - 1.0f);

    RECT source;
    float halfWidth = g_ResolutionScale * 384.0f * 0.5f;
    float height = g_ResolutionScale * 448.0f;
    source.left = (int)((float)g_DisplayOriginX - halfWidth);
    source.top = g_DisplayOriginY;
    source.right = (int)((float)g_DisplayOriginX + halfWidth - 1.0f);
    source.bottom = (int)((float)g_DisplayOriginY + height - 1.0f);

    CopyAnmSurface(g_CardTextAnm->slot,
                   manager->loaded[vm->spriteAnmSlot]->sprites[vm->spriteId].textureIndex,
                   g_Supervisor.captureSource, &destination, &source, g_DisplayOriginY);
}

} // namespace th18
