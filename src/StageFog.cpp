#include "StageMotion.hpp"

namespace th18 {

// 0x0041B7A0
void StageMotion::StartFog(int duration, int mode, const FogState* goal)
{
    fog.duration = duration;
    fog.mode = mode;
    fog.initial = currentFog;
    fog.goal = *goal;
    fog.timer.Reset();
}

} // namespace th18
