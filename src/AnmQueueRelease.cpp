#include "AnmManager.hpp"

namespace th18 {

void AnmManager::QueueVmRelease(AnmVm* vm, AnmVmNode* releaseList)
{
    for (AnmVmNode* node = vm->childList.next; node != NULL;) {
        AnmVmNode* next = node->next;
        QueueVmRelease(node->vm, releaseList);
        node = next;
    }

    if ((vm->renderFlagsRaw & 0x180) != 0x100) {
        AnmVmNode* node = &vm->deleteNode;
        node->Init(vm);
        if (releaseList->next != NULL) {
            node->next = releaseList->next;
            releaseList->next->previous = node;
        }
        if (releaseList->unknown0C != NULL) {
            releaseList->unknown0C = node;
        }
        releaseList->next = node;
        node->previous = releaseList;
    }

    vm->transformParent = NULL;
    vm->parent = NULL;
    vm->renderFlags.pendingDeletion = 0;
    vm->renderFlags.unknown8Flag = 1;
    vm->unknown5B8 = NULL;
    vm->unknown5B4 = NULL;

    AnmVmNode* parentNode = &vm->parentNode;
    if (parentNode->next) parentNode->next->previous = parentNode->previous;
    if (parentNode->previous) parentNode->previous->next = parentNode->next;
    parentNode->next = NULL;
    parentNode->previous = NULL;
}

} // namespace th18
