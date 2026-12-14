#include "PosVel.hpp"
#include "CollisionGeometry.hpp"

namespace th18 {

// 0x00402CC0
void PosVel::Step()
{
    switch (flags & 0xf) {
    case kMotionVelocity:
        position.x = velocity.x + position.x;
        position.y = velocity.y + position.y;
        position.z = velocity.z + position.z;
        break;
    case kMotionCircle: {
        Vec3 offset;
        offset.SetPolar(angle.value, radius);
        Vec3 next = {offset.x + velocity.x, velocity.y + offset.y, velocity.z + 0.0f};
        position = next;
        break;
    }
    case kMotionEllipse: {
        Vec3 offset;
        offset.SetPolar(NormalizeAngle((angle - ellipseAngle).value), radius);
        float x = ellipseRatio * offset.x;
        float sine = Sin(ellipseAngle.value);
        float cosine = Cos(ellipseAngle.value);
        Vec3 rotated;
        rotated.y = offset.y * cosine + x * sine;
        rotated.x = x * cosine - offset.y * sine;
        rotated.z = 0.0f;
        Vec3 next = {rotated.x + velocity.x, rotated.y + velocity.y, velocity.z + rotated.z};
        position = next;
        break;
    }
    case kMotionWave: {
        Vec2 previous(position.x, position.y);
        center.x = velocity.x + center.x;
        center.y = velocity.y + center.y;
        center.z = velocity.z + center.z;
        float side = Angle::Normalize(ellipseAngle.value + 1.5707964f);
        Vec3 offset;
        offset.SetPolar(NormalizeAngle(side), Sin(waveAngle.value) * radius * g_AnmGameSpeed);
        Vec3 next = {offset.x + center.x, center.y + offset.y, center.z + 0.0f};
        position = next;
        angle = DirectionAngle(position.y - previous.y, position.x - previous.x);
        break;
    }
    }
    position.x = FloorCoordinate(position.x * 100.0f) / 100.0f;
    position.y = FloorCoordinate(position.y * 100.0f) / 100.0f;
}

} // namespace th18
