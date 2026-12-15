#pragma once

#include "FrameTimer.hpp"
#include "Vector.hpp"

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

struct FloatInterpolator {
    float initial, goal, tangentStart, tangentEnd, value;
    FrameTimer timer;
    int duration;
    int mode;

    __declspec(noinline) void Reset(); // 0x0041F5D0
    __declspec(noinline) void SetDuration(int frames); // 0x0041F600
    __declspec(noinline) void SetGoal(const float& value); // 0x0041F610
    __declspec(noinline) void SetInitial(const float& value); // 0x0041F620
    __declspec(noinline) void SetMode(int interpolationMode); // 0x0041F630
    __declspec(noinline) void SetTangentEnd(const float& tangent); // 0x00429A60
    __declspec(noinline) void SetTangentStart(const float& tangent); // 0x00429A70
    float Step(); // 0x0041F640
};

struct Vec2Interpolator {
    Vec2 initial, goal, tangentStart, tangentEnd, value;
    FrameTimer timer;
    int duration;
    int mode;

    Vec2 Step(); // 0x0047C960
    void StepInto(Vec2* result); // 0x004396A0
};

struct Vec3Interpolator {
    Vec3 initial, goal, tangentStart, tangentEnd, value;
    FrameTimer timer;
    int duration;
    int mode;

    void SetDuration(int frames); // 0x00405A00
    void SetMode(int interpolationMode); // 0x00405A10
    void SetInitial(const Vec3& position); // 0x00405A20
    void SetGoal(const Vec3& position); // 0x00405A40
    void SetTangentStart(const Vec3& tangent); // 0x00405A60
    void SetTangentEnd(const Vec3& tangent); // 0x00405A80
    void Reset(); // 0x00405AA0
    Vec3 Step(); // 0x00406750
};

struct Int3Interpolator {
    Int3 initial, goal, tangentStart, tangentEnd, value;
    FrameTimer timer;
    int duration;
    int mode;

    Int3 Step(); // 0x0047D120
};

} // namespace th18
