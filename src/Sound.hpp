#pragma once

#include <stddef.h>

struct IDirectSoundBuffer;

namespace th18 {

struct SoundEffectData {
    int id;
    int fileIndex;
    short volume;
    short requestParameter;
    int playFlags;
    int unknown10;
};

struct SoundBufferEntry {
    IDirectSoundBuffer* buffer;
    int requestParameter;
    SoundEffectData* data;
    int id;
    int pan;
    int wasPlaying;

    int LoadWave(const char* filename); // 0x004776F0
};

struct SoundQueue {
    int ids[12];
    int counts[12];
    int pans[12][128];
};

static_assert(sizeof(SoundEffectData) == 0x14, "Sound effect table stride");
static_assert(sizeof(SoundBufferEntry) == 0x18, "Sound buffer stride");
static_assert(offsetof(SoundQueue, counts) == 0x30, "Sound queue counts");
static_assert(offsetof(SoundQueue, pans) == 0x60, "Sound queue pans");

extern SoundEffectData g_SoundEffects[]; // 0x004C9B80
extern SoundBufferEntry g_SoundBuffers[]; // 0x0056C804
extern SoundQueue g_SoundQueue; // 0x0056AD9C

void __stdcall PlaySound(int id, int unused); // 0x00476BE0
void __stdcall PlaySoundAtPosition(int id, float x); // 0x00476C70, private LTCG float ABI

} // namespace th18
