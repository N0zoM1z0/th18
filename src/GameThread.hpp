#pragma once

#include <stddef.h>
#include "GameSettings.hpp"
#include "FrameTimer.hpp"
#include "MenuCursor.hpp"
#include "AnmManager.hpp"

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
struct ReplayManager;

struct PauseController {
    unsigned char unknown000[0x0C];
    FrameTimer stateTime; // +0x0C
    FrameTimer selectionTime; // +0x20
    MenuCursor commandCursor; // +0x34
    MenuCursor nameCursor; // +0x10C
    AnmId menuAnmId; // +0x1E4
    AnmId captureAnmId; // +0x1E8
    int paused;
    int previousState; // +0x1F0
    int substate; // +0x1F4
    int nameLength; // +0x1F8
    int stageCleared; // +0x1FC
    int scoreRegistered; // +0x200
    int replayEnded; // +0x204
    int savedDisplayValue; // +0x208
    ReplayManager* replaySlots[25]; // +0x20C
    unsigned char unknown270[0x2D4 - 0x270];
    char playerName[9]; // +0x2D4
    unsigned char unknown2DD[3];
    float savedGameSpeed; // +0x2E0
    unsigned char unknown2E4[4];
    double savedBgmTime; // +0x2E8
    char savedBgmName[256]; // +0x2F0
    unsigned int menuFlags; // +0x3F0
    AnmLoaded* frontAnm; // +0x3F4

    void EnterPause(); // 0x00458680
    void CaptureBackground(); // 0x00458480

    void UpdateMenu(); // 0x00458E40
    void SetSubstate(int state); // 0x004577D0
    void SetState(int state); // 0x00457740
};
static_assert(offsetof(PauseController, commandCursor) == 0x34, "Pause cursor");
static_assert(offsetof(PauseController, nameCursor) == 0x10C, "Name cursor");
static_assert(offsetof(PauseController, playerName) == 0x2D4, "Pause name");
static_assert(offsetof(PauseController, menuAnmId) == 0x1E4, "Pause menu handle");
static_assert(offsetof(PauseController, savedGameSpeed) == 0x2E0, "Saved game speed");
static_assert(offsetof(PauseController, frontAnm) == 0x3F4, "Pause front ANM");

void HidePauseGui(); // 0x00457810
void EndReplayPlayback(); // 0x004588F0
void EnterPauseWithMusic(); // 0x00458A30
extern PauseController* g_PauseController; // 0x004CF40C

void __stdcall SetChapter(int chapter); // 0x00439E80

} // namespace th18
