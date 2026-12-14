#include "AnmManager.hpp"
#include <string.h>

namespace th18 {

// 0x00407420
void AnmLoaded::LoadPrototype(AnmVm* vm, int script)
{
    Vec3 savedPosition = vm->inheritedPosition;
    int savedLayer = vm->renderMode;
    unsigned int savedIndex = vm->poolIndex;
    memset(&vm->id, 0, sizeof(AnmVm) - offsetof(AnmVm, id));
    vm->poolIndex = savedIndex;
    vm->renderMode = savedLayer;
    vm->inheritedPosition = savedPosition;
    vm->globalNode.Init(vm);
    vm->parentNode.Init(vm);
    vm->childList.Init(vm);
    memcpy(vm, &prototypes[script], offsetof(AnmVm, id));
    vm->elapsedTime.Reset();
    vm->scriptTime.Reset();
}

// 0x00489320
AnmVm* AllocateAnmVm()
{
    AnmManager* manager = g_AnmManager;
    if (manager->freeListHead.next != NULL) {
        AnmPoolEntry* entry = manager->freeListHead.next->entry;
        AnmFreeNode* node = &entry->freeNode;
        if (node->next != NULL) {
            node->next->previous = node->previous;
        }
        if (node->previous != NULL) {
            node->previous->next = node->next;
        }
        node->next = NULL;
        node->previous = NULL;
        AnmVm* vm = &entry->vm;
        vm->poolIndex = entry->poolIndex;
        entry->alive = true;
        vm->transformParent = NULL;
        vm->parent = NULL;
        // These temporary owner values are overwritten by LoadPrototype.
        vm->globalNode.Init(reinterpret_cast<AnmVm*>(manager));
        vm->parentNode.Init(reinterpret_cast<AnmVm*>(manager));
        vm->childList.Init(reinterpret_cast<AnmVm*>(manager));
        return vm;
    }

    AnmVm* vm = new AnmVm;
    memset(vm, 0, sizeof(*vm));
    vm->spriteId = -1;
    vm->instructionOffset = -1;
    vm->Reset();
    vm->poolIndex = 0x7fff;
    return vm;
}

// 0x00488350
AnmId __stdcall InsertWorldVm(AnmVm* vm)
{
    AnmManager* manager = g_AnmManager;
    vm->globalNode.Init(vm);
    AnmVmNode* node = &vm->globalNode;
    if (manager->dynamicList == NULL) {
        manager->dynamicList = node;
    } else {
        AnmVmNode* tail = manager->dynamicListTail;
        if (tail->next != NULL) {
            node->next = tail->next;
            tail->next->previous = node;
        }
        if (tail->unknown0C != NULL) {
            tail->unknown0C = node;
        }
        tail->next = node;
        node->previous = tail;
    }
    manager->dynamicListTail = node;
    ++manager->lastDiscriminator;
    manager->lastDiscriminator &= 0x1ffff;
    if (manager->lastDiscriminator == 0) {
        ++manager->lastDiscriminator;
    }
    vm->id = (vm->poolIndex & 0x7fff) | (manager->lastDiscriminator << 15);
    return AnmId(vm->id);
}

} // namespace th18
