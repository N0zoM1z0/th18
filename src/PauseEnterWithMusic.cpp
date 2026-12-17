#include "GameThread.hpp"
#include "Gui.hpp"
#include "Replay.hpp"
#include "ScoreFile.hpp"
#include "SoundWave.hpp"
#include <string.h>

namespace th18 {

extern int g_NextGameMode; // 0x004CD5E8
extern unsigned int g_GameExitFlags; // 0x004CD624
extern int g_DisplayState; // 0x0056AD00

void EnterPauseWithMusic()
{
    PauseController* pause = g_PauseController;
    g_GameState.AccumulatePlayTime();
    GameThread* game = g_GameThread;
    if (game->replayPlayback == 1) {
        g_NextGameMode = (g_GameExitFlags & 0x800) ? 2 : 4;
        return;
    }

    pause->SetState(2);
    pause->substate = 2;
    pause->stateTime.Reset();
    game->anmFreezeFlags |= 0x10;
    SuspendSoundEffects();
    PlaySound(14, 0);
    if (g_GameState.mode != 2) {
        g_SoundManager.QueueCommand(6, 0, "Pause");
    }
    while (g_SoundManager.Tick() != 0) {
    }
    pause->CaptureBackground();
    pause->frontAnm = g_Gui->frontAnm;

    if (g_GameState.mode != 2) {
        strcpy(pause->savedBgmName, g_SoundManager.currentBgmFilename);
        pause->savedBgmTime = g_SoundManager.stream->GetTrackTime();
        QueueBgmTrack(0, "th128_08");
        if (g_GameSettings.optionFlags & 0x10) {
            g_SoundManager.QueueCommand(4, 0, "dummy");
        }
        g_SoundManager.QueueCommand(2, 0, "dummy");
        g_ScoreData->status.musicSeen[0] = 1;
    }

    pause->stageCleared = 0;
    pause->savedGameSpeed = g_AnmGameSpeed;
    int displayState = g_DisplayState;
    g_AnmGameSpeed = 1.0f;
    pause->savedDisplayValue = displayState;
    g_DisplayState = 1;
    pause->menuFlags &= ~4u;
}

} // namespace th18
