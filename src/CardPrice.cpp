#include "CardDefinition.hpp"
#include "AbilityCards.hpp"

namespace th18 {

// 0x00416DD0
int __fastcall CardPrice(int tier)
{
    int price = g_CardPrices[tier];
    for (AbilityCardNode* node = g_AbilityCardManager->cards.next; node != NULL; node = node->next) {
        if (node->card->id == 39) {
            price = price * 5 / 10;
            break;
        }
    }
    return price;
}

} // namespace th18
