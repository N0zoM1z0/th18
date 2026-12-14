#include "GameThread.hpp"
#include "Replay.hpp"
#include "Gui.hpp"
#include "GuiDialogue.hpp"
#include "SoundWave.hpp"

namespace th18 {

// Meaning of this display-related integer is still provisional.
extern int g_DisplayState; // 0x0056AD00

void EndReplayPlayback()
{
    PauseController* pause = g_PauseController;
    if (g_ReplayManager->saveFlags & 2) return;

    pause->SetState(1);
    pause->substate = 1;
    pause->stateTime.Reset();
    g_GameThread->anmFreezeFlags |= 0x10;
    pause->CaptureBackground();

    pause->frontAnm = g_Gui->frontAnm;
    DeleteAnm(pause->menuAnmId.value);
    pause->menuAnmId.value = 0;
    pause->menuAnmId.value = pause->frontAnm->CreateOverlayScript(150, 0).value;
    InterruptAnm(pause->menuAnmId.value, 3);

    SuspendSoundEffects();
    g_SoundManager.QueueCommand(6, 0, "Pause");

    pause->savedGameSpeed = g_AnmGameSpeed;
    pause->savedDisplayValue = g_DisplayState;
    g_AnmGameSpeed = 1.0f;
    g_DisplayState = 0;

    if (g_Gui->dialogue) g_Gui->dialogue->Hide();
    HideGuiOverlay();
    HidePauseGui();
    pause->menuFlags &= ~4u;
    g_ReplayManager->saveFlags |= 2;
}

} // namespace th18
