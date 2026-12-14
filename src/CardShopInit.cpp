#include "CardShop.hpp"
#include "AbilityCards.hpp"

namespace th18 {

// 0x00416C80
void CardShop::SetState(int newState)
{
    state = newState;
    stateTime.Reset();
}

// 0x004171B0
int CardShop::Init(const Vec3* pos)
{
    UpdateFunction* function = CreateUpdateFunction(CardShopTick);
    function->flags |= kActive;
    function->argument = this;
    RegisterTick(function, 12);
    tick = function;
    function = CreateUpdateFunction(CardShopDraw);
    function->flags |= kActive;
    function->argument = this;
    RegisterDraw(function, 81);
    draw = function;
    tick->flags |= kActive;
    draw->flags |= kActive;
    stateTime.Reset();
    animationTime.Reset();
    inputTime.Reset();
    position = *pos;
    commandCursor.count = 2;
    commandCursor.Select(0);
    commandCursor.wrap = 1;

    const CardDefinition* candidates[56];
    offerCount = 0;
    if (ChooseShopCard(candidates, 10, 14, candidates, 0) != 0) {
        ++offerCount;
    }
    for (AbilityCardNode* node = g_AbilityCardManager->cards.next; node != NULL; node = node->next) {
        if (node->card->id == 38) {
            if (ChooseShopCard(candidates + offerCount, 1, 14, candidates, offerCount) != 0) {
                ++offerCount;
            }
            break;
        }
    }
    if (ChooseShopCard(candidates + offerCount, 7, 9, candidates, offerCount) != 0) {
        ++offerCount;
    }
    for (AbilityCardNode* node = g_AbilityCardManager->cards.next; node != NULL; node = node->next) {
        if (node->card->id == 38) {
            if (ChooseShopCard(candidates + offerCount, 1, 14, candidates, offerCount) != 0) {
                ++offerCount;
            }
            break;
        }
    }
    if (ChooseShopCard(candidates + offerCount, 1, 6, candidates, offerCount) != 0) {
        ++offerCount;
    }
    for (AbilityCardNode* node = g_AbilityCardManager->cards.next; node != NULL; node = node->next) {
        if (node->card->id == 38) {
            if (ChooseShopCard(candidates + offerCount, 1, 14, candidates, offerCount) != 0) {
                ++offerCount;
            }
            break;
        }
    }
    for (int id = 0; id < 56; ++id) {
        if (g_AbilityCardManager->cardCounts[id] != 0 && !FindCardDefinition(id).allowDuplicates) {
            continue;
        }
        if (CardStageAvailability(&FindCardDefinition(id)) == 1 &&
            FindCardDefinition(id).shopWeight == 0) {
            candidates[offerCount++] = &FindCardDefinition(id);
        }
    }
    for (int id = 0; id < 56; ++id) {
        if (g_AbilityCardManager->cardCounts[id] != 0 && !FindCardDefinition(id).allowDuplicates) {
            continue;
        }
        if (CardStageAvailability(&FindCardDefinition(id)) == 2) {
            candidates[offerCount++] = &FindCardDefinition(id);
        }
    }

    int count = 0;
    for (int i = 0; i < offerCount; ++i) {
        const CardDefinition* candidate = candidates[i];
        // The original checks the existing slot at i, not the loop index j.
        for (int j = 0; j < i; ++j) {
            if (offers[i] == candidate) {
                goto nextOffer;
            }
        }
        offers[count++] = candidate;
    nextOffer:;
    }
    offerCount = count;
    offerCursor.count = count;
    offerCursor.Select(0);
    offerCursor.wrap = 0;
    for (AbilityCardNode* node = g_AbilityCardManager->cards.next; node != NULL; node = node->next) {
        if (node->card->id == 0) {
            ownsCardZero = 1;
            return 0;
        }
    }
    ownsCardZero = 0;
    return 0;
}

} // namespace th18
