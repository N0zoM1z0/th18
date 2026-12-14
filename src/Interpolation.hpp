#pragma once

#include "FrameTimer.hpp"

namespace th18 {

enum InterpolationMode {
    kLinear = 0,
    kEaseIn2 = 1,
    kEaseIn3 = 2,
    kEaseIn4 = 3,
    kEaseOut2 = 4,
    kEaseOut3 = 5,
    kEaseOut4 = 6,
    kConstantVelocity = 7,
    kHermite = 8,
    kEaseInOut2 = 9,
    kEaseInOut3 = 10,
    kEaseInOut4 = 11,
    kEaseOutIn2 = 12,
    kEaseOutIn3 = 13,
    kEaseOutIn4 = 14,
    kForceInitial = 15,
    kForceFinal = 16,
    kConstantAcceleration = 17,
    kEaseOutSine = 18,
    kEaseInSine = 19,
    kEaseInOutSine = 20,
    kEaseOutInSine = 21,
    kEaseInBackA = 22,
    kEaseInBackB = 23,
    kEaseInBackC = 24,
    kEaseInBackD = 25,
    kEaseInBackE = 26,
    kEaseOutBackA = 27,
    kEaseOutBackB = 28,
    kEaseOutBackC = 29,
    kEaseOutBackD = 30,
    kEaseOutBackE = 31
};

float InterpolationFactor(int mode, float frame, float duration); // 0x00402FB0

struct IntInterpolator {
    int initial, goal, tangentStart, tangentEnd, value;
    FrameTimer timer;
    int duration;
    int mode;

    int Step(); // 0x0047CF40
};

} // namespace th18
