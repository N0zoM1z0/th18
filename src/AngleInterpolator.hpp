#pragma once

#include "Angle.hpp"
#include "Interpolation.hpp"

namespace th18 {

struct AngleInterpolator {
    Angle initial, goal, tangentStart, tangentEnd, value;
    FrameTimer timer;
    int duration;
    int mode;

    void Reset(); // 0x0047CBC0
    void SetDuration(int frames); // 0x0047CBF0
    void SetTangentEnd(const Angle& angle); // 0x0047CC00
    void SetTangentStart(const Angle& angle); // 0x0047CC10
    void SetGoal(const Angle& angle); // 0x0047CC20
    void SetInitial(const Angle& angle); // 0x0047CC30
    void SetMode(int interpolationMode); // 0x0047CC40
    Angle Step(); // 0x0047CC50
};

} // namespace th18
