#include "CardShop.hpp"
#include "AbilityCards.hpp"
#include "GameThread.hpp"
#include "Replay.hpp"
#include "PlayerOptions.hpp"
#include "Gui.hpp"
#include "Input.hpp"

namespace th18 {

extern InputState g_PlayerInput; // 0x004CA484
extern InputState g_MenuInput; // 0x004CA6F8

// 0x00417880
void CardShop::Finish()
{
    if (this == NULL) {
        return;
    }
    g_HardwareInput.ResetAuxiliary();
    g_PlayerInput.ResetAuxiliary();
    g_MenuInput.ResetAuxiliary();
    ReplayManager* replay = g_ReplayManager;
    if (replay != NULL) {
        if (!g_GameThread->replayPlayback) {
            ReplaySnapshot* snapshot = replay->snapshots[g_GameState.run.stage];
            snapshot->selectedCard = SaveAbilityCardIds(snapshot->cardIds, 0);
            SaveAbilityCardStates(snapshot->cardStates);
            snapshot->run = g_GameState.run;
            RefreshAbilityCards();
        } else {
            ReplaySnapshot* snapshot = replay->playbackStages[g_GameState.run.stage].snapshot;
            if (snapshot->run.stage != g_GameState.run.stage) {
                Destroy(0);
                return;
            }
            g_AbilityCardManager->Clear(0);
            for (int i = 0; i < 256; ++i) {
                if (snapshot->cardIds[i] < 0) {
                    break;
                }
                g_AbilityCardManager->AddCard(snapshot->cardIds[i], 3);
            }
            g_AbilityCardManager->Select(snapshot->selectedCard);
            int* state = snapshot->cardStates;
            for (AbilityCardNode* node = g_AbilityCardManager->cards.next; node != NULL; node = node->next) {
                node->card->LoadState(*state++);
            }
            g_GameState.run = snapshot->run;
            for (AbilityCardNode* node = g_AbilityCardManager->cards.next; node != NULL; node = node->next) {
                node->card->Refresh();
            }
        }
        g_Player->ResetOptionAnimations();
        g_Player->options.Rebuild(0);
        g_Player->options.Rebuild(0);
        g_Gui->UpdateLives(g_GameState.run.lives, g_GameState.run.lifeFragments, g_GameState.run.lifeCapacity);
        g_Gui->UpdateBombs(g_GameState.run.bombs, g_GameState.run.bombFragments, g_GameState.run.bombCapacity);
    }
    Destroy(0);
}

} // namespace th18
