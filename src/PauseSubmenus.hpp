#pragma once
#include "AnmManager.hpp"
#include "MenuCursor.hpp"
#include "UpdateRegistry.hpp"

namespace th18 {

// Partial layouts of the three subsidiary menus called by the pause
// controller. Names are provisional until their own UI paths are recovered.
struct PauseSubmenuA {
    unsigned int flags;
    UpdateFunction* tick;
    UpdateFunction* draw;
    int state;
    FrameTimer stateTime;
    MenuCursor cursor;
    AnmId pageListVms[9];
    AnmId pageVm;
    int finished;
    float slideOffset;
    AnmLoaded* anm;
    unsigned char* pageData;
    int helpState;
    char pagePath[0x80];
    unsigned int pageDataSize;

    PauseSubmenuA() {
        cursor.selected = 0;
        cursor.depth = 0;
        cursor.disabledCount = 0;
        cursor.count = 999;
        cursor.wrap = 1;
    }
    int Tick(); // 0x004451C0
    ~PauseSubmenuA() noexcept(false);
    PauseSubmenuA* Destroy(int unused); // 0x004450B0
};
struct PauseSubmenuB {
    unsigned int flags;
    UpdateFunction* tick;
    UpdateFunction* draw;
    int state;
    MenuCursor cursor;
    FrameTimer stateTime;
    Vec3 position;
    FrameTimer animationTime;
    FrameTimer inputTime;
    int fromPause;
    int unknown134;

    PauseSubmenuB() {
        cursor.selected = 0;
        cursor.depth = 0;
        cursor.disabledCount = 0;
        cursor.count = 999;
        cursor.wrap = 1;
    }
};
static_assert(offsetof(PauseSubmenuA, cursor) == 0x24, "Submenu A cursor");
static_assert(offsetof(PauseSubmenuA, finished) == 0x124, "Submenu A completion");
static_assert(offsetof(PauseSubmenuA, anm) == 0x12C, "Submenu A ANM");
static_assert(offsetof(PauseSubmenuA, pageVm) == 0x120, "Help page VM");
static_assert(offsetof(PauseSubmenuA, pagePath) == 0x138, "Help page path");
static_assert(offsetof(PauseSubmenuA, pageDataSize) == 0x1B8, "Help page buffer size");
static_assert(sizeof(PauseSubmenuA) == 0x1BC, "Submenu A size");
static_assert(offsetof(PauseSubmenuB, position) == 0xFC, "Submenu B position");
static_assert(offsetof(PauseSubmenuB, fromPause) == 0x130, "Submenu B pause flag");
static_assert(sizeof(PauseSubmenuB) == 0x138, "Submenu B size");
struct PauseSubmenuC;
extern volatile int g_MenuLoadComplete; // 0x004CD890
extern volatile int g_MenuLoadRunning; // 0x004CD894
int __stdcall StartMenuLoadingThread(void (*load)(), void* context); // 0x00454860
void LoadPauseHelpPage(); // 0x00444EC0
int __fastcall TickPauseSubmenuA(void*); // 0x00445690
int __fastcall DrawPauseSubmenuA(void*); // 0x004456A0
extern PauseSubmenuA* g_PauseSubmenuA; // 0x004CF2E8
extern PauseSubmenuB* g_PauseSubmenuB; // 0x004CF408
extern PauseSubmenuC* g_PauseSubmenuC; // 0x004CF2A0
PauseSubmenuA* OpenPauseSubmenuA(); // 0x00444F10
PauseSubmenuB* __fastcall OpenPauseSubmenuB(const Vec3* position); // 0x00456880, native ECX
PauseSubmenuC* __fastcall OpenPauseSubmenuC(const Vec3* position, int mode); // 0x00413810, native ECX/EDX

} // namespace th18
