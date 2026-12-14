#include "FrameTimer.hpp"

namespace th18 {

// 0x00405D10
void FrameTimer::SetFrame(int frame)
{
    if (!(flags & 1)) {
        speedIndex = 0;
        flags |= 1;
    }
    current = frame;
    float value = (float)frame;
    previous = --frame;
    fraction = value;
}

} // namespace th18
