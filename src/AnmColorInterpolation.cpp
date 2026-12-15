#include "AnmVm.hpp"

namespace th18 {

__declspec(noinline) void AnmVm::StartColorInterpolation(int duration, int mode, const AnmRgb& start, const AnmRgb& end)
{
    Int3 zero = {0, 0, 0};
    colorInterpolation.duration = duration;
    colorInterpolation.tangentStart = zero;
    colorInterpolation.tangentEnd = zero;
    colorInterpolation.mode = mode;
    Int3 initial = {start.blue, start.green, start.red};
    Int3 goal = {end.blue, end.green, end.red};
    colorInterpolation.initial = initial;
    colorInterpolation.goal = goal;
    colorInterpolation.timer.Reset();
}

__declspec(noinline) void AnmVm::StartSecondaryColorInterpolation(int duration, int mode, const AnmRgb& start, const AnmRgb& end)
{
    Int3 zero = {0, 0, 0};
    secondaryColorInterpolation.duration = duration;
    secondaryColorInterpolation.tangentStart = zero;
    secondaryColorInterpolation.tangentEnd = zero;
    secondaryColorInterpolation.mode = mode;
    Int3 initial = {start.blue, start.green, start.red};
    Int3 goal = {end.blue, end.green, end.red};
    secondaryColorInterpolation.initial = initial;
    secondaryColorInterpolation.goal = goal;
    secondaryColorInterpolation.timer.Reset();
    if ((anchorFlagsRaw & 0xe0000) == 0) {
        anchorFlagsRaw = (anchorFlagsRaw & ~0xc0000u) | 0x20000;
    }
}

} // namespace th18
