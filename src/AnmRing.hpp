#pragma once

#include "AnmVm.hpp"

namespace th18 {

struct RingVertex {
    Vec3 position;
    float rhw;
    AnmVm::Color color;
    float u, v;

    void SetPolarPosition(float angle, float radius); // 0x00483800
};

struct RingAnimationData {
    RingVertex vertices[33];
    float radii[33];
    float radialVelocity[33];
    float uvVelocity;
    float unknown4A8;
    float unknown4AC;

    void AdvanceU(RingVertex& vertex)
    {
        vertex.u += uvVelocity;
        if (vertex.u < 0.0f) {
            for (int i = 0; i < 33; ++i) {
                vertices[i].u += 1.0f;
            }
        }
    }

    void AdvanceV(RingVertex& vertex)
    {
        vertex.v += uvVelocity;
        if (vertex.v < 0.0f) {
            for (int i = 0; i < 33; ++i) {
                vertices[i].v += 1.0f;
            }
        }
    }
};

static_assert(sizeof(RingVertex) == 28, "Ring vertex extent");
static_assert(offsetof(RingAnimationData, radii) == 0x39C, "Ring radii");
static_assert(offsetof(RingAnimationData, radialVelocity) == 0x420, "Ring radial speeds");
static_assert(offsetof(RingAnimationData, uvVelocity) == 0x4A4, "Ring UV speed");
static_assert(sizeof(RingAnimationData) == 0x4B0, "Ring allocation size");

} // namespace th18
