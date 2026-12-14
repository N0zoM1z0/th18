#include "Rng.hpp"
#include "CriticalSections.hpp"

namespace th18 {

// 0x004026D0
unsigned short Rng::Next16()
{
    EnterLock(kRngLock);
    ++generationCount;
    unsigned short a = (seed ^ 0x9630) - 0x6553;
    seed = (unsigned short)((a >> 14) + a * 4);
    LeaveLock(kRngLock);
    return seed;
}

// 0x00402740
unsigned int Rng::Next32()
{
    EnterLock(kRngLock);
    unsigned short a = (seed ^ 0x9630) - 0x6553;
    generationCount += 2;
    unsigned short rotated = (unsigned short)((a >> 14) + a * 4);
    unsigned short b = (rotated ^ 0x9630) - 0x6553;
    seed = (unsigned short)((b >> 14) + b * 4);
    LeaveLock(kRngLock);
    return ((unsigned int)a << 16) | b;
}

} // namespace th18
