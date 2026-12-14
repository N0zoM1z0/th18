#include "MenuCursor.hpp"

namespace th18 {

int MenuCursor::IsDisabled(int index)
{
    for (int i = 0; i < disabledCount; ++i) {
        if (disabled[i] == index) return 1;
    }
    return 0;
}

void MenuCursor::Disable(int index)
{
    for (int i = 0; i < disabledCount; ++i) {
        if (disabled[i] == index) return;
    }
    disabled[disabledCount] = index;
    ++disabledCount;
again:
    for (int i = 0; i < disabledCount; ++i) {
        if (disabled[i] == selected) {
            ++selected;
            if (selected >= count) selected = 0;
            goto again;
        }
    }
}

} // namespace th18
