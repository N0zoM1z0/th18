#include "AnmManager.hpp"

namespace th18 {

// 0x00488E30
AnmVm* AnmId::Resolve()
{
    AnmVm* vm = g_AnmManager->FindVm(value);
    if (vm == NULL) {
        value = 0;
    }
    return vm;
}

// 0x00488E70
void AnmId::EnableHierarchy()
{
    AnmVm* vm = g_AnmManager->FindVm(value);
    if (vm != NULL) {
        vm->EnableHierarchy();
    }
}

// 0x00488EB0
void AnmId::DisableHierarchy()
{
    AnmVm* vm = g_AnmManager->FindVm(value);
    if (vm != NULL) {
        vm->DisableHierarchy();
    }
}

// 0x00488CF0
void __stdcall DeleteAnm(unsigned int id)
{
    AnmManager* manager = g_AnmManager;
    AnmVm* vm = manager->FindVm(id);
    if (vm != NULL && !vm->renderFlags.preventDeletion) {
        vm->renderFlags.unknown8Flag = 0;
        vm->renderFlags.pendingDeletion = 1;
        for (AnmVmNode* node = vm->childList.next; node != NULL; node = node->next) {
            manager->DeleteVm(node->vm);
        }
    }
}

// 0x00488F50
void AnmId::Delete()
{
    DeleteAnm(value);
    value = 0;
}

// 0x00488F70
void AnmId::SetInheritedPosition(const Vec3* position)
{
    AnmVm* vm = g_AnmManager->FindVm(value);
    if (vm != NULL) {
        vm->inheritedPosition = *position;
    }
}

// 0x00488BE0
void __stdcall InterruptAnm(unsigned int id, int interrupt)
{
    AnmVm* vm = g_AnmManager->FindVm(id);
    if (vm != NULL) {
        if (vm->interruptCallback != 0) {
            g_AnmInterruptCallbacks[vm->interruptCallback](vm, interrupt);
        }
        vm->interrupt = interrupt;
        for (AnmVmNode* node = vm->childList.next; node != NULL; node = node->next) {
            AnmVm* child = node->vm;
            if (child->interruptCallback != 0) {
                g_AnmInterruptCallbacks[child->interruptCallback](child, interrupt);
            }
            child->interrupt = interrupt;
        }
    }
}

} // namespace th18
