#include "AnmManager.hpp"
#include <string.h>

namespace th18 {

void AnmLoaded::InitializeScript(AnmVm* vm, int script)
{
    if (scripts[script] && !scriptLoadBlocked) {
        vm->scriptId = script;
        vm->anmSlot = slot;
        vm->spriteAnmSlot = slot;
        vm->anchorFlags.unknown11 = 0;
        vm->renderFlags.freezesWithWorld = 0;
        vm->scriptIndex = script;
        vm->renderFlags.freezesAfterFirstRun = 1;
        vm->instructionOffset = 0;
        vm->elapsedTime.Reset();
        vm->scriptTime.Reset();
        vm->anchorFlags.visible = 0;
        vm->RunScript();
        ++g_AnmManager->scriptsInitialized;
        if ((vm->renderFlagsRaw & 0x30000) == 0x20000) {
            vm->renderFlags.freezesAfterFirstRun = 0;
            vm->renderFlags.freezesWithWorld = 1;
        }
    } else {
        memset(vm, 0, sizeof(*vm));
    }
}

void AnmLoaded::RestartPrototype(AnmVm* vm, int)
{
    Vec3 saved = vm->position;
    LoadPrototype(vm, 7);
    vm->position = saved;
    vm->elapsedTime.Reset();
    vm->scriptTime.Reset();
}

} // namespace th18
