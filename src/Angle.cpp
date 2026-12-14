#include "Angle.hpp"

namespace th18 {

// 0x0045E2A0
Angle Angle::operator+(const Angle& other) const
{
    return Angle(Normalize(other.value + value));
}

// 0x00404C70
Angle Angle::operator-(const Angle& other) const
{
    float result = value;
    const float delta = result - other.value;
    if (delta > 3.1415927f) {
        result -= other.value + 6.2831855f;
    } else if (other.value - result > 3.1415927f) {
        result -= other.value - 6.2831855f;
    } else {
        result = delta;
    }
    return Angle(Normalize(result));
}

// 0x00461540
Angle Angle::operator*(float factor) const
{
    return Angle(Normalize(value * factor));
}

} // namespace th18
