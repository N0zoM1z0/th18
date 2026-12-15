#pragma once

#include "AnmManager.hpp"

namespace th18 {

struct OptionPosition {
    int x, y;
};

struct PlayerOptionOffsets {
    unsigned char unknown000[0x40];
    Vec2 normal[10];
    Vec2 focused[10];
};

struct PlayerOption {
    int state; // +0x00
    unsigned char unknown004[0x50];
    OptionPosition targetPosition; // +0x54
    OptionPosition currentPosition; // +0x5C
    OptionPosition normalOffset; // +0x64
    OptionPosition focusedOffset; // +0x6C
    unsigned char unknown074[0x34];
    float orbitAngle; // +0xA8
    float orbitRadius; // +0xAC
    AnmId animation;
    AnmId secondaryAnimation;
    unsigned char unknown0B8[0x14];
    int lastFocus; // +0xCC
    int index; // +0xD0
    int refreshRequested;
    unsigned int flags; // +0xD8
    int transitionFrame; // +0xDC
    unsigned char unknown0E0[8];
    int (PlayerOption::*updateCallback)(); // +0xE8
    unsigned char unknown0EC[4];

    int UpdateOrbit(); // 0x0045DD10
    int UpdateCardAnchor(); // 0x0045DDE0
};

struct PlayerOptionController {
    Vec3 worldPosition; // Player+0x620
    OptionPosition playerPosition; // Player+0x62C
    FrameTimer phaseTimer; // Player+0x634
    unsigned char unknown028[0x28];
    PlayerOption mainOptions[4];
    PlayerOption extraOptions[12];
    void Rebuild(int unused); // 0x0045D5E0
};

struct Player {
    unsigned char unknown000[0xC];
    AnmLoaded* anm; // +0x0C
    unsigned char unknown010[0x610];
    PlayerOptionController options;
    unsigned char unknown1570[0x476AC - 0x1570];
    int actionPhase; // +0x476AC
    unsigned char unknown476B0[0x1C];
    int focused;
    unsigned char unknown476D0[0x28];
    int builtOptionCount; // +0x476F8
    unsigned char unknown476FC[0xA0];
    unsigned int optionFlags;
    unsigned char unknown477A0[0x477E8 - 0x477A0];
    int optionState;
    unsigned char unknown477EC[0x10];
    int optionCount; // +0x477FC
    unsigned char unknown47800[0x80];
    OptionPosition cardOptionAnchor; // +0x47880
    unsigned char unknown47888[0x84];
    float optionOrbitRotation; // +0x4790C
    unsigned char unknown47910[0x30];
    const PlayerOptionOffsets* optionOffsets; // +0x47940

    void EnterBombPhase(); // 0x0045D590
    void RequestOptionRefresh(PlayerOptionController* source); // 0x0045A600
    void ActivateOptionAnimations(); // 0x00416CD0
    void ResetOptionAnimations(); // 0x00416D50
};

static_assert(offsetof(PlayerOption, refreshRequested) == 0xD4, "Option refresh flag");
static_assert(sizeof(PlayerOption) == 0xF0, "Option record extent");
static_assert(offsetof(Player, options) + offsetof(PlayerOptionController, mainOptions) + offsetof(PlayerOption, animation) == 0x720, "Main option animation");
static_assert(offsetof(Player, options) + offsetof(PlayerOptionController, extraOptions) + offsetof(PlayerOption, animation) == 0xAE0, "Extra option animation");

static_assert(offsetof(PlayerOption, targetPosition) == 0x54, "Option target");
static_assert(offsetof(PlayerOption, orbitAngle) == 0xA8, "Option orbit");
static_assert(offsetof(PlayerOption, updateCallback) == 0xE8, "Option callback");
static_assert(offsetof(PlayerOptionOffsets, focused) == 0x90, "Focused option table");
static_assert(offsetof(PlayerOptionController, worldPosition) == 0, "Player world position");
static_assert(offsetof(PlayerOptionController, phaseTimer) == 0x14, "Player action timer");
static_assert(offsetof(Player, actionPhase) == 0x476AC, "Player action phase");
static_assert(offsetof(Player, focused) == 0x476CC, "Focus state");
static_assert(offsetof(Player, builtOptionCount) == 0x476F8, "Cached option count");
static_assert(offsetof(Player, optionCount) == 0x477FC, "Current option count");
static_assert(offsetof(Player, cardOptionAnchor) == 0x47880, "Card option anchor");
static_assert(offsetof(Player, optionOffsets) == 0x47940, "Option offset table");

extern Player* g_Player; // 0x004CF410

} // namespace th18
