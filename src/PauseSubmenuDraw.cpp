#include "UpdateRegistry.hpp"

namespace th18 {

// Submenu A draws through its ANM objects; the priority-78 callback
// itself only tells the registry to keep the entry.
int __fastcall DrawPauseSubmenuA(void*)
{
    return kContinue;
}

} // namespace th18
