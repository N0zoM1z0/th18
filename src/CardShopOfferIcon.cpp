#include "CardShop.hpp"
#include "AbilityCards.hpp"

namespace th18 {

// 0x004091A0
AnmId __stdcall CreateShopOfferIcon(const Vec3* position, int script, const CardDefinition* card)
{
    AnmId id;
    id = g_AbilityCardManager->cardAnm->CreateOverlayFrontAt(script, position, 0);
    AnmManager* manager = g_AnmManager;
    AnmVm* vm = manager->FindVm(id.value);
    if (vm == NULL) {
        id.value = 0;
        vm = &manager->fallbackVm;
    }
    vm->RunScript();
    manager = g_AnmManager;
    vm = manager->FindVm(id.value);
    if (vm != NULL) {
        manager->loaded[vm->anmSlot]->SetSprite(vm, card->trophySprite);
    }
    return id;
}

} // namespace th18
