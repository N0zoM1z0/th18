#pragma once

#include "Interpolation.hpp"
#include <stddef.h>

namespace th18 {

struct FogState {
    float nearDistance;
    float farDistance;
    float channels[4];
    unsigned int color;
};

struct FogInterpolator {
    FogState initial, goal, tangentStart, tangentEnd, value;
    FrameTimer timer;
    int duration;
    int mode;
};

struct StageMotion {
    unsigned char unknown000[0x14C];
    FogInterpolator fog; // +0x14C
    unsigned char unknown1F4[0x36C - 0x1F4];
    FogState currentFog; // +0x36C

    void StartFog(int duration, int mode, const FogState* goal); // 0x0041B7A0
};

static_assert(sizeof(FogState) == 0x1C, "Fog value extent");
static_assert(offsetof(StageMotion, fog) + offsetof(FogInterpolator, timer) == 0x1D8, "Fog timer");
static_assert(offsetof(StageMotion, currentFog) == 0x36C, "Current fog");

struct AxisVectorInterpolator {
    Vec3 value, initial, goal, tangentStart, tangentEnd;
    FrameTimer timer;
    int duration;
    int axisModes[3];
    int mode;
    unsigned int flags;

    Vec3* StepInto(Vec3* result); // 0x00439A10
    void Stop(); // 0x00439900
};
static_assert(offsetof(AxisVectorInterpolator, duration) == 0x50, "Axis duration");
static_assert(offsetof(AxisVectorInterpolator, mode) == 0x60, "Shared mode");
static_assert(sizeof(AxisVectorInterpolator) == 0x68, "Axis interpolation extent");

} // namespace th18
