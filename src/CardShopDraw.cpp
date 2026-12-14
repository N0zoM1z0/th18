#include "CardShop.hpp"
#include "AbilityCards.hpp"
#include "Gui.hpp"
#include "GameThread.hpp"
#include "Replay.hpp"

namespace th18 {

// 0x00418990
int CardShop::Draw()
{
    if (g_PauseController != NULL && g_PauseController->paused != 0) {
        return kContinue;
    }
    if (state != 2 && (unsigned int)(state - 6) > 2) {
        return kContinue;
    }
    Vec3 textPosition;
    textPosition.x = (position.x + 0.0f) * 0.5f;
    textPosition.y = (position.y + 86.0f) * 0.5f;
    textPosition.z = (position.z + 0.0f) * 0.5f;
    g_AsciiManager->font = 6;
    g_AsciiManager->horizontalAlignment = 0;
    g_AsciiManager->verticalAlignment = 1;
    g_AsciiManager->color = 0xffd0d0d0;
    g_AsciiManager->shadow = 0xff000000;
    g_AsciiManager->DrawText(&textPosition, "Money %d  (+%d)", g_GameState.run.shopFunds,
                            g_GameState.run.power - 100);
    AsciiManager* ascii = g_AsciiManager;
    ascii->font = 0;
    ascii->horizontalAlignment = 1;
    ascii->color = 0xffffffff;
    ascii->shadow = 0xff000000;
    ascii->verticalAlignment = 1;
    textPosition.x = (position.x + 0.0f) * 0.5f;
    textPosition.y = (position.y + 412.0f) * 0.5f;
    textPosition.z = (position.z + 0.0f) * 0.5f;
    ascii->font = 6;
    ascii->horizontalAlignment = 0;
    int tier = offers[offerCursor.selected]->shopTier;
    int price = CardPrice(tier);
    ascii->color = g_GameState.run.shopFunds >= price ? g_CardPriceColors[tier] : 0xff606060;
    ascii->shadow = 0xff000000;
    ascii->DrawText(&textPosition, "Cost %d", CardPrice(offers[offerCursor.selected]->shopTier));
    g_AsciiManager->color = 0xffffffff;
    g_AsciiManager->shadow = 0xff000000;
    g_AsciiManager->font = 0;
    g_AsciiManager->horizontalAlignment = 1;
    g_AsciiManager->verticalAlignment = 1;
    return kContinue;
}

} // namespace th18
