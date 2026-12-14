#include "Interpolation.hpp"
#include <math.h>

namespace th18 {

static inline float EaseInBack(float t, float a)
{
    return ((t - a) * (t - a) / ((1.0f - a) * (1.0f - a))
            - a * a / ((1.0f - a) * (1.0f - a)))
        / (1.0f - a * a / ((1.0f - a) * (1.0f - a)));
}

// 0x00402FB0: normalized interpolation factor, including overshooting curves.
float InterpolationFactor(int mode, float frame, float duration)
{
    if (duration == 0.0f) {
        return 1.0f;
    }
    float t = frame / duration;
    const float pi = 3.1415927f;
    switch (mode) {
    case kEaseIn2: return t * t;
    case kEaseOut2: return 1.0f - (1.0f - t) * (1.0f - t);
    case kEaseIn3: return t * t * t;
    case kEaseOut3: return 1.0f - (1.0f - t) * (1.0f - t) * (1.0f - t);
    case kEaseIn4: return t * t * t * t;
    case kEaseOut4: return 1.0f - (1.0f - t) * (1.0f - t) * (1.0f - t) * (1.0f - t);
    case kEaseInOut2:
        t *= 2.0f;
        return t < 1.0f ? t * t * 0.5f : (2.0f - (2.0f - t) * (2.0f - t)) * 0.5f;
    case kEaseOutIn2:
        t *= 2.0f;
        if (t < 1.0f) {
            t = 0.5f - (1.0f - t) * (1.0f - t) * 0.5f;
        } else {
            t = (t - 1.0f) * (t - 1.0f) * 0.5f + 0.5f;
        }
        return t;
    case kEaseInOut3:
        t *= 2.0f;
        if (t < 1.0f) {
            t = t * t * t;
        } else {
            t = 2.0f - (2.0f - t) * (2.0f - t) * (2.0f - t);
        }
        return t * 0.5f;
    case kEaseOutIn3:
        t *= 2.0f;
        if (t < 1.0f) {
            t = 0.5f - (1.0f - t) * (1.0f - t) * (1.0f - t) * 0.5f;
        } else {
            t = (t - 1.0f) * (t - 1.0f) * (t - 1.0f) * 0.5f + 0.5f;
        }
        return t;
    case kEaseInOut4:
        t *= 2.0f;
        if (t < 1.0f) {
            t = t * t * t * t;
        } else {
            t = 2.0f - (2.0f - t) * (2.0f - t) * (2.0f - t) * (2.0f - t);
        }
        return t * 0.5f;
    case kEaseOutIn4:
        t *= 2.0f;
        if (t < 1.0f) {
            t = 0.5f - (1.0f - t) * (1.0f - t) * (1.0f - t) * (1.0f - t) * 0.5f;
        } else {
            t = (t - 1.0f) * (t - 1.0f) * (t - 1.0f) * (t - 1.0f) * 0.5f + 0.5f;
        }
        return t;
    case kForceInitial: return 0.0f;
    case kForceFinal: return 1.0f;
    case kEaseOutSine: return sinf(t * pi * 0.5f);
    case kEaseInSine: return 1.0f - sinf(t * pi * 0.5f + pi / 2.0f);
    case kEaseInOutSine:
        t *= 2.0f;
        return t < 1.0f ? (float)sin((double)(t * pi * 0.5f)) * 0.5f
                        : (1.0f - (float)sin((double)(t * pi * 0.5f))) * 0.5f + 0.5f;
    case kEaseOutInSine:
        t *= 2.0f;
        return t < 1.0f ? (1.0f - sinf(t * pi * 0.5f + pi / 2.0f)) * 0.5f
                        : sinf((t - 1.0f) * pi * 0.5f) * 0.5f + 0.5f;
    case kEaseInBackA: return EaseInBack(t, 0.25f);
    case kEaseInBackB: return EaseInBack(t, 0.30f);
    case kEaseInBackC: return EaseInBack(t, 0.35f);
    case kEaseInBackD: return EaseInBack(t, 0.38f);
    case kEaseInBackE: return EaseInBack(t, 0.40f);
    case kEaseOutBackA: return 1.0f - EaseInBack(1.0f - t, 0.25f);
    case kEaseOutBackB: return 1.0f - EaseInBack(1.0f - t, 0.30f);
    case kEaseOutBackC: return 1.0f - EaseInBack(1.0f - t, 0.35f);
    case kEaseOutBackD: return 1.0f - EaseInBack(1.0f - t, 0.38f);
    case kEaseOutBackE: return 1.0f - EaseInBack(1.0f - t, 0.40f);
    default: return t;
    }
}

} // namespace th18
