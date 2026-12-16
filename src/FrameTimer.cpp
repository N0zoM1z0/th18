#include "FrameTimer.hpp"

namespace th18 {

// 0x00402A80
__declspec(noinline) void FrameTimer::Tick()
{
    float* speed = Speed();
    int frame = current;
    previous = frame;
    if (speed != 0) {
        if (*speed > 0.99f && *speed < 1.01f) {
            fraction += 1.0f;
            current = frame + 1;
        } else {
            fraction += *speed;
            current = (int)fraction;
        }
    } else {
        fraction += 1.0f;
        current = frame + 1;
    }
}

// 0x00405990
__declspec(noinline) void FrameTimer::operator++(int)
{
    float* speed = Speed();
    int frame = current;
    previous = frame;
    if (speed != 0) {
        if (*speed > 0.99f && *speed < 1.01f) {
            fraction += 1.0f;
            current = frame + 1;
        } else {
            float next = *speed + fraction;
            fraction = next;
            current = (int)next;
        }
    } else {
        fraction += 1.0f;
        current = frame + 1;
    }
}

// 0x00409750
__declspec(noinline) void FrameTimer::operator--(int)
{
    const float* speed = Speed();
    previous = current;
    if (speed != nullptr) {
        const float gameSpeed = *speed;
        if (!(gameSpeed > 0.99f) || !(gameSpeed < 1.01f)) {
            const float next = fraction - gameSpeed * 1.0f;
            fraction = next;
            current = (int)next;
            return;
        }
    }
    const float next = fraction - 1.0f;
    fraction = next;
    current = (int)next;
}

} // namespace th18
