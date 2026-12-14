#include "CardShop.hpp"
#include "AbilityCards.hpp"
#include "CriticalSections.hpp"

namespace th18 {

CardShop::~CardShop()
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
    if (g_AbilityCardManager != NULL) {
        g_AnmManager->DeleteFileVms(g_AnmManager->loaded[32]);
    }
    DeleteAnm(panel.value);
    panel.value = 0;

    AnmManager* manager = g_AnmManager;
    for (int i = 0; i < 256; ++i) {
        AnmVm* vm = manager->FindVm(cardIcons[i].value);
        if (vm != NULL && !vm->renderFlags.preventDeletion) {
            vm->renderFlags.unknown8Flag = 0;
            vm->renderFlags.pendingDeletion = 1;
            for (AnmVmNode* child = vm->childList.next; child != NULL; child = child->next) {
                manager->DeleteVm(child->vm);
            }
        }
        cardIcons[i].value = 0;
    }
    g_CardShop = NULL;
}

// 0x004176E0: deleting wrapper. The returned value must not be dereferenced.
CardShop* CardShop::Destroy(int)
{
    delete this;
    return this;
}

} // namespace th18
