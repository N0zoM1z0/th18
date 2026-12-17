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

// thbgm.fmt records and their embedded PCM format.
struct BgmFileEntry {
    char name[16];
    DWORD fileOffset;
    DWORD fileSize;
    int loopStart;
    int loopEnd;
    WAVEFORMATEX format;
};

struct SoundCommand {
    int type;
    int parameter;
    int progress;
    char filename[256];
};

// Partial streaming objects recovered from Reset and the worker callback.
struct BgmWaveReader {
    void* unknown000;
    int unknown004;
    DWORD remainingBytes;
    unsigned char unknown00C[0x20];
    DWORD initialBytes;
    unsigned char unknown030[0x48];
    int sourceType;
    int memoryBacked;
    unsigned char* memoryStart;
    unsigned char* memoryCursor;
    DWORD memorySize;
    HANDLE file;
    BgmFileEntry* entry;
    const char* filename;
    DWORD resumeOffset;
    int looped;

    BgmWaveReader();
    ~BgmWaveReader();
    HRESULT Open(const char* path, BgmFileEntry* metadata, DWORD flags); // 0x0048ABA0
    HRESULT Seek(bool loop, DWORD offset); // 0x0048ACC0
    HRESULT Read(unsigned char* destination, DWORD bytes, DWORD* read);
};

// The 32-bit stream object uses four-byte member alignment, including its times.
#pragma pack(push, 4)
struct SoundDevice;

struct SoundBufferGroup {
    SoundBufferGroup(IDirectSoundBuffer** source, DWORD bytes, DWORD count, BgmWaveReader* wave);
    virtual ~SoundBufferGroup();

    int unknown04;
    IDirectSoundBuffer** buffers;
    DWORD bufferBytes;
    BgmWaveReader* reader;
    DWORD bufferCount;
    int fadeFrames;
    int fadeTotal;
    DWORD fadeMode;
    DWORD playPriority;
    DWORD playFlags;
    int unknown02C;
    int unknown030;
    int unknown034;
    double startedAt;
    double pausedAt;
    double pausedDuration;
    double unknown050;
    int playing;
    int paused;
    DSBUFFERDESC bufferDescription; // +0x60
    SoundDevice* soundDevice; // +0x84
};

struct BgmStream : SoundBufferGroup {
    BgmStream(IDirectSoundBuffer* buffer, DWORD bytes, BgmWaveReader* wave, DWORD notificationSize);
    virtual ~BgmStream();

    DWORD lastPlayCursor;
    DWORD playedBytes;
    DWORD writeOffset;
    int unknown094;
    int silence;
    DWORD notifyBytes;
    HANDLE notifyEvent;
    int updating;

    HRESULT PrepareTrack(BgmFileEntry* metadata); // 0x00489E90
    HRESULT Play(DWORD priority, DWORD flags, DWORD offset); // 0x0048A440
    void SeekSeconds(double seconds); // 0x0048AF10, private LTCG float ABI
    double GetTrackTime(); // 0x0048AE50, private LTCG float return ABI
    HRESULT FillBuffer(IDirectSoundBuffer* buffer, int loop, DWORD offset); // 0x0048A1A0
    HRESULT SetVolume(LONG volume); // 0x0048A5A0
    HRESULT ChangeTrack(BgmFileEntry* metadata, DWORD offset); // 0x0048ADC0
    HRESULT Rewind(DWORD offset); // 0x0048AAC0
    HRESULT Reset(int closeFile); // 0x0048A620
    HRESULT Update(BgmStream* stream); // 0x0048A730
};

#pragma pack(pop)

static_assert(offsetof(BgmWaveReader, sourceType) == 0x78, "Wave reader source");
static_assert(offsetof(BgmWaveReader, file) == 0x8C, "Wave reader handle");
static_assert(offsetof(BgmStream, buffers) == 8, "Stream buffers");
static_assert(offsetof(BgmStream, startedAt) == 0x38, "Stream start time");
static_assert(offsetof(BgmStream, pausedDuration) == 0x48, "Stream pause duration");
static_assert(sizeof(SoundBufferGroup) == 0x88, "Buffer group extent");
static_assert(sizeof(BgmStream) == 0xA8, "Stream extent");
static_assert(offsetof(BgmStream, playing) == 0x58, "Stream playing flag");
static_assert(offsetof(BgmStream, bufferDescription) == 0x60, "Stream buffer description");
static_assert(offsetof(BgmStream, soundDevice) == 0x84, "Stream sound device");
static_assert(offsetof(BgmStream, notifyEvent) == 0xA0, "Stream event");
static_assert(offsetof(BgmStream, updating) == 0xA4, "Stream update flag");

