#include "AnmManager.hpp"
#include "GameThread.hpp"

namespace th18 {

int __fastcall TickAnmWorld(void* argument)
{
    if (g_GameThread) {
        unsigned int flags = g_GameThread->anmFreezeFlags;
        if (((flags >> 2) | flags) & 1) {
            if (flags & 2) return 1;
        }
    }
    return static_cast<AnmManager*>(argument)->TickWorld();
}

int __fastcall TickAnmOverlay(void* argument)
{
    return static_cast<AnmManager*>(argument)->TickOverlay();
}

} // namespace th18
