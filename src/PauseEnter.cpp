#include "GameThread.hpp"
#include "Replay.hpp"
#include "Gui.hpp"
#include "GuiDialogue.hpp"
#include "SoundWave.hpp"
#include "CardShop.hpp"
#include "CardDescriptions.hpp"

namespace th18 {

extern int g_DisplayState; // 0x0056AD00

namespace {
inline void DeleteShopHandle(AnmManager* manager, AnmId& id)
{
    AnmVm* vm = manager->FindVm(id.value);
    if (vm && !vm->renderFlags.preventDeletion) {
        vm->renderFlags.unknown8Flag = 0;
        vm->renderFlags.pendingDeletion = 1;
        for (AnmVmNode* node = vm->childList.next; node; node = node->next) {
            manager->DeleteVm(node->vm);
        }
    }
    id.value = 0;
}
}

void PauseController::EnterPause()
{
    g_GameState.AccumulatePlayTime();
    SetState(1);
    g_GameThread->anmFreezeFlags |= 0x10;
    frontAnm = g_Gui->frontAnm;
    DeleteAnm(menuAnmId.value);
    menuAnmId.value = 0;
    if (g_GameThread->replayPlayback) {
        menuAnmId.value = frontAnm->CreateOverlayScript(149, 0).value;
    } else {
        menuAnmId.value = frontAnm->CreateOverlayScript(148, 0).value;
    }
    InterruptAnm(menuAnmId.value, 3);

    SuspendSoundEffects();
    PlaySound(14, 0);
    if (g_GameState.mode != 2) {
        g_SoundManager.QueueCommand(6, 0, "Pause");
    }
    while (g_SoundManager.Tick() != 0) {
    }
    CaptureBackground();

    savedGameSpeed = g_AnmGameSpeed;
    savedDisplayValue = g_DisplayState;
    g_AnmGameSpeed = 1.0f;
    g_DisplayState = 0;
    if (g_Gui->dialogue) g_Gui->dialogue->Hide();
    HideGuiOverlay();
    HidePauseGui();

    CardShop* shop = g_CardShop;
    if (shop) {
        DeleteAnm(shop->panel.value);
        shop->panel.value = 0;
        AnmManager* manager = g_AnmManager;
        for (int i = 0; i < shop->offerCount; ++i) {
            DeleteShopHandle(manager, shop->cardIcons[i]);
            DeleteShopHandle(manager, shop->lockedIcons[i]);
        }
        DeleteCardDescription();
    }
    menuFlags &= ~4u;
}

} // namespace th18
