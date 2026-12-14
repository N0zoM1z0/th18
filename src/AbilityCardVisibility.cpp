#include "AbilityCards.hpp"

namespace th18 {

// 0x004094C0
void HideCardIcons()
{
    AbilityCardManager* cards = g_AbilityCardManager;
    for (int i = 0; i < cards->cardCount; ++i) {
        AnmVm* vm = g_AnmManager->FindVm(cards->cardIcons[i].value);
        if (vm != NULL) {
            vm->DisableHierarchy();
        }
        vm = g_AnmManager->FindVm(cards->activeIcons[i].value);
        if (vm != NULL) {
            vm->DisableHierarchy();
        }
    }
    AnmVm* vm = g_AnmManager->FindVm(cards->selectedIcon.value);
    if (vm != NULL) {
        vm->DisableHierarchy();
    }
}

} // namespace th18
