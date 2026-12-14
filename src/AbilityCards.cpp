#include "AbilityCards.hpp"
#include <string.h>

namespace th18 {

// 0x00408AD0
unsigned int RefreshAbilityCards()
{
    unsigned int result = 0;
    for (AbilityCardNode* node = g_AbilityCardManager->cards.next; node != NULL; node = node->next) {
        result |= node->card->Refresh();
    }
    return result;
}

// 0x00408BA0
int __stdcall SaveAbilityCardStates(int* states)
{
    for (AbilityCardNode* node = g_AbilityCardManager->cards.next; node != NULL; node = node->next) {
        *states = node->card->SaveState();
        ++states;
    }
    *states = -1;
    return 0;
}

// 0x00418C70
int __stdcall SaveAbilityCardIds(int* ids, int)
{
    AbilityCardManager* manager = g_AbilityCardManager;
    AbilityCardNode* node = manager->cards.next;
    memset(ids, 0, 256 * sizeof(*ids));
    int count = 0;
    do {
        if (node == NULL) {
            break;
        }
        ++count;
        *ids++ = node->card->id;
        node = node->next;
    } while (count < 255);
    *ids = -1;
    if (manager->selected == NULL) {
        return -1;
    }
    return manager->selected->id;
}

// 0x00408B00
int AbilityCardManager::Select(int id)
{
    AbilityCardNode* node;
    if (id == -1) {
        if (selected == NULL) {
            node = &cards;
            while (node->next != NULL) {
                node = node->next;
            }
        } else {
            node = selected->link.previous;
        }
    } else {
        node = cards.next;
    }
    for (int i = cardCount; i != 0; --i) {
        if (node == NULL || node == &cards) {
            node = &cards;
            while (node->next != NULL) {
                node = node->next;
            }
        }
        AbilityCard* card = node->card;
        if (id < 0) {
            if (card->flags & 8) {
                if (selected == card) {
                    return 0;
                }
                selected = card;
                RefreshSelectedIcon();
                return 1;
            }
        } else if (card->id == id) {
            selected = card;
            RefreshSelectedIcon();
            return 1;
        }
        node = node->previous;
    }
    return 0;
}

} // namespace th18
