#include "Input.hpp"
#include <stddef.h>

namespace th18 {

static_assert(offsetof(InputState, holdFrames) == 0x14, "Input hold counter offset");
static_assert(offsetof(InputState, totalHoldFrames) == 0x114, "Input total hold offset");
static_assert(offsetof(InputState, heldLong) == 0x22C, "Input held-long offset");

// 0x00404E90
void InputState::UpdateRepeats()
{
    unsigned int mask = 1;
    unsigned int bits = current;
    repeat = 0;
    heldLong = 0;
    for (unsigned int i = 0; i < 32; ++i, bits >>= 1, mask <<= 1) {
        if (bits & 1) {
            ++holdFrames[i];
            ++totalHoldFrames[i];
            if (holdFrames[i] >= 8) {
                heldLong |= mask;
            }
            if (holdFrames[i] >= 26) {
                repeat |= mask;
                holdFrames[i] -= 8;
            }
        } else {
            holdFrames[i] = 0;
            totalHoldFrames[i] = 0;
        }
    }
    rising = (current ^ previous) & current;
    falling = (current ^ previous) & ~current;
}

} // namespace th18
