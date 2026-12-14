#include "AbilityCards.hpp"
#include "GameThread.hpp"

namespace th18 {

// 0x00408D00
void AbilityCardManager::RebuildIcons(int interruptMode)
{
    AnmManager* manager = g_AnmManager;
    for (int i = 0; i < 256; ++i) {
        AnmVm* vm = manager->FindVm(cardIcons[i].value);
        if (vm != NULL && !vm->renderFlags.preventDeletion) {
            vm->renderFlags.unknown8Flag = 0;
            vm->renderFlags.pendingDeletion = 1;
            for (AnmVmNode* node = vm->childList.next; node != NULL; node = node->next) {
                manager->DeleteVm(node->vm);
            }
        }
        cardIcons[i].value = 0;
    }
    if (g_GameThread != NULL) {
        Vec3 origin = {0.0f, 0.0f, 0.0f};
        CreateIconRow(&origin, activeCount, 0, interruptMode);
        origin.y = 130.0f;
        CreateIconRow(&origin, equipmentCount, 1, interruptMode);
        origin.y = 260.0f;
        CreateIconRow(&origin, passiveCount, 2, interruptMode);
    }
}

} // namespace th18
