#include "PosVel.hpp"
#include "CollisionGeometry.hpp"

namespace th18 {

// 0x00402BF0
void PosVel::UpdateSecondaryFields()
{
    switch (flags & 0xf) {
    case kMotionVelocity:
        velocity.SetPolar(angle.value, speed * g_AnmGameSpeed);
        break;
    case kMotionCircle:
    case kMotionEllipse:
        radius += radialSpeed * g_AnmGameSpeed;
        angle = angle.value + speed * g_AnmGameSpeed;
        break;
    case kMotionWave:
        waveAngle += radialSpeed * g_AnmGameSpeed;
        velocity.SetPolar(ellipseAngle.value, speed * g_AnmGameSpeed);
        velocity.z = 0.0f;
        break;
    }
}

} // namespace th18
