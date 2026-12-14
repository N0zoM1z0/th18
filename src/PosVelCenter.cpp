#include "PosVel.hpp"

namespace th18 {

// 0x00402F90
void PosVel::StepFromCenter()
{
    if ((flags & 0xf) == kMotionWave) {
        center = position;
    }
    Step();
}

} // namespace th18
