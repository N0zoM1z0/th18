#include "PauseSubmenuC.hpp"
#include "AbilityCards.hpp"
#include "CriticalSections.hpp"
#include "ScoreFile.hpp"

namespace th18 {

int SaveCardHistory(); // 0x00413510

PauseSubmenuC::~PauseSubmenuC() noexcept(false)
{
    UpdateRegistry* registry = g_UpdateRegistry;
    UpdateFunction* function = tick;
    if (function) {
        EnterLock(0);
        registry->Unregister(function);
        LeaveLock(0);
    }
    registry = g_UpdateRegistry;
    function = draw;
    if (function) {
        EnterLock(0);
        registry->Unregister(function);
        LeaveLock(0);
    }

    AnmManager* manager = g_AnmManager;
    if (g_AbilityCardManager) {
        manager->DeleteFileVms(manager->loaded[32]);
    }
    for (AnmId& id : entryVms) {
        AnmVm* vm = manager->FindVm(id.value);
        if (vm && !vm->renderFlags.preventDeletion) {
            vm->renderFlags.unknown8Flag = 0;
            vm->renderFlags.pendingDeletion = 1;
            for (AnmVmNode* node = vm->childList.next; node; node = node->next) {
                manager->DeleteVm(node->vm);
            }
        }
        id.value = 0;
    }
    g_PauseSubmenuC = nullptr;
    if (g_ScoreData) {
        SaveCardHistory();
    }
}

PauseSubmenuC* PauseSubmenuC::Destroy(int)
{
    delete this;
    return this;
}

} // namespace th18
