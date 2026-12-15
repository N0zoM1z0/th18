#include "PauseSubmenuC.hpp"
#include <string.h>

namespace th18 {

namespace {

inline void ConstructCursor(MenuCursor& cursor)
{
    cursor.depth = 0;
    cursor.selected = 0;
    cursor.disabledCount = 0;
    cursor.wrap = 1;
    cursor.count = 999;
}

} // namespace

PauseSubmenuC::PauseSubmenuC() : unknown3E8(0)
{
    ConstructCursor(pageCursor);
    ConstructCursor(equippedCursor);
    ConstructCursor(catalogCursor);
}

PauseSubmenuC* __fastcall OpenPauseSubmenuC(const Vec3* position, int mode)
{
    PauseSubmenuC* menu = new PauseSubmenuC;
    memset(static_cast<void*>(menu), 0, sizeof(*menu));
    g_PauseSubmenuC = menu;
    menu->flags |= 2;
    if (menu->Initialize(position, mode) != 0) {
        menu->Destroy(0);
        return nullptr;
    }
    return menu;
}

} // namespace th18
