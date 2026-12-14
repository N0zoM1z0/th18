#include "Replay.hpp"
#include <time.h>

namespace th18 {

// 0x00461E40
int __stdcall FinishReplayMetadata(int cleared)
{
    ReplayManager* replay = g_ReplayManager;
    _time64(&replay->dataHeader->timestamp);
    if (cleared) {
        replay->dataHeader->completionStage = cleared + 7;
    } else {
        replay->dataHeader->completionStage = g_GameState.run.stage;
    }
    return 0;
}

} // namespace th18
