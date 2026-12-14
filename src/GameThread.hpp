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

struct PauseController {
    unsigned char unknown000[0x0C];
    FrameTimer stateTime; // +0x0C
    FrameTimer selectionTime; // +0x20
    unsigned char unknown034[0x108 - 0x34];
    int selection; // +0x108
    unsigned char unknown10C[0x1EC - 0x10C];
    int paused;
    int previousState; // +0x1F0
    int substate; // +0x1F4

    void SetState(int state); // 0x00457740
};
extern PauseController* g_PauseController; // 0x004CF40C

void __stdcall SetChapter(int chapter); // 0x00439E80

} // namespace th18
