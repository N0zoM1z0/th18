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

// Partial streaming objects recovered from Reset and the worker callback.
struct BgmWaveReader {
    unsigned char unknown000[0x78];
    int sourceType;
    unsigned char unknown07C[0x10];
    HANDLE file;
};

struct BgmStream {
    virtual ~BgmStream();

    int unknown04;
    IDirectSoundBuffer** buffers;
    DWORD bufferBytes;
    BgmWaveReader* reader;
    DWORD bufferCount;
    unsigned char unknown18[8];
    DWORD playbackOffset;
    unsigned char unknown24[0x34];
    int playing;
    int unknown5C;
    unsigned char unknown60[0x44];
    int updating;

    HRESULT Reset(int closeFile); // 0x0048A620
    HRESULT Update(BgmStream* stream); // 0x0048A730
};

static_assert(offsetof(BgmWaveReader, sourceType) == 0x78, "Wave reader source");
static_assert(offsetof(BgmWaveReader, file) == 0x8C, "Wave reader handle");
static_assert(offsetof(BgmStream, buffers) == 8, "Stream buffers");
static_assert(offsetof(BgmStream, playing) == 0x58, "Stream playing flag");
static_assert(offsetof(BgmStream, updating) == 0xA4, "Stream update flag");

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
    BgmFileEntry* bgmFileEntries[16];
    char* bgmFileData[16];
    char* bgmFileCursor[16];
    DWORD bgmFileSize[16];
    int unknown197C;
    BgmFileEntry* bgmEntries;
    unsigned char unknown1984[0x100];
    SoundBufferEntry buffers[84];
    char* waveFiles[136];
    SoundCommand commands[32]; // QueueCommand scans the first 31.
    char bgmFileNames[16][256];
    char bgmArchivePath[256];
    BgmStream* stream;
    int unknown5708;
    HANDLE streamEvent;
    unsigned char unknown5710[0x14];
    int loaderState;

    void StopBgmThread(); // 0x00476B40
    int FindBgmEntry(const char* filename); // 0x00476890
    void QueueCommand(int type, int parameter, const char* filename); // 0x00477A50
};

static_assert(sizeof(BgmFileEntry) == 0x34, "BGM table stride");
static_assert(sizeof(SoundCommand) == 0x10C, "Sound command stride");
static_assert(offsetof(SoundManager, queue) == 0x1C, "Sound queue");
static_assert(offsetof(SoundManager, bgmFileEntries) == 0x187C, "BGM cache metadata");
static_assert(offsetof(SoundManager, bgmFileData) == 0x18BC, "BGM cache data");
static_assert(offsetof(SoundManager, bgmFileCursor) == 0x18FC, "BGM cache cursor");
static_assert(offsetof(SoundManager, bgmFileSize) == 0x193C, "BGM cache size");
static_assert(offsetof(SoundManager, bgmEntries) == 0x1980, "BGM entries");
static_assert(offsetof(SoundManager, buffers) == 0x1A84, "Sound buffers");
static_assert(offsetof(SoundManager, waveFiles) == 0x2264, "Wave data");
static_assert(offsetof(SoundManager, commands) == 0x2484, "Sound commands");

static_assert(offsetof(SoundManager, bgmFileNames) == 0x4604, "BGM cache names");
static_assert(offsetof(SoundManager, bgmArchivePath) == 0x5604, "BGM archive path");
static_assert(offsetof(SoundManager, stream) == 0x5704, "BGM stream");
static_assert(offsetof(SoundManager, streamEvent) == 0x570C, "BGM stream event");
static_assert(offsetof(SoundManager, loaderState) == 0x5724, "Sound loader state");

extern SoundManager g_SoundManager; // 0x0056AD80

DWORD __stdcall BgmThreadProc(void* unused); // 0x004779A0
int __stdcall LoadBgmFile(int slot, const char* filename); // 0x00476970
void SoundLog(const char* format, ...); // 0x00477AF0

} // namespace th18
