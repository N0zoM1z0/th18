#include "ScoreFile.hpp"
#include "Replay.hpp"
#include "ReplayTiming.hpp"
#include <time.h>
#include <string.h>

namespace th18 {

int CharacterScores::InsertCurrentScore()
{
    int difficulty = g_GameState.run.difficulty;
    ScoreEntry* entry = scores[difficulty];
    unsigned int score = g_GameState.run.unknown020;
    int rank = 0;
    for (; rank < 10; ++rank, ++entry) {
        if (entry->score <= score) break;
    }
    if (rank == 10) return -1;

    if (rank < 9) {
        for (int i = 9; i > rank; --i) {
            ScoreEntry* row = scores[difficulty];
            row[i] = row[i - 1];
            if (i - 1 > rank) difficulty = g_GameState.run.difficulty;
        }
        score = g_GameState.run.unknown020;
    }

    entry->score = score;
    entry->continues = (signed char)g_GameState.run.unknown028;
    entry->stage = (signed char)g_GameState.run.stage;
    _time64(&entry->date);
    const ReplayTimingStatistics* timing = g_ReplayTimingStatistics;
    memcpy(entry->name, "        ", sizeof(entry->name));
    entry->slowdown = 100.0f -
        (float)(timing->elapsedFrames / timing->expectedFrames) * 100.0f;
    return rank;
}

} // namespace th18
