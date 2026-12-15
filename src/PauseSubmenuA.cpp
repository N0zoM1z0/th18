#include "PauseSubmenus.hpp"
#include <string.h>

namespace th18 {

int __fastcall TickPauseSubmenuA(void*); // 0x00445690
void LoadPauseSubmenuAResources(); // 0x00444E60
int __stdcall StartMenuLoadingThread(void (*load)(), void* context); // 0x00454860

PauseSubmenuA* OpenPauseSubmenuA()
{
    PauseSubmenuA* menu = new PauseSubmenuA;
    memset(static_cast<void*>(menu), 0, sizeof(*menu));
    menu->flags |= 2;
    g_PauseSubmenuA = menu;

    UpdateFunction* tick = CreateUpdateFunction(TickPauseSubmenuA);
    tick->flags &= ~kActive;
    tick->argument = menu;
    RegisterTick(tick, 13);
    menu->tick = tick;

    UpdateFunction* draw = new UpdateFunction;
    draw->function = DrawPauseSubmenuA;
    draw->onRegistration = nullptr;
    draw->onCleanup = nullptr;
    draw->argument = menu;
    draw->flags = (draw->flags & ~kActive) | kHeapAllocated;
    RegisterDraw(draw, 78);
    menu->draw = draw;

    StartMenuLoadingThread(LoadPauseSubmenuAResources, nullptr);
    if (!(menu->stateTime.flags & 1)) {
        menu->stateTime.flags |= 1;
        menu->stateTime.speedIndex = 0;
        menu->stateTime.previous = -999999;
    }
    menu->stateTime.Reset();
    menu->state = 0;
    return menu;
}

} // namespace th18
