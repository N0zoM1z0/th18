#include "AnmManager.hpp"
#include "CriticalSections.hpp"

namespace th18 {

// 0x00488490
AnmId __stdcall InsertOverlayVm(AnmVm* vm)
{
    AnmManager* manager = g_AnmManager;
    AnmVmNode* node = &vm->globalNode;
    node->Init(vm);
    if (manager->secondaryDynamicList == NULL) {
        manager->secondaryDynamicList = node;
    } else {
        AnmVmNode* tail = manager->secondaryDynamicListTail;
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
    manager->secondaryDynamicListTail = node;
    unsigned int generation = (manager->lastDiscriminator + 1) & 0x1ffff;
    manager->lastDiscriminator = generation;
    if (generation == 0) {
        manager->lastDiscriminator = ++generation;
    }
    AnmId id((vm->poolIndex & 0x7fff) | (generation << 15));
    vm->id = id.value;
    return id;
}

// 0x00488400
AnmId __stdcall InsertWorldVmFront(AnmVm* vm)
{
    AnmManager* manager = g_AnmManager;
    AnmVmNode* node = &vm->globalNode;
    node->Init(vm);
    if (manager->dynamicList == NULL) {
        manager->dynamicListTail = node;
    } else {
        node->next = manager->dynamicList;
        manager->dynamicList->previous = node;
    }
    manager->dynamicList = node;
    unsigned int generation = (manager->lastDiscriminator + 1) & 0x1ffff;
    manager->lastDiscriminator = generation;
    if (generation == 0) {
        manager->lastDiscriminator = ++generation;
    }
    AnmId id((vm->poolIndex & 0x7fff) | (generation << 15));
    vm->id = id.value;
    return id;
}

// 0x00488540
AnmId __stdcall InsertOverlayVmFront(AnmVm* vm)
{
    AnmManager* manager = g_AnmManager;
    AnmVmNode* node = &vm->globalNode;
    node->Init(vm);
    if (manager->secondaryDynamicList == NULL) {
        manager->secondaryDynamicListTail = node;
    } else {
        node->next = manager->secondaryDynamicList;
        manager->secondaryDynamicList->previous = node;
    }
    manager->secondaryDynamicList = node;
    unsigned int generation = (manager->lastDiscriminator + 1) & 0x1ffff;
    manager->lastDiscriminator = generation;
    if (generation == 0) {
        manager->lastDiscriminator = ++generation;
    }
    AnmId id((vm->poolIndex & 0x7fff) | (generation << 15));
    vm->id = id.value;
    return id;
}

} // namespace th18
