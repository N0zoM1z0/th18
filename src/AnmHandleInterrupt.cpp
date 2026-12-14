#include "AnmManager.hpp"

namespace th18 {

void AnmId::Interrupt(int interrupt)
{
    InterruptAnm(value, interrupt);
}

void AnmId::ReplaceScript(int script)
{
    AnmManager* manager = g_AnmManager;
    AnmVm* vm = manager->FindVm(value);
    if (vm != NULL) {
        AnmLoaded* file = manager->loaded[vm->anmSlot];
        vm->anchorFlags.visible = 0;
        vm->instructionOffset = -1;
        value = file->CreateScript(script, -1, NULL).value;
        vm->anmSlot = file->slot;
        vm->spriteAnmSlot = file->slot;
    }
}

} // namespace th18
