#pragma once

#include <stddef.h>
#include "GameSettings.hpp"
#include "FrameTimer.hpp"

namespace th18 {

// Partial layout established by the chapter setter and the shop replay path.
struct GameThread {
    unsigned char unknown000[0x24];
    int chapter;
    GameSettings settings; // +0x28
    unsigned int anmFreezeFlags; // +0xB0, bit 1 pauses selected ANM scripts
    unsigned char unknown0B4[0xD0 - 0xB4];
    int replayPlayback;
};
extern GameThread* g_GameThread; // 0x004CF2E4

struct AnmLoaded;

struct PauseController {
    unsigned char unknown000[0x0C];
    FrameTimer stateTime; // +0x0C
    FrameTimer selectionTime; // +0x20
    unsigned char unknown034[0x108 - 0x34];
    int selection; // +0x108
    unsigned char unknown10C[0x1E4 - 0x10C];
    unsigned int menuAnmId; // +0x1E4
    unsigned int captureAnmId; // +0x1E8
    int paused;
    int previousState; // +0x1F0
    int substate; // +0x1F4
    unsigned char unknown1F8[0x208 - 0x1F8];
    int savedDisplayValue; // +0x208
    unsigned char unknown20C[0x2E0 - 0x20C];
    float savedGameSpeed; // +0x2E0
    unsigned char unknown2E4[0x3F0 - 0x2E4];
    unsigned int menuFlags; // +0x3F0
    AnmLoaded* frontAnm; // +0x3F4

    void EnterPause(); // 0x00458680
    void CaptureBackground(); // 0x00458480

    void SetState(int state); // 0x00457740
};
static_assert(offsetof(PauseController, menuAnmId) == 0x1E4, "Pause menu handle");
static_assert(offsetof(PauseController, savedGameSpeed) == 0x2E0, "Saved game speed");
static_assert(offsetof(PauseController, frontAnm) == 0x3F4, "Pause front ANM");

void HidePauseGui(); // 0x00457810
void EndReplayPlayback(); // 0x004588F0
extern PauseController* g_PauseController; // 0x004CF40C

void __stdcall SetChapter(int chapter); // 0x00439E80

} // namespace th18
