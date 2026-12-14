#pragma once

#include <stddef.h>

namespace th18 {

struct MenuCursor {
    int selected;
    int previous;
    int count;
    int selectionStack[16];
    int countStack[16];
    int depth;
    int disabled[16];
    int wrap;
    int disabledCount;

    int IsDisabled(int index); // 0x0041B2D0
    void Disable(int index); // 0x0045A4D0
    void Push(); // 0x00402940
    void Pop(); // 0x00402990
    int Move(int delta); // 0x004029E0
    int Select(int index); // 0x00416BA0
};
static_assert(sizeof(MenuCursor) == 0xD8, "Menu cursor extent");
static_assert(offsetof(MenuCursor, depth) == 0x8C, "Menu stack depth");
static_assert(offsetof(MenuCursor, disabled) == 0x90, "Disabled options");

} // namespace th18
