#include "Replay.hpp"
#include "GameThread.hpp"

namespace th18 {

int __fastcall ReplayAuxiliaryTick(void* argument)
{
    if (g_GameThread && (g_GameThread->anmFreezeFlags & 4)) return 1;
    return ReplayFastForward(argument);
}

} // namespace th18
