#include "TrophyNotice.hpp"
#include "CriticalSections.hpp"

namespace th18 {

// 0x00419090
TrophyNotice* TrophyNotice::Destroy(int)
{
    UpdateRegistry* registry = g_UpdateRegistry;
    UpdateFunction* function = tick;
    if (function != NULL) {
        EnterLock(0);
        registry->Unregister(function);
        LeaveLock(0);
    }
    registry = g_UpdateRegistry;
    function = draw;
    if (function != NULL) {
        EnterLock(0);
        registry->Unregister(function);
        LeaveLock(0);
    }
    AnmManager* manager = g_AnmManager;
    manager->DeleteFileVms(manager->loaded[27]);
    g_TrophyNotice = NULL;
    delete this;
    return this;
}

} // namespace th18
