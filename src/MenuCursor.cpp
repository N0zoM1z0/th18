#include "MenuCursor.hpp"

namespace th18 {

void MenuCursor::Push()
{
    selectionStack[depth] = selected;
    countStack[depth] = count;
    ++depth;
    disabledCount = 0;
    if (depth >= 16) {
        depth = 15;
    }
}

void MenuCursor::Pop()
{
    --depth;
    if (depth < 0) {
        depth = 0;
        selected = 0;
        disabledCount = 0;
        return;
    }
    selected = selectionStack[depth];
    count = countStack[depth];
    disabledCount = 0;
}

int MenuCursor::Move(int delta)
{
    if (count > 0) {
    again:
        selected += delta;
        while (selected >= count) {
            if (wrap) {
                selected -= count;
            } else {
                selected = count - 1;
            }
        }
        while (selected < 0) {
            if (wrap) {
                selected += count;
            } else {
                selected = 0;
            }
        }
        for (int i = 0; i < disabledCount; ++i) {
            if (disabled[i] == selected) {
                goto again;
            }
        }
    }
    return selected;
}

int MenuCursor::Select(int index)
{
    if (count != 0) {
        if (index >= count) {
            index = count - 1;
        } else if (index < 0) {
            index = 0;
        }
        selected = index;
    again:
        for (int i = 0; i < disabledCount; ++i) {
            if (disabled[i] == selected) {
                ++selected;
                if (selected >= count) {
                    selected = 0;
                }
                goto again;
            }
        }
        return selected;
    }
    selected = index;
    return index;
}

} // namespace th18
