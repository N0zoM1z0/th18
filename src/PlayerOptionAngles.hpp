#pragma once

namespace th18 {

inline float NormalizeOptionAngle(float angle)
{
    const float pi = 3.1415927f;
    const float fullTurn = 6.2831855f;
    int steps = 0;
    while (angle > pi) {
        angle -= fullTurn;
        if (steps++ > 32) break;
    }
    while (angle < -pi) {
        angle += fullTurn;
        if (steps++ > 32) break;
    }
    return angle;
}

struct OptionPolarOffset {
    float x, y;
    void Set(float angle, float radius); // 0x0045E300
};

} // namespace th18
