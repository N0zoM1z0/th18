#pragma once

namespace th18 {

struct Vec2 {
    float x, y;

    Vec2() {}
    Vec2(float x, float y) : x(x), y(y) {}
    Vec2& InitializeComponents(float x, float y); // 0x00461530
    __declspec(noinline) void SetPolar(float angle, float radius); // 0x0047D890
};

struct Vec3 {
    float x, y, z;

    void SetPolar(float angle, float length); // 0x00404DD0

    Vec3& operator+=(const Vec3& rhs)
    {
        x += rhs.x;
        y += rhs.y;
        z += rhs.z;
        return *this;
    }
};

struct Int3 {
    int x, y, z;
};

} // namespace th18
