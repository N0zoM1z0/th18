#include "CardDefinition.hpp"
#include "Replay.hpp"
#include "ScoreFile.hpp"
#include "Rng.hpp"

namespace th18 {

// 0x00416E10. 2 marks a guaranteed stage-specific offer,
// 1 marks an ordinary eligible offer, and 0 excludes the card.
int __fastcall CardStageAvailability(const CardDefinition* card)
{
    switch (card->stageRule) {
    case 0:
        return 1;
    case 1:
        return g_GameState.run.stage == 1 ? 2 : (g_ScoreData->status.cardFlags[card->id] != 0);
    case 2:
        return g_GameState.run.stage == 2 ? 2 : (g_ScoreData->status.cardFlags[card->id] != 0);
    case 3:
        return g_GameState.run.stage == 3 ? 2 : (g_ScoreData->status.cardFlags[card->id] != 0);
    case 4:
        return g_GameState.run.stage == 4 ? 2 : (g_ScoreData->status.cardFlags[card->id] != 0);
    case 5:
        return g_GameState.run.stage == 5 ? 2 : (g_ScoreData->status.cardFlags[card->id] != 0);
    case 6:
        if (g_GameState.run.stage == 1 || g_GameState.run.stage == 2) return 1;
        return g_EffectsRng.Next32() % 5 == 0;
    case 7:
        if (g_GameState.run.stage == 1 || g_GameState.run.stage == 2 || g_GameState.run.stage == 3) return 1;
        return g_EffectsRng.Next32() % 5 == 0;
    case 8:
        if (g_GameState.run.stage == 2 || g_GameState.run.stage == 3 || g_GameState.run.stage == 4) return 1;
        return g_EffectsRng.Next32() % 5 == 0;
    case 9:
        if (g_GameState.run.stage == 3 || g_GameState.run.stage == 4 || g_GameState.run.stage == 5) return 1;
        return g_EffectsRng.Next32() % 5 == 0;
    case 10:
        if (g_GameState.run.stage == 4 || g_GameState.run.stage == 5) return 1;
        return g_EffectsRng.Next32() % 5 == 0;
    case 11:
        if ((unsigned int)(g_GameState.run.stage - 1) > 4) return 0;
        break;
    case 12:
        break;
    default:
        return 0;
    }
    return g_ScoreData->status.cardFlags[card->id] != 0;
}

} // namespace th18
