#include "PauseSubmenus.hpp"
#include "AnmManager.hpp"
#include "CriticalSections.hpp"

namespace th18 {

PauseSubmenuA::~PauseSubmenuA() noexcept(false)
{
    UpdateRegistry* registry = g_UpdateRegistry;
    UpdateFunction* function = tick;
    if (function != nullptr) {
        EnterLock(0);
        registry->Unregister(function);
        LeaveLock(0);
    }
    registry = g_UpdateRegistry;
    function = draw;
    if (function != nullptr) {
        EnterLock(0);
        registry->Unregister(function);
        LeaveLock(0);
    }
    g_AnmManager->UnloadFile(19);
    g_PauseSubmenuA = nullptr;
}

PauseSubmenuA* PauseSubmenuA::Destroy(int)
{
    delete this;
    return this;
}

} // namespace th18
