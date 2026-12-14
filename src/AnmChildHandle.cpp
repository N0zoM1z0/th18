#include "AnmManager.hpp"

namespace th18 {

// 0x00489230
AnmVm* AnmId::FindChild(int script, int occurrence)
{
    AnmManager* manager = g_AnmManager;
    if (manager->FindVm(value) == NULL) {
        value = 0;
        return NULL;
    }

    AnmVm* vm = manager->FindVm(value);
    if (vm == NULL) {
        value = 0;
    }
    return vm->FindChild(script, occurrence);
}

} // namespace th18
