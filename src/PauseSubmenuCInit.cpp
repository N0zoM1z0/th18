#include "PauseSubmenuC.hpp"
#include "AbilityCards.hpp"

namespace th18 {

int __fastcall TickPauseSubmenuC(void*); // 0x00416090
int __fastcall DrawPauseSubmenuC(void*); // 0x004160A0

int PauseSubmenuC::Initialize(const Vec3* origin, int openMode)
{
    UpdateFunction* tickEntry = CreateUpdateFunction(TickPauseSubmenuC);
    tickEntry->flags |= kActive;
    tickEntry->argument = this;
    RegisterTick(tickEntry, 7);
    tick = tickEntry;

    UpdateFunction* drawEntry = CreateUpdateFunction(DrawPauseSubmenuC);
    drawEntry->flags |= kActive;
    drawEntry->argument = this;
    RegisterDraw(drawEntry, 80);
    draw = drawEntry;

    tick->flags |= kActive;
    draw->flags |= kActive;
    stateTime.Reset();
    transitionTime.Reset();
    inputTime.Reset();
    position = *origin;
    mode = openMode;
    pageCursor.count = 3;
    pageCursor.Select(0);
    pageCursor.wrap = 1;
    equippedCursor.count = g_AbilityCardManager->cardCount;
    equippedCursor.Select(0);
    equippedCursor.wrap = 0;
    catalogCursor.count = 56;
    catalogCursor.Select(0);
    catalogCursor.wrap = 0;
    showEquipped = mode == 0;
    initialState = mode != 2 ? 0 : 11;
    return 0;
}

} // namespace th18
