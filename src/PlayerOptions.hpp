#pragma once

#include "AnmManager.hpp"

namespace th18 {

// The animation handles shared by the two observed groups of option state
// records. The rest of the player and option records is not yet mapped.
struct PlayerOption {
    unsigned char unknown000[0xB0];
    AnmId animation;
    AnmId secondaryAnimation;
    unsigned char unknown0B8[0xD4 - 0xB8];
    int refreshRequested; // +0xD4
    unsigned char unknown0D8[0xF0 - 0xD8];
};

struct PlayerOptionController {
    unsigned char unknown000[0x50];
    PlayerOption mainOptions[4];
    PlayerOption extraOptions[12];
    void Rebuild(int unused); // 0x0045D5E0, unresolved
};

struct Player {
    unsigned char unknown000[0x620];
    PlayerOptionController options;
    unsigned char unknown1570[0x4779C - 0x1570];
    unsigned int optionFlags;
    unsigned char unknown477A0[0x477E8 - 0x477A0];
    int optionState;

    void RequestOptionRefresh(int unused); // 0x0045A600
    void ActivateOptionAnimations(); // 0x00416CD0
    void ResetOptionAnimations(); // 0x00416D50
};

static_assert(offsetof(PlayerOption, refreshRequested) == 0xD4, "Option refresh flag");
static_assert(sizeof(PlayerOption) == 0xF0, "Option record extent");
static_assert(offsetof(Player, options) + offsetof(PlayerOptionController, mainOptions) + offsetof(PlayerOption, animation) == 0x720, "Main option animation");
static_assert(offsetof(Player, options) + offsetof(PlayerOptionController, extraOptions) + offsetof(PlayerOption, animation) == 0xAE0, "Extra option animation");

extern Player* g_Player; // 0x004CF410

} // namespace th18
