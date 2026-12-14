#include "AbilityCards.hpp"

namespace th18 {

// 0x004080E0
void ResetAbilityCardsForStage()
{
    AbilityCardManager* cards = g_AbilityCardManager;
    cards->activeCount = 0;
    cards->equipmentCount = 0;
    cards->passiveCount = 0;
    AbilityCardNode* current = cards->cards.next;
    while (current != NULL) {
        AbilityCard* card = current->card;
        current = current->next;
        if (!(card->flags & 1)) {
            if (card->link.next != NULL) {
                card->link.next->previous = card->link.previous;
            }
            if (card->link.previous != NULL) {
                card->link.previous->next = card->link.next;
            }
            card->link.next = NULL;
            card->link.previous = NULL;
            card->Destroy(1);
            --cards->cardCount;
        } else {
            card->ResetForStage();
            if (card->flags & 8) {
                ++cards->activeCount;
            } else if (card->flags & 0x40) {
                ++cards->equipmentCount;
            } else {
                ++cards->passiveCount;
            }
        }
    }

    AnmManager* manager = g_AnmManager;
    manager->DeleteFileVms(manager->loaded[30]);
    manager->DeleteFileVms(manager->loaded[31]);
    cards->selected = NULL;

    AbilityCardNode* node = &cards->cards;
    if (node->next != NULL) {
        do {
            node = node->next;
        } while (node->next != NULL);
    }
    for (int i = cards->cardCount; i != 0; --i) {
        if (node == NULL || node == &cards->cards) {
            node = &cards->cards;
            for (AbilityCardNode* last = cards->cards.next; last != NULL; last = last->next) {
                node = last;
            }
        }
        if (node->card->flags & 8) {
            AbilityCard* card = node->card;
            if (card != NULL) {
                cards->selected = card;
                CardIconData* icon = card->icon;
                cards->selectedIcon.EnableHierarchy();
                AnmVm* vm = cards->selectedIcon.FindChild(4, 0);
                if (vm != NULL) {
                    int slot = vm->anmSlot;
                    AnmManager* anm = g_AnmManager;
                    AnmLoaded* file = anm->loaded[slot];
                    if (file != NULL) {
                        file->SetSprite(vm, icon->sprite);
                    }
                }
                vm = cards->selectedIcon.FindChild(3, 0);
                if (vm != NULL) {
                    int slot = vm->anmSlot;
                    AnmManager* anm = g_AnmManager;
                    AnmLoaded* file = anm->loaded[slot];
                    if (file != NULL) {
                        file->SetSprite(vm, icon->sprite);
                    }
                }
            }
            break;
        }
        node = node->previous;
    }
    for (int i = 0; i < 256; ++i) {
        cards->cardIcons[i].value = 0;
    }
}

} // namespace th18
