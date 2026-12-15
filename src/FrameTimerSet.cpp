#include "FrameTimer.hpp"

namespace th18 {

// 0x00405D10
__declspec(noinline) void FrameTimer::SetFrame(int frame)
{
    if (!(flags & 1)) {
        speedIndex = 0;
        flags |= 1;
    }
    current = frame;
    fraction = (float)current;
    previous = current - 1;
}

// 0x00418C40
__declspec(noinline) void FrameTimer::operator=(FrameTimer other)
{
    if (!(flags & 1)) {
        speedIndex = 0;
        flags |= 1;
    }
    current = other.current;
    fraction = (float)current;
    previous = current - 1;
}

} // namespace th18
