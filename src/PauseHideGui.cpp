#include "Gui.hpp"

namespace th18 {

void HidePauseGui()
{
    Gui* gui = g_Gui;
    AnmVm* vm = gui->pauseHiddenVm1;
    vm->anchorFlags.hierarchyEnabled = 0;
    for (AnmVmNode* node = vm->childList.next; node; node = node->next) {
        node->vm->DisableHierarchy();
    }
    vm = gui->pauseHiddenVm2;
    vm->anchorFlags.hierarchyEnabled = 0;
    for (AnmVmNode* node = vm->childList.next; node; node = node->next) {
        node->vm->DisableHierarchy();
    }
}

} // namespace th18
