#include "Input.hpp"

namespace th18 {

void UpdateGameInputRepeats()
{
    unsigned int bits = g_HardwareInput.gameCurrent;
    unsigned int mask = 1;
    g_HardwareInput.gameRepeat = 0;
    g_HardwareInput.auxiliaryLong = 0;
    for (unsigned int i = 0; i < 32; ++i, bits >>= 1, mask <<= 1) {
        if (bits & 1) {
            unsigned int held = ++g_HardwareInput.gameHoldFrames[i];
            ++g_HardwareInput.gameTotalHoldFrames[i];
            if (held >= 8) {
                g_HardwareInput.auxiliaryLong |= mask;
                held = g_HardwareInput.gameHoldFrames[i];
            }
            if (held >= 26) {
                g_HardwareInput.gameRepeat |= mask;
                g_HardwareInput.gameHoldFrames[i] -= 8;
            }
        } else {
            g_HardwareInput.gameHoldFrames[i] = 0;
            g_HardwareInput.gameTotalHoldFrames[i] = 0;
        }
    }
    unsigned int current = g_HardwareInput.gameCurrent;
    unsigned int changed = current ^ g_HardwareInput.gamePrevious;
    g_HardwareInput.gameRising = changed & current;
    g_HardwareInput.gameFalling = changed & ~current;
}

} // namespace th18
