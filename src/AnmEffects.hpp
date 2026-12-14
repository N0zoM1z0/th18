#pragma once

#include "AnmManager.hpp"

namespace th18 {

typedef void (__fastcall *AnmEffectSetup)(AnmVm*, void*);

struct AnmEffectDefinition {
    short anmSlot;
    short script;
    AnmEffectSetup setup;
    int tickCallback;
    int drawCallback;
    int releaseCallback;
    int interruptCallback;
    int unknown5E4;
    int unknown5E8;
};

static_assert(sizeof(AnmEffectDefinition) == 0x20, "Effect definition stride");

struct AnmEffectManager {
    unsigned char unknown00[0xC];
    AnmLoaded* loaded[1];

    AnmId ApplyEffect(int effect, void* argument, AnmVm* existing); // 0x0042AF70
};

extern AnmEffectManager* g_AnmEffectManager; // 0x004CF2C8
extern AnmEffectDefinition g_AnmEffectDefinitions[]; // 0x004CCBF8

} // namespace th18
