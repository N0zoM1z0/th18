#pragma once

namespace th18 {

// An angle whose arithmetic wraps to [-pi, pi].
struct Angle {
    float value;

    Angle() {}
    explicit Angle(float radians) : value(radians) {}

    Angle& operator=(const Angle& other)
    {
        value = other.value;
        return *this;
    }

    Angle& InitializeNormalized(float radians); // 0x00404C20

    Angle& operator=(float radians); // 0x00404D70
    Angle& operator+=(float delta); // 0x00404D10

    Angle operator+(const Angle& other) const; // 0x0045E2A0
    Angle operator-(const Angle& other) const; // 0x00404C70
    Angle operator*(float factor) const; // 0x00461540

    static float Normalize(float radians)
    {
        int iterations = 0;
        while (radians > 3.1415927f) {
            radians -= 6.2831855f;
            if (iterations++ > 32) break;
        }
        while (radians < -3.1415927f) {
            radians += 6.2831855f;
            if (iterations++ > 32) break;
        }
        return radians;
    }
};

} // namespace th18
