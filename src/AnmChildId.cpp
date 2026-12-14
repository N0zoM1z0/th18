#include "AnmManager.hpp"

namespace th18 {

AnmId AnmId::FindChildId(int script, int)
{
    AnmManager* manager = g_AnmManager;
    if (manager->FindVm(value) == NULL) {
        value = 0;
        return AnmId();
    }

    AnmVm* vm = manager->FindVm(value);
    if (vm == NULL) {
        value = 0;
    }
    AnmVm* child = vm->FindChild(script, 0);
    return child ? AnmId(child->id) : AnmId();
}

void AnmId::SetColor(D3DCOLOR color)
{
    AnmVm* vm = g_AnmManager->FindVm(value);
    if (vm == NULL) {
        value = 0;
        return;
    }
    vm->color.packed = color;
}

} // namespace th18
