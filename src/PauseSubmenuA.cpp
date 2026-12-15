#include "PauseSubmenus.hpp"
#include <string.h>

namespace th18 {

void LoadPauseSubmenuAResources(); // 0x00444E60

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
