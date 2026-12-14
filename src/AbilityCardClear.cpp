#include "AbilityCards.hpp"
#include "ScoreFile.hpp"
#include <string.h>

namespace th18 {

// 0x00407DA0
void AbilityCardManager::Clear(int restoreDefaults)
{
    for (AbilityCardNode* node = cards.next; node != NULL; ) {
        AbilityCard* card = node->card;
        node = node->next;
        if (card != NULL) {
            card->Destroy(1);
        }
    }
    cards.card = reinterpret_cast<AbilityCard*>(this);
    cards.next = NULL;
    cards.previous = NULL;
    cards.alternate = NULL;
    cardCount = 0;
    activeCount = 0;
    equipmentCount = 0;
    passiveCount = 0;
    displayScale = 1.0f;
    selected = NULL;
    g_AnmManager->DeleteFileVms(g_AnmManager->loaded[30]);
    DeleteAnm(selectedIcon.value);
    selectedIcon.value = 0;
    AnmManager* manager = g_AnmManager;
    manager->DeleteFileVms(manager->loaded[31]);
    for (int i = 0; i < 256; ++i) {
        AnmVm* vm = manager->FindVm(cardIcons[i].value);
        if (vm != NULL && !vm->renderFlags.preventDeletion) {
            vm->renderFlags.unknown8Flag = 0;
            vm->renderFlags.pendingDeletion = 1;
            for (AnmVmNode* child = vm->childList.next; child != NULL; child = child->next) {
                manager->DeleteVm(child->vm);
            }
        }
        cardIcons[i].value = 0;
    }
    if (restoreDefaults) {
        for (int i = 0; i < 56; ++i) {
            cardCounts[i] = 0;
        }
        for (int i = 0; i < g_ScoreData->status.defaultCardCount[defaultSet]; ++i) {
            AddCard(g_ScoreData->status.defaultCards[defaultSet][i], 1);
        }
    }
}

} // namespace th18
