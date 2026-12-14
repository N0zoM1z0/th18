#include "AbilityCards.hpp"

namespace th18 {

// 0x00408C30
void AbilityCardManager::RefreshSelectedIcon()
{
    if (selected == NULL) {
        AnmVm* vm = g_AnmManager->FindVm(selectedIcon.value);
        if (vm != NULL) {
            vm->DisableHierarchy();
        }
        return;
    }

    CardIconData* icon = selected->icon;
    AnmManager* manager = g_AnmManager;
    AnmVm* vm = manager->FindVm(selectedIcon.value);
    if (vm != NULL) {
        vm->EnableHierarchy();
    }
    vm = selectedIcon.FindChild(4, 0);
    if (vm != NULL) {
        AnmLoaded* file = manager->loaded[vm->anmSlot];
        if (file != NULL) {
            file->SetSprite(vm, icon->sprite);
        }
    }
    vm = selectedIcon.FindChild(3, 0);
    if (vm != NULL) {
        AnmLoaded* file = manager->loaded[vm->anmSlot];
        if (file != NULL) {
            file->SetSprite(vm, icon->sprite);
        }
    }
}

} // namespace th18
