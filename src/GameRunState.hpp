#pragma once

#include "FrameTimer.hpp"
#include <stddef.h>

namespace th18 {

// The contiguous run-state snapshot starts at 0x004CCCDC. Field names
// without confirmed meaning remain provisional.
struct GameRunState {
    int stage;
    int unknown004;
    int chapter;
    int unknown00C;
    int unknown010;
    int unknown014;
    int character;
    int unknown01C;
    unsigned int unknown020;
    int difficulty;
    int unknown028;
    int unknown02C;
    int unknown030;
    int unknown034;
    int spellId;
    int unknown03C;
    int unknown040;
    int unknown044;
    int unknown048;
    int unknown04C;
    int unknown050;
    int unknown054;
    int shopFunds; // +0x58
    int power; // +0x5C
    int unknown060;
    int powerPerLevel; // +0x64
    int unknown068;
    int lives;
    int lifeFragments;
    int unknown074;
    int lifeCapacity;
    int bombs;
    int bombFragments;
    int unknown084;
    int bombCapacity;
    int unknown08C;
    int unknown090;
    int unknown094;
    int unknown098;
    int unknown09C;
    int unknown0A0;
    int unknown0A4;
    int unknown0A8;
    int unknown0AC;
    int unknown0B0;
    int unknown0B4;
    int unknown0B8;
    int unknown0BC;
    int unknown0C0;
    FrameTimer timer0; // +0xC4
    FrameTimer timer1; // +0xD8
    int unknown0EC;
    int unknown0F0;
    int unknown0F4;
    int unknown0F8;

    void AddCounter8C(int delta); // 0x00439EC0
    void AddCounter90(int delta); // 0x00439EB0
    void SetBombs(int count); // 0x00457520
    void SetPower(int amount); // 0x00412FA0
    int AddPower(int amount); // 0x004573F0
    int SpendPower(int amount); // 0x00457480
    GameRunState& operator=(const GameRunState& other); // 0x00417A60
};
static_assert(sizeof(GameRunState) == 0xFC, "Run snapshot extent");
static_assert(offsetof(GameRunState, timer0) == 0xC4, "First timer");
static_assert(offsetof(GameRunState, timer1) == 0xD8, "Second timer");
static_assert(offsetof(GameRunState, lives) == 0x6C, "Run state lives");
static_assert(offsetof(GameRunState, bombCapacity) == 0x88, "Run state bomb capacity");

// The live instance is GameState::run; replay snapshots embed this type.

} // namespace th18
