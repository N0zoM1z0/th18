#include "CardDescriptions.hpp"

namespace th18 {

// 0x004132B0
void DeleteCardDescription()
{
    AnmManager* manager = g_AnmManager;
    AnmId* handle = g_CardDescriptions->textHandles;
    for (int count = 7; count > 0; --count, ++handle) {
        AnmVm* vm = manager->FindVm(handle->value);
        if (vm != NULL && !vm->renderFlags.preventDeletion) {
            vm->renderFlags.unknown8Flag = 0;
            vm->renderFlags.pendingDeletion = 1;
            for (AnmVmNode* node = vm->childList.next; node != NULL; node = node->next) {
                manager->DeleteVm(node->vm);
            }
        }
        handle->value = 0;
    }
    CardDescriptions* descriptions = g_CardDescriptions;
    AnmVm* vm = manager->FindVm(descriptions->category.value);
    if (vm != NULL && !vm->renderFlags.preventDeletion) {
        vm->renderFlags.unknown8Flag = 0;
        vm->renderFlags.pendingDeletion = 1;
        for (AnmVmNode* node = vm->childList.next; node != NULL; node = node->next) {
            manager->DeleteVm(node->vm);
        }
    }
    descriptions->category.value = 0;
}

// 0x004133D0
void HideCardDescription()
{
    AnmManager* manager = g_AnmManager;
    AnmId* handle = g_CardDescriptions->textHandles;
    for (int count = 7; count > 0; --count, ++handle) {
        AnmVm* vm = manager->FindVm(handle->value);
        if (vm != NULL) {
            vm->DisableHierarchy();
        }
    }
    AnmVm* vm = manager->FindVm(g_CardDescriptions->category.value);
    if (vm != NULL) {
        vm->DisableHierarchy();
    }
}

} // namespace th18
