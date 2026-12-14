#pragma once

namespace th18 {

// The original game's 16-bit deterministic generator.
struct Rng {
    unsigned short seed;
    unsigned int generationCount;

    unsigned short Next16(); // 0x004026D0
    unsigned int Next32(); // 0x00402740
};

extern Rng g_ReplayRng; // 0x004CF288
extern Rng g_EffectsRng; // 0x004CF280

} // namespace th18
