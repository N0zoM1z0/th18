#include "AnmManager.hpp"

namespace th18 {

// 0x00488DA0
void AnmManager::DeleteFileVms(AnmLoaded* file)
{
    if (file == NULL) {
        return;
    }
    for (AnmVmNode* node = dynamicList; node != NULL; ) {
        AnmVmNode* next = node->next;
        AnmVm* vm = node->vm;
        if (vm->anmSlot == file->slot || vm->spriteAnmSlot == file->slot) {
            vm->renderFlags.unknown8Flag = 0;
            vm->renderFlags.pendingDeletion = 1;
        }
        node = next;
    }
    for (AnmVmNode* node = secondaryDynamicList; node != NULL; ) {
        AnmVmNode* next = node->next;
        AnmVm* vm = node->vm;
        if (vm->anmSlot == file->slot || vm->spriteAnmSlot == file->slot) {
            vm->renderFlags.unknown8Flag = 0;
            vm->renderFlags.pendingDeletion = 1;
        }
        node = next;
    }
}

} // namespace th18
