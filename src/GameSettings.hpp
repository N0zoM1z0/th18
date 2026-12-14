#pragma once

#include <stddef.h>

namespace th18 {

// Configuration stored in th18.cfg and copied into replay metadata.
struct GameSettings {
    unsigned int versionAndSize; // +0x00
    short directInput[10];
    short xinput[10];
    short keyboard[10];
    unsigned short deadZoneX, deadZoneY;
    unsigned char unknown044;
    unsigned char unknown045, unknown046, unknown047, unknown048;
    unsigned char unknown049, unknown04A, unknown04B;
    unsigned short unknown04C;
    unsigned char unknown04E[2];
    unsigned int optionFlags; // +0x50
    int unknown054, unknown058;
    unsigned char unknown05C[0x88 - 0x5C];

    GameSettings() { Initialize(); }
    void Initialize(); // 0x00444DD0
};
static_assert(sizeof(GameSettings) == 0x88, "Game settings extent");
static_assert(offsetof(GameSettings, optionFlags) == 0x50, "Option flags");
extern GameSettings g_GameSettings; // 0x004CCFC4

int SaveGameSettings(); // 0x004561E0

} // namespace th18
