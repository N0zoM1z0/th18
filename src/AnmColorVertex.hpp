#pragma once
#include "AnmManager.hpp"

namespace th18 {

struct AnmColorVertex {
    Vec2 position;
    float z, rhw;
    D3DCOLOR color;

    void SetPolar(float angle, float radius); // 0x004832D0
};
static_assert(sizeof(AnmColorVertex) == 20, "Untextured vertex stride");

} // namespace th18
