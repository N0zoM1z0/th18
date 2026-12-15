#pragma once
#include "PauseSubmenus.hpp"
#include "AnmManager.hpp"

namespace th18 {

struct PauseSubmenuC {
    unsigned int flags;
    UpdateFunction* tick;
    UpdateFunction* draw;
    MenuCursor pageCursor;
    MenuCursor equippedCursor;
    MenuCursor catalogCursor;
    FrameTimer stateTime;
    Vec3 position;
    unsigned char unknown2B4[0x18];
    FrameTimer transitionTime;
    FrameTimer inputTime;
    unsigned char unknown2F4[0xF4];
    int unknown3E8;
    AnmId entryVms[256];
    AnmId unknown7EC[256];
    AnmId unknownBEC[256];
    unsigned char unknownFEC[0x400];
    int mode;
    int showEquipped;
    int initialState;
    int unknown13F8;

    PauseSubmenuC();
    ~PauseSubmenuC() noexcept(false);
    int Initialize(const Vec3* origin, int openMode); // 0x00413650
    PauseSubmenuC* Destroy(int unused); // 0x00413950
};

static_assert(offsetof(PauseSubmenuC, pageCursor) == 0xC, "Submenu C first cursor");
static_assert(offsetof(PauseSubmenuC, stateTime) == 0x294, "Submenu C timer");
static_assert(offsetof(PauseSubmenuC, entryVms) == 0x3EC, "Submenu C first VM array");
static_assert(offsetof(PauseSubmenuC, mode) == 0x13EC, "Submenu C mode");
static_assert(sizeof(PauseSubmenuC) == 0x13FC, "Submenu C size");

} // namespace th18
