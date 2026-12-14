#pragma once

#include "Vector.hpp"
#include "Angle.hpp"
#include <stddef.h>

namespace th18 {

enum MotionMode {
    kMotionVelocity = 0,
    kMotionStationary = 1,
    kMotionCircle = 2,
    kMotionEllipse = 3,
    kMotionWave = 4
};

struct PosVel {
    Vec3 position;
    Vec3 center;
    float speed;
    Angle angle;
    float radius;
    float radialSpeed;
    Angle ellipseAngle;
    float ellipseRatio;
    Angle waveAngle;
    Vec3 velocity;
    unsigned int flags;

    void UpdateSecondaryFields(); // 0x00402BF0
    void Step(); // 0x00402CC0
    void StepFromCenter(); // 0x00402F90
};

static_assert(sizeof(PosVel) == 0x44, "Motion extent");
static_assert(offsetof(PosVel, angle) == 0x1C, "Motion angle");
static_assert(offsetof(PosVel, velocity) == 0x34, "Motion velocity");
static_assert(offsetof(PosVel, flags) == 0x40, "Motion mode bits");

float NormalizeAngle(float radians); // 0x004028F0
float AddNormalizedAngle(float a, float b); // 0x00402890
float FloorCoordinate(float value); // 0x00404B40
float DirectionAngle(float y, float x); // 0x00404B80
extern float g_AnmGameSpeed;

} // namespace th18
