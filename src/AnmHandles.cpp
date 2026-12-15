#include "AnmManager.hpp"

namespace th18 {

// 0x00488B40
AnmVm* AnmManager::FindVm(unsigned int id)
{
    if (id == 0) {
        return NULL;
    }
    int slot = id & 0x7fff;
    if (slot == 0x7fff) {
        for (AnmVmNode* node = dynamicList; node != NULL; node = node->next) {
            if (node->vm->id == id) {
                return node->vm;
            }
        }
        for (AnmVmNode* node = secondaryDynamicList; node != NULL; node = node->next) {
            if (node->vm->id == id) {
                return node->vm;
            }
        }
        return NULL;
    }
    if (!pool[slot].alive) {
        return NULL;
    }
    if (pool[slot].vm.id != id) {
        return NULL;
    }
    return &pool[slot].vm;
}

// 0x00488EF0
void AnmVm::EnableHierarchy()
{
    anchorFlags.hierarchyEnabled = 1;
    for (AnmVmNode* node = childList.next; node != NULL; node = node->next) {
        node->vm->EnableHierarchy();
    }
}

// 0x00488F20
void AnmVm::DisableHierarchy()
{
    anchorFlags.hierarchyEnabled = 0;
    for (AnmVmNode* node = childList.next; node != NULL; node = node->next) {
        node->vm->DisableHierarchy();
    }
}

// 0x00488D50
__declspec(noinline) void AnmManager::DeleteVm(AnmVm* vm)
{
    if (vm != NULL && !vm->renderFlags.preventDeletion) {
        vm->renderFlags.unknown8Flag = 0;
        vm->renderFlags.pendingDeletion = 1;
        for (AnmVmNode* node = vm->childList.next; node != NULL; node = node->next) {
            DeleteVm(node->vm);
        }
    }
}

// 0x004890B0
AnmVm* AnmVm::FindChild(int script, int occurrence)
{
    for (AnmVmNode* node = &childList; node != NULL; node = node->next) {
        AnmVm* child = node->vm;
        if (child == NULL || child == this) {
            continue;
        }
        if (child->scriptId == script || script == -1) {
            if (occurrence == 0) {
                return child;
            }
            --occurrence;
        }
        if (child->childList.next != NULL) {
            AnmVm* result = child->FindChild(script, occurrence);
            if (result != NULL) {
                return result;
            }
        }
        if (scriptId == -2 && node->next == NULL) {
            return node->vm;
        }
    }
    return NULL;
}

} // namespace th18
