#pragma once
namespace th18 {
struct ReplayTimingStatistics {
    unsigned char unknown000[0x20];
    double elapsedFrames;
    double expectedFrames;
    float framesPerSecond;
};
extern ReplayTimingStatistics* g_ReplayTimingStatistics; // 0x004CF2DC
} // namespace th18
