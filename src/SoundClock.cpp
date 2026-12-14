#include "SoundWave.hpp"
#include "CriticalSections.hpp"

namespace th18 {

extern LARGE_INTEGER g_SoundClockFrequency; // 0x00568C50
extern LARGE_INTEGER g_SoundClockStart; // 0x00568C58
extern double g_SoundClockBase; // 0x0056ACE0

double GetSoundTime()
{
    EnterLock(5);
    if (g_SoundClockFrequency.QuadPart != 0) {
        LARGE_INTEGER now;
        QueryPerformanceCounter(&now);
        double elapsed = (double)(now.QuadPart - g_SoundClockStart.QuadPart)
            / (double)g_SoundClockFrequency.QuadPart;
        if (g_SoundClockBase > elapsed) {
            g_SoundClockBase = elapsed;
        }
        LeaveLock(5);
        return elapsed - g_SoundClockBase;
    }

    double current = (double)timeGetTime();
    if (g_SoundClockBase > current) {
        g_SoundClockBase = current;
    }
    double elapsed = (current - g_SoundClockBase * 1000.0) / 1000.0;
    LeaveLock(5);
    return elapsed;
}

} // namespace th18
