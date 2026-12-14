#include "CardDefinition.hpp"
#include "AbilityCards.hpp"
#include "ScoreFile.hpp"
#include "Rng.hpp"
#include <string.h>

namespace th18 {

// 0x00416F50
int __fastcall ChooseShopCard(const CardDefinition** result, int minTier, int maxTier,
                              const CardDefinition* const* excluded, int excludedCount)
{
    const CardDefinition* weighted[56 * 10];
    int count = 0;
    memset(weighted, 0, sizeof(weighted));
    for (int id = 0; id < 56; ++id) {
        if (g_AbilityCardManager->cardCounts[id] != 0 && !FindCardDefinition(id).allowDuplicates) {
            continue;
        }
        if (CardStageAvailability(&FindCardDefinition(id)) != 1) {
            continue;
        }
        if (FindCardDefinition(id).shopTier < minTier ||
            FindCardDefinition(id).shopTier > maxTier ||
            FindCardDefinition(id).shopWeight == 0 ||
            FindCardDefinition(id).shopWeight == 6) {
            continue;
        }
        for (int i = 0; i < excludedCount; ++i) {
            if (excluded[i]->id == id) {
                goto nextCard;
            }
        }
        {
            const CardDefinition* card = LookupCardDefinition(id);
            for (int i = 0; i < card->shopWeight; ++i) {
                weighted[count++] = card;
            }
            if (g_ScoreData->status.cardFlags[id] == 0) {
                for (int i = 0; i < 5; ++i) {
                    weighted[count++] = card;
                }
            }
        }
    nextCard:;
    }
    if (count != 0) {
        *result = weighted[g_EffectsRng.Next32() % (unsigned int)count];
    }
    return count;
}

} // namespace th18
