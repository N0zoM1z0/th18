#include "Replay.hpp"
#include "GameThread.hpp"
#include "ScoreFile.hpp"
#include "SoundWave.hpp"

namespace th18 {

extern int g_NextGameMode; // 0x004CD5E8

void GameState::AccumulatePlayTime()
{
    if (g_GameThread->replayPlayback || g_NextGameMode == -1 || g_NextGameMode == 3) {
        return;
    }
    double elapsed = GetSoundTime() - playTimeStart;
    if (elapsed >= 0.0) {
        int64_t time = (int64_t)(elapsed * 100.0);
        ScoreData* score = g_ScoreData;
        score->status.playCentiseconds += time;
        score->characters[g_GameState.run.character + g_GameState.run.unknown01C].playCentiseconds += time;
    }
    playTimeStart = GetSoundTime();
}

} // namespace th18
