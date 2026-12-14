#include "AnmManager.hpp"

namespace th18 {

typedef void (__fastcall *AnmReleaseCallback)(AnmVm*);
extern AnmReleaseCallback g_AnmReleaseCallbacks[]; // 0x004B42A8

static inline void UnlinkNode(AnmVmNode* node)
{
    if (node->next != NULL) {
        node->next->previous = node->previous;
    }
    if (node->previous != NULL) {
        node->previous->next = node->next;
    }
    node->next = NULL;
    node->previous = NULL;
}

// 0x004885D0
int AnmManager::ReleaseVm(AnmVm* vm)
{
    AnmVmNode* node = &vm->globalNode;
    if (node == dynamicListTail) {
        dynamicListTail = vm->globalNode.previous;
    }
    if (node == dynamicList) {
        dynamicList = vm->globalNode.next;
    }
    if (node == secondaryDynamicListTail) {
        secondaryDynamicListTail = vm->globalNode.previous;
    }
    if (node == secondaryDynamicList) {
        secondaryDynamicList = vm->globalNode.next;
    }

    if (vm->releaseCallback != 0) {
        g_AnmReleaseCallbacks[vm->releaseCallback](vm);
    }

    UnlinkNode(&vm->globalNode);
    UnlinkNode(&vm->deleteNode);
    vm->transformParent = NULL;
    vm->parent = NULL;

    if (reinterpret_cast<const char*>(vm) >= reinterpret_cast<const char*>(&pool[0]) &&
        reinterpret_cast<const char*>(vm) < reinterpret_cast<const char*>(&pool[0x7fff])) {
        pool[vm->poolIndex].alive = false;
        AnmFreeNode* freeNode = &pool[vm->poolIndex].freeNode;
        AnmFreeNode* head = &freeListHead;
        if (head->next != NULL) {
            freeNode->next = head->next;
            head->next->previous = freeNode;
        }
        if (head->alternate != NULL) {
            head->alternate = freeNode;
        }
        head->next = freeNode;
        freeNode->previous = head;
        vm->ReleaseCustomData();
        vm->id = 0;
        return 0;
    }

    vm->ReleaseCustomData();
    delete vm;
    return 0;
}

} // namespace th18
