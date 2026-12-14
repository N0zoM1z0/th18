#include "AnmVm.hpp"

namespace th18 {

void AnmVm::StartScaleInterpolation(int duration, int mode, const Vec2& start, const Vec2& end)
{
    scaleInterpolation.duration = duration;
    scaleInterpolation.mode = mode;
    scaleInterpolation.initial = start;
    scaleInterpolation.goal = end;
    scaleInterpolation.timer.Reset();
}

void AnmVm::StartSecondaryScaleInterpolation(int duration, int mode, const Vec2& start, const Vec2& end)
{
    secondaryScaleInterpolation.duration = duration;
    secondaryScaleInterpolation.mode = mode;
    secondaryScaleInterpolation.initial = start;
    secondaryScaleInterpolation.goal = end;
    secondaryScaleInterpolation.timer.Reset();
}

void AnmVm::StartUvScaleInterpolation(int duration, int mode, const Vec2& start, const Vec2& end)
{
    uvScaleInterpolation.duration = duration;
    uvScaleInterpolation.mode = mode;
    uvScaleInterpolation.initial = start;
    uvScaleInterpolation.goal = end;
    uvScaleInterpolation.timer.Reset();
}

void AnmVm::StartSecondaryAlphaInterpolation(int duration, int mode, unsigned char start, unsigned char end)
{
    secondaryAlphaInterpolation.duration = duration;
    secondaryAlphaInterpolation.mode = mode;
    secondaryAlphaInterpolation.initial = start;
    secondaryAlphaInterpolation.goal = end;
    secondaryAlphaInterpolation.timer.Reset();
    if ((anchorFlagsRaw & 0xe0000) == 0) {
        anchorFlagsRaw = (anchorFlagsRaw & ~0xc0000u) | 0x20000;
    }
}

} // namespace th18
