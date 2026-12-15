#include "FrameTimer.hpp"

namespace th18 {

// Used out of line by the animation VM's time-shift instruction.
__declspec(noinline) void FrameTimer::AdvanceFraction(float delta)
{
    float next = fraction + delta;
    previous = current;
    fraction = next;
    current = (int)next;
}

} // namespace th18
