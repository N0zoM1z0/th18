#pragma once

#include <stddef.h>

namespace th18 {

// Partial layout established by the chapter setter and the shop replay path.
struct GameThread {
    unsigned char unknown000[0x24];
    int chapter;
    unsigned char unknown028[0xB0 - 0x28];
    unsigned char anmFreezeFlags; // +0xB0, bit 1 pauses selected ANM scripts
    unsigned char unknown0B1[0xD0 - 0xB1];
    int replayPlayback;
};
extern GameThread* g_GameThread; // 0x004CF2E4

struct PauseController {
    unsigned char unknown000[0x1EC];
    int paused;
};
extern PauseController* g_PauseController; // 0x004CF40C

void __stdcall SetChapter(int chapter); // 0x00439E80

} // namespace th18
