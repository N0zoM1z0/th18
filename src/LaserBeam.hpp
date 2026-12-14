#pragma once

#include "AnmVm.hpp"

namespace th18 {

// The parameter record consumed by the type-3 game animation.
struct LaserBeamParameters {
    Vec3 startPosition;
    Vec3 unknown0C;
    float angle;
    float unknown1C;
    float length;
    float width;
    int id;
    int color;
    float distance;
    int timing;
    unsigned int flags;
    unsigned char commands[0x45C - 0x3C];
};

// Provisional layout of the concrete type-3 object. The base-class virtual
// interface and fields not used by this owner have not yet been recovered.
struct LaserBeamInf {
    unsigned char unknown000[0x10];
    int state;
    int kind;
    unsigned char unknown018[0x54 - 0x18];
    Vec3 position;
    Vec3 tipOffset;
    float angle;
    float hitLength;
    float width;
    float length;
    float startOffset;
    int id;
    unsigned char unknown084[0x784 - 0x84];
    int color;
    LaserBeamParameters parameters; // +0x788
    AnmVm vm; // +0xBE4
    int historyIndex; // +0x11F0
    float lengthHistory[512]; // +0x11F4
    unsigned char unknown19F4[0x21F4 - 0x19F4];

    int Initialize(const LaserBeamParameters* parameters); // 0x004527D0
};

static_assert(sizeof(LaserBeamParameters) == 0x45C, "Beam parameters extent");
static_assert(offsetof(LaserBeamInf, parameters) == 0x788, "Beam parameters offset");
static_assert(offsetof(LaserBeamInf, vm) == 0xBE4, "Beam animation offset");
static_assert(offsetof(LaserBeamInf, lengthHistory) == 0x11F4, "Beam length history offset");
static_assert(sizeof(LaserBeamInf) == 0x21F4, "Beam allocation extent");

} // namespace th18
