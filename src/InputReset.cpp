#include "Input.hpp"
#include <string.h>

namespace th18 {

// 0x00418CE0: reset the second bank of per-button counters.
void InputState::ResetAuxiliary()
{
    memset(holdFrames + 32, 0, 32 * sizeof(holdFrames[0]));
    memset(totalHoldFrames + 32, 0, 32 * sizeof(totalHoldFrames[0]));
    auxiliaryState[0] = 0;
    auxiliaryState[1] = 0;
    auxiliaryState[2] = 0;
    auxiliaryState[3] = 0;
    auxiliaryState[4] = 0;
    auxiliaryState[5] = 0;
    auxiliaryLong = 0;
}

} // namespace th18
