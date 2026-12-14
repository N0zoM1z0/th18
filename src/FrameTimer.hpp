#pragma once

namespace th18 {

extern float* const g_TimerSpeedPointers[1]; // 0x004B35C0

// Frame counter with fractional time and a selectable game-speed source.
struct FrameTimer {
    int previous;
    int current;
    float fraction;
    unsigned int speedIndex;
    unsigned int flags;

    float* Speed()
    {
        if (speedIndex >= 1) {
            speedIndex = 0;
        }
        return g_TimerSpeedPointers[speedIndex];
    }

    void Clear()
    {
        current = 0;
        previous = -999999;
        fraction = 0.0f;
    }

    void Reset()
    {
        if (!(flags & 1)) {
            speedIndex = 0;
            flags |= 1;
        }
        current = 0;
        fraction = 0.0f;
        previous = -1;
    }

    void Set(int frame)
    {
        if (!(flags & 1)) {
            speedIndex = 0;
            flags |= 1;
        }
        current = frame;
        previous = frame - 1;
        fraction = (float)frame;
    }

    void operator=(FrameTimer other)
    {
        if (!(flags & 1)) {
            speedIndex = 0;
            flags |= 1;
        }
        int frame = other.current;
        current = frame;
        fraction = (float)frame;
        previous = --frame;
    }

    void TickInline()
    {
        float* speed = Speed();
        int frame = current;
        previous = frame;
        if (speed == 0 || (*speed > 0.99f && *speed < 1.01f)) {
            ++frame;
            fraction += 1.0f;
        } else {
            fraction += *speed;
            frame = (int)fraction;
        }
        current = frame;
    }

    void operator++(int); // 0x00405990
    void operator--(int); // 0x00409750
    void SetFrame(int frame); // 0x00405D10
    void Tick(); // 0x00402A80
};

} // namespace th18