struct SoundDevice {
    IDirectSound* device;
    SoundDevice() : device(0) {}
    ~SoundDevice()
    {
        if (device) {
            device->Release();
            device = 0;
        }
    }
    HRESULT CreateFileStream(BgmStream** stream, const char* path, DWORD flags, GUID algorithm,
                             DWORD notificationCount, DWORD notificationSize, HANDLE event,
                             BgmFileEntry* metadata); // 0x004895A0
    HRESULT CreateMemoryStream(BgmStream** stream, char* data, DWORD bytes,
                               BgmFileEntry* metadata, DWORD flags, GUID algorithm,
                               DWORD notificationCount, DWORD notificationSize,
                               HANDLE event); // 0x004898F0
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
    int bgmCurrentSlot;
    BgmFileEntry* bgmEntries;
    char currentBgmFilename[256];
    SoundBufferEntry buffers[84];
    char* waveFiles[72];
    char pendingBgmFilename[256];
    SoundCommand commands[32]; // QueueCommand scans the first 31.
    char bgmFileNames[16][256];
    char bgmArchivePath[256];
    BgmStream* stream;
    int unknown5708;
    HANDLE streamEvent;
    int unknown5710;
    DWORD bgmArchiveOffset;
    HANDLE loaderThreads[2];
    int unknown5720;
    int loaderState;
    HWND loaderWindow;
    int loaderFinished;
    int bgmVolume;
    int soundVolume;

    int Initialize(HWND window); // 0x00476410
    int StopLoaders(); // 0x00476320
    int Tick(); // 0x00476D20
    void StopBgmThread(); // 0x00476B40
    int FindBgmEntry(const char* filename); // 0x00476890
    void QueueCommand(int type, int parameter, const char* filename); // 0x00477A50
};

static_assert(sizeof(BgmFileEntry) == 0x34, "BGM table stride");
static_assert(offsetof(BgmFileEntry, loopStart) == 0x18, "BGM loop start");
static_assert(offsetof(BgmFileEntry, format) == 0x20, "BGM PCM format");
static_assert(offsetof(BgmWaveReader, entry) == 0x90, "Wave reader metadata");
static_assert(sizeof(BgmWaveReader) == 0xA0, "Wave reader extent");
static_assert(offsetof(BgmStream, writeOffset) == 0x90, "Stream write offset");
static_assert(offsetof(BgmStream, notifyBytes) == 0x9C, "Stream notification size");
static_assert(offsetof(SoundManager, bgmArchiveOffset) == 0x5714, "Archive offset");
static_assert(sizeof(SoundCommand) == 0x10C, "Sound command stride");
static_assert(offsetof(SoundManager, queue) == 0x1C, "Sound queue");
static_assert(offsetof(SoundManager, bgmFileEntries) == 0x187C, "BGM cache metadata");
static_assert(offsetof(SoundManager, bgmFileData) == 0x18BC, "BGM cache data");
static_assert(offsetof(SoundManager, bgmFileCursor) == 0x18FC, "BGM cache cursor");
static_assert(offsetof(SoundManager, bgmFileSize) == 0x193C, "BGM cache size");
static_assert(offsetof(SoundManager, bgmEntries) == 0x1980, "BGM entries");
static_assert(offsetof(SoundManager, buffers) == 0x1A84, "Sound buffers");
static_assert(offsetof(SoundManager, waveFiles) == 0x2264, "Wave data");
static_assert(offsetof(SoundManager, pendingBgmFilename) == 0x2384, "Pending BGM name");
static_assert(offsetof(SoundManager, currentBgmFilename) == 0x1984, "Current BGM name");
static_assert(offsetof(SoundManager, commands) == 0x2484, "Sound commands");

static_assert(offsetof(SoundManager, bgmFileNames) == 0x4604, "BGM cache names");
static_assert(offsetof(SoundManager, bgmArchivePath) == 0x5604, "BGM archive path");
static_assert(offsetof(SoundManager, stream) == 0x5704, "BGM stream");
static_assert(offsetof(SoundManager, streamEvent) == 0x570C, "BGM stream event");
static_assert(offsetof(SoundManager, bgmVolume) == 0x5730, "BGM volume");
static_assert(offsetof(SoundManager, loaderThreads) == 0x5718, "Loader threads");
static_assert(offsetof(SoundManager, loaderFinished) == 0x572C, "Loader completion");
static_assert(offsetof(SoundManager, loaderState) == 0x5724, "Sound loader state");

extern SoundManager g_SoundManager; // 0x0056AD80
extern unsigned char g_BgmEnabled; // 0x004CD009
extern unsigned char g_SoundEffectsEnabled; // 0x004CD00A

void ResumeSoundEffects(); // 0x0045A4A0
void SuspendSoundEffects(); // 0x00444D80
double GetSoundTime(); // 0x00473390, private LTCG return ABI

DWORD __stdcall SoundInitThreadProc(void* unused); // 0x004763D0
DWORD __stdcall BgmThreadProc(void* unused); // 0x004779A0
int __stdcall LoadBgmFile(int slot, const char* filename); // 0x00476970
int __stdcall QueueBgmTrack(int slot, const char* name); // 0x00454620
void BgmLog(const char* format, ...); // 0x0048B010
void SoundLog(const char* format, ...); // 0x00477AF0

} // namespace th18
