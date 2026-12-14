#include "Replay.hpp"
#include "GameThread.hpp"
#include "Input.hpp"
#include "SoundWave.hpp"

namespace th18 {

int __fastcall ReplayFastForward(void* argument)
{
    ReplayManager* replay = static_cast<ReplayManager*>(argument);
    if (g_GameThread && replay->mode == 1) {
        if (!(g_HardwareInput.current & 0x201)) {
            if (replay->fastForward) {
                g_SoundManager.stream->SeekSeconds((double)(g_GameState.run.unknown014 - 8) / 60.0);
            }
            replay->fastForward = 0;
            return 1;
        }
        replay->fastForward = 1;
        return replay->frameCounter % 8 != 0 ? 6 : 1;
    }
    return 1;
}

} // namespace th18
