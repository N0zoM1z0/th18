#include "PauseSubmenus.hpp"
#include <string.h>

namespace th18 {

int __fastcall TickPauseSubmenuB(void*); // 0x00457190
int __fastcall DrawPauseSubmenuB(void*); // 0x004571A0

static inline void ResetMenuTimer(FrameTimer& timer)
{
    if (!(timer.flags & 1)) {
        timer.flags |= 1;
        timer.speedIndex = 0;
        timer.previous = -999999;
    }
    timer.Reset();
}

PauseSubmenuB* __fastcall OpenPauseSubmenuB(const Vec3* position)
{
    PauseSubmenuB* menu = new PauseSubmenuB;
    memset(static_cast<void*>(menu), 0, sizeof(*menu));
    menu->flags |= 2;
    g_PauseSubmenuB = menu;

    UpdateFunction* tick = CreateUpdateFunction(TickPauseSubmenuB);
    tick->flags |= kActive;
    tick->argument = menu;
    RegisterTick(tick, 7);
    menu->tick = tick;

    UpdateFunction* draw = CreateUpdateFunction(DrawPauseSubmenuB);
    draw->flags |= kActive;
    draw->argument = menu;
    RegisterDraw(draw, 80);
    menu->draw = draw;

    menu->tick->flags |= kActive;
    menu->draw->flags |= kActive;
    menu->cursor.Select(0);
    menu->cursor.wrap = 1;
    ResetMenuTimer(menu->stateTime);
    ResetMenuTimer(menu->animationTime);
    ResetMenuTimer(menu->inputTime);
    menu->position = *position;
    return menu;
}

} // namespace th18
