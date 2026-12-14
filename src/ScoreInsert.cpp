#include "ScoreFile.hpp"
#include "Replay.hpp"
#include "ReplayTiming.hpp"
#include <time.h>
#include <string.h>

namespace th18 {

int CharacterScores::InsertCurrentScore()
{
    ScoreEntry* entry = scores[g_GameState.run.difficulty];
    for (unsigned int rank = 0; rank < 10; ++rank, ++entry) {
        if (entry->score <= g_GameState.run.unknown020) {
            for (int i = 9; i > (int)rank; --i) {
                scores[g_GameState.run.difficulty][i] = scores[g_GameState.run.difficulty][i - 1];
            }
            entry->score = g_GameState.run.unknown020;
            entry->continues = (signed char)g_GameState.run.unknown028;
            entry->stage = (signed char)g_GameState.run.stage;
            _time64(&entry->date);
            strcpy(entry->name, "        ");
            entry->slowdown = 100.0f -
                (float)(g_ReplayTimingStatistics->elapsedFrames / g_ReplayTimingStatistics->expectedFrames) * 100.0f;
            return rank;
        }
    }
    return -1;
}

} // namespace th18
