#include "Replay.hpp"
#include "GameThread.hpp"
#include "Input.hpp"
#include "SoundWave.hpp"

namespace th18 {

int __fastcall ReplayFastForward(void* argument)
{
    ReplayManager* replay = static_cast<ReplayManager*>(argument);
    if (!g_GameThread || replay->mode != 1) {
        return 1;
    }
    if (!(g_HardwareInput.current & 0x201)) {
        if (replay->fastForward) {
            const int musicFrame = g_GameState.run.unknown014 - 8;
            BgmStream* stream = g_SoundManager.stream;
            stream->SeekSeconds((double)musicFrame / 60.0);
        }
        replay->fastForward = 0;
        return 1;
    }
    const int frame = replay->frameCounter;
    replay->fastForward = 1;
    return frame % 8 != 0 ? 6 : 1;
}

} // namespace th18
