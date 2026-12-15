#include "PauseSubmenus.hpp"

namespace th18 {

int __fastcall TickPauseSubmenuA(void* argument)
{
    return static_cast<PauseSubmenuA*>(argument)->Tick();
}

} // namespace th18
