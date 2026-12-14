#pragma once

#include "Sound.hpp"
#include <windows.h>
#include <mmsystem.h>
#include <dsound.h>

namespace th18 {

// RIFF chunks consist of a four-character ID, a size, and a payload.
struct WaveChunk {
    char id[4];
    int size;
};

char* __fastcall FindWaveChunk(char* first, const char* id, int* size, int remaining); // 0x00476830

// thbgm.fmt records; the trailing fields are retained pending playback review.
struct BgmFileEntry {
    char name[16];
    DWORD fileOffset;
    DWORD fileSize;
    unsigned char playbackData[0x1C];
};

struct SoundCommand {
    int type;
    int parameter;
    int progress;
    char filename[256];
};

struct SoundDevice {
    IDirectSound* device;
};

// Observed prefix of the global sound manager (0x0056AD80).
struct SoundManager {
    IDirectSound* device;
    IDirectSoundBuffer* loopingBuffer;
    HWND window;
    SoundDevice* soundDevice;
    DWORD threadId;
    HANDLE thread;
    int unknown18;
    SoundQueue queue;
    unsigned char unknown187C[0x104];
    BgmFileEntry* bgmEntries;
    unsigned char unknown1984[0x100];
    SoundBufferEntry buffers[84];
    char* waveFiles[136];
    SoundCommand commands[31];

    int FindBgmEntry(const char* filename); // 0x00476890
    void QueueCommand(int type, int parameter, const char* filename); // 0x00477A50
};

static_assert(sizeof(BgmFileEntry) == 0x34, "BGM table stride");
static_assert(sizeof(SoundCommand) == 0x10C, "Sound command stride");
static_assert(offsetof(SoundManager, queue) == 0x1C, "Sound queue");
static_assert(offsetof(SoundManager, bgmEntries) == 0x1980, "BGM entries");
static_assert(offsetof(SoundManager, buffers) == 0x1A84, "Sound buffers");
static_assert(offsetof(SoundManager, waveFiles) == 0x2264, "Wave data");
static_assert(offsetof(SoundManager, commands) == 0x2484, "Sound commands");

extern SoundManager g_SoundManager;

} // namespace th18
