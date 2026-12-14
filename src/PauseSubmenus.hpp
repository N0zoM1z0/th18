#pragma once
#include "AnmVm.hpp"

namespace th18 {

// Partial layouts of the three subsidiary menus called by the pause
// controller. Names are provisional until their own UI paths are recovered.
struct PauseSubmenuA {
    unsigned char unknown000[0x124];
    int finished;
    float slideOffset;
    PauseSubmenuA* Destroy(int unused); // 0x004450B0
};
struct PauseSubmenuB {
    unsigned char unknown000[0x130];
    int fromPause;
};
struct PauseSubmenuC;
extern PauseSubmenuA* g_PauseSubmenuA; // 0x004CF2E8
extern PauseSubmenuB* g_PauseSubmenuB; // 0x004CF408
extern PauseSubmenuC* g_PauseSubmenuC; // 0x004CF2A0
PauseSubmenuA* OpenPauseSubmenuA(); // 0x00444F10
PauseSubmenuB* __fastcall OpenPauseSubmenuB(const Vec3* position); // 0x00456880, native ECX
PauseSubmenuC* __fastcall OpenPauseSubmenuC(const Vec3* position, int mode); // 0x00413810, native ECX/EDX

} // namespace th18
