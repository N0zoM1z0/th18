#include "Interpolation.hpp"

namespace th18 {

static inline Vec2 Add(const Vec2& a, const Vec2& b)
{
    return Vec2(a.x + b.x, a.y + b.y);
}

static inline Vec3 Add(const Vec3& a, const Vec3& b)
{
    Vec3 result = {a.x + b.x, a.y + b.y, a.z + b.z};
    return result;
}

static inline Int3 Add(const Int3& a, const Int3& b)
{
    Int3 result = {a.x + b.x, a.y + b.y, a.z + b.z};
    return result;
}

template <typename V>
static inline V InterpolateVector(const V& initial, const V& goal, float factor);

template <>
inline Vec2 InterpolateVector(const Vec2& initial, const Vec2& goal, float factor)
{
    return Vec2((goal.x - initial.x) * factor + initial.x,
                (goal.y - initial.y) * factor + initial.y);
}

template <>
inline Vec3 InterpolateVector(const Vec3& initial, const Vec3& goal, float factor)
{
    Vec3 result = {(goal.x - initial.x) * factor + initial.x,
                   (goal.y - initial.y) * factor + initial.y,
                   (goal.z - initial.z) * factor + initial.z};
    return result;
}

template <>
inline Int3 InterpolateVector(const Int3& initial, const Int3& goal, float factor)
{
    Int3 result = {initial.x + (int)((goal.x - initial.x) * factor),
                   initial.y + (int)((goal.y - initial.y) * factor),
                   initial.z + (int)((goal.z - initial.z) * factor)};
    return result;
}

static inline float HermiteComponent(float initial, float goal, float tangentStart,
                                     float tangentEnd, float a, float b, float c, float d)
{
    return goal * b + initial * a + tangentStart * c + tangentEnd * d;
}

static inline int HermiteComponent(int initial, int goal, int tangentStart,
                                   int tangentEnd, float a, float b, float c, float d)
{
    return (int)(goal * b) + (int)(initial * a) + (int)(tangentStart * c) + (int)(tangentEnd * d);
}

// 0x0047C960
Vec2 Vec2Interpolator::Step()
{
    if (duration > 0) {
        timer.TickInline();
        if (timer.current >= duration) {
            timer.Set(duration);
            duration = 0;
            return mode == kConstantVelocity || mode == kConstantAcceleration ? initial : goal;
        }
    } else if (duration == 0) {
        return mode == kConstantVelocity || mode == kConstantAcceleration ? initial : goal;
    }

    Vec2 next;
    if (mode == kConstantVelocity) {
        next = Add(goal, initial);
        initial = next;
    } else if (mode == kConstantAcceleration) {
        const float tangentX = tangentEnd.x;
        next.x = tangentX + initial.x;
        next.y = tangentEnd.y + initial.y;
        initial = next;
        tangentEnd.x = tangentX + goal.x;
        tangentEnd.y += goal.y;
    } else if (mode == kHermite) {
        const float t = timer.fraction / (float)duration;
        const float back = t - 1.0f, ahead = 1.0f - t, twice = t + t;
        const float a = (back * back) * (twice + 1.0f);
        const float b = (t * t) * (3.0f - twice);
        const float c = (ahead * ahead) * t;
        const float d = (back * t) * t;
        next.x = HermiteComponent(initial.x, goal.x, tangentStart.x, tangentEnd.x, a, b, c, d);
        next.y = HermiteComponent(initial.y, goal.y, tangentStart.y, tangentEnd.y, a, b, c, d);
    } else {
        next = InterpolateVector(initial, goal, InterpolationFactor(mode, timer.fraction, (float)duration));
    }
    value = next;
    return next;
}

// 0x00406750
Vec3 Vec3Interpolator::Step()
{
    if (duration > 0) {
        timer.TickInline();
        if (timer.current >= duration) {
            timer.Set(duration);
            duration = 0;
            return mode == kConstantVelocity || mode == kConstantAcceleration ? initial : goal;
        }
    } else if (duration == 0) {
        return mode == kConstantVelocity || mode == kConstantAcceleration ? initial : goal;
    }
    if (mode == kConstantVelocity) {
        initial = Add(initial, goal);
        value = initial;
    } else if (mode == kConstantAcceleration) {
        initial = Add(initial, tangentEnd);
        tangentEnd = Add(tangentEnd, goal);
        value = initial;
    } else if (mode == kHermite) {
        const float t = timer.fraction / (float)duration;
        const float a = (t - 1.0f) * (t - 1.0f) * (t + t + 1.0f);
        const float b = t * t * (3.0f - (t + t));
        const float c = (1.0f - t) * (1.0f - t) * t;
        const float d = (t - 1.0f) * t * t;
        value.x = HermiteComponent(initial.x, goal.x, tangentStart.x, tangentEnd.x, a,b,c,d);
        value.y = HermiteComponent(initial.y, goal.y, tangentStart.y, tangentEnd.y, a,b,c,d);
        value.z = HermiteComponent(initial.z, goal.z, tangentStart.z, tangentEnd.z, a,b,c,d);
    } else {
        value = InterpolateVector(initial, goal, InterpolationFactor(mode, timer.fraction, (float)duration));
    }
    return value;
}

// 0x0047D120
Int3 Int3Interpolator::Step()
{
    if (duration > 0) {
        timer.TickInline();
        if (timer.current >= duration) {
            timer.Set(duration);
            duration = 0;
            return mode == kConstantVelocity || mode == kConstantAcceleration ? initial : goal;
        }
    } else if (duration == 0) {
        return mode == kConstantVelocity || mode == kConstantAcceleration ? initial : goal;
    }
    if (mode == kConstantVelocity) {
        initial = Add(initial, goal);
        value = initial;
    } else if (mode == kConstantAcceleration) {
        initial = Add(initial, tangentEnd);
        tangentEnd = Add(tangentEnd, goal);
        value = initial;
    } else if (mode == kHermite) {
        const float t = timer.fraction / (float)duration;
        const float a = (t - 1.0f) * (t - 1.0f) * (t + t + 1.0f);
        const float b = t * t * (3.0f - (t + t));
        const float c = (1.0f - t) * (1.0f - t) * t;
        const float d = (t - 1.0f) * t * t;
        value.x = HermiteComponent(initial.x, goal.x, tangentStart.x, tangentEnd.x, a,b,c,d);
        value.y = HermiteComponent(initial.y, goal.y, tangentStart.y, tangentEnd.y, a,b,c,d);
        value.z = HermiteComponent(initial.z, goal.z, tangentStart.z, tangentEnd.z, a,b,c,d);
    } else {
        value = InterpolateVector(initial, goal, InterpolationFactor(mode, timer.fraction, (float)duration));
    }
    return value;
}

} // namespace th18
