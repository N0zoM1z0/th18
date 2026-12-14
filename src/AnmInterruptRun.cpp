#include "AnmManager.hpp"

namespace th18 {

// 0x00488C60
void __stdcall InterruptAndRunAnm(unsigned int id, int interrupt)
{
    AnmVm* vm = g_AnmManager->FindVm(id);
    if (vm == NULL) {
        return;
    }
    if (vm->interruptCallback != 0) {
        g_AnmInterruptCallbacks[vm->interruptCallback](vm, interrupt);
    }
    vm->interrupt = interrupt;
    vm->RunScript();

    for (AnmVmNode* node = vm->childList.next; node != NULL; node = node->next) {
        AnmVm* child = node->vm;
        if (child->interruptCallback != 0) {
            g_AnmInterruptCallbacks[child->interruptCallback](child, interrupt);
        }
        child->interrupt = interrupt;
        node->vm->RunScript();
    }
}

} // namespace th18
