#pragma once

namespace th18 {

// The original game's 16-bit deterministic generator.
struct Rng {
    unsigned short seed;
    unsigned int generationCount;

    unsigned short Next16(); // 0x004026D0
    unsigned int Next32(); // 0x00402740
    unsigned int NextBounded(unsigned int limit); // 0x004615A0
    float NextUnitFloat(); // 0x004027D0
    float NextSignedFloat(); // 0x00402810
};

extern Rng g_ReplayRng; // 0x004CF288
extern Rng g_EffectsRng; // 0x004CF280

} // namespace th18
