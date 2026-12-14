#include "SoundWave.hpp"
#include "DebugLog.hpp"
#include <string.h>

namespace th18 {

extern const char* g_SoundFileNames[]; // 0x004B47A0

int SoundManager::Initialize(HWND hwnd)
{
    for (int i = 0; i < 84; ++i) {
        buffers[i].requestParameter = -1;
        SoundEffectData* data = g_SoundEffects;
        for (;; ++data) {
            if (data->id == i) {
                break;
            }
        }
        buffers[i].id = i;
        buffers[i].data = data;
    }
    for (int i = 0; i < 12; ++i) {
        queue.ids[i] = -1;
    }
    SoundDevice* wrapper = new SoundDevice;
    soundDevice = wrapper;
    if (wrapper->device) {
        wrapper->device->Release();
        wrapper->device = 0;
    }
    if (FAILED(DirectSoundCreate(0, &wrapper->device, 0)) ||
        FAILED(wrapper->device->SetCooperativeLevel(hwnd, DSSCL_PRIORITY))) {
        g_LogBuffer.Print("DirectSound \x83I\x83u\x83W\x83" "F\x83N\x83g\x82\xcc\x8f\x89\x8a\xfa\x89\xbb\x82\xaa\x8e\xb8\x94\x73\x82\xb5\x82\xbd\x82\xe6\r\n");
        if (soundDevice) {
            delete soundDevice;
            soundDevice = 0;
        }
        return -1;
    }

    IDirectSoundBuffer* primary = 0;
    if (wrapper->device) {
        DSBUFFERDESC primaryDesc;
        memset(&primaryDesc, 0, sizeof(primaryDesc));
        primaryDesc.dwSize = sizeof(primaryDesc);
        primaryDesc.dwFlags = DSBCAPS_PRIMARYBUFFER;

        if (SUCCEEDED(wrapper->device->CreateSoundBuffer(&primaryDesc, &primary, 0))) {
            WAVEFORMATEX primaryFormat;
            primaryFormat.wFormatTag = WAVE_FORMAT_PCM;
            primaryFormat.nChannels = 2;
            primaryFormat.nSamplesPerSec = 44100;
            primaryFormat.nAvgBytesPerSec = 176400;
            primaryFormat.nBlockAlign = 4;
            primaryFormat.wBitsPerSample = 16;
            primaryFormat.cbSize = 0;
            if (SUCCEEDED(primary->SetFormat(&primaryFormat)) && primary) {
                primary->Release();
                primary = 0;
            }
        }
    }

    device = soundDevice->device;
    thread = 0;

    WAVEFORMATEX format;
    format.wFormatTag = WAVE_FORMAT_PCM;
    format.nChannels = 2;
    format.nSamplesPerSec = 44100;
    format.nAvgBytesPerSec = 176400;
    format.nBlockAlign = 4;
    format.wBitsPerSample = 16;
    format.cbSize = 0;

    DSBUFFERDESC desc;
    memset(&desc, 0, sizeof(desc));
    desc.dwSize = sizeof(desc);
    desc.dwFlags = DSBCAPS_GLOBALFOCUS | DSBCAPS_LOCSOFTWARE;
    desc.dwBufferBytes = 0x8000;
    desc.lpwfxFormat = &format;

    if (FAILED(device->CreateSoundBuffer(&desc, &loopingBuffer, 0))) {
        return -1;
    }
    void* first;
    void* second;
    DWORD firstSize;
    DWORD secondSize;
    if (FAILED(loopingBuffer->Lock(0, 0x8000, &first, &firstSize, &second, &secondSize, 0))) {
        return -1;
    }
    memset(first, 0, firstSize);
    loopingBuffer->Unlock(first, firstSize, second, secondSize);
    loopingBuffer->Play(0, 0, DSBPLAY_LOOPING);
    bgmVolume = 100;
    soundVolume = 100;
    SetTimer(hwnd, 0, 250, 0);
    window = hwnd;

    for (int i = 0; i < 84; ++i) {
        if (g_SoundManager.loaderState == 2) {
            return -1;
        }
        if (g_SoundManager.buffers[i].LoadWave(g_SoundFileNames[g_SoundEffects[i].fileIndex]) != 0) {
            g_LogBuffer.Print("error : Sound \x83t\x83@\x83" "C\x83\x8b\x82\xaa\x93\xc7\x82\xdd\x8d\x9e\x82\xdf\x82\xc8\x82\xa2 \x83" "f\x81[\x83^\x82\xf0\x8a\x6d\x94" "F %s\r\n",
                g_SoundFileNames[g_SoundEffects[i].fileIndex]);
            return -1;
        }
    }
    g_LogBuffer.Print("DirectSound \x82\xcd\x90\xb3\x8f\xed\x82\xc9\x8f\x89\x8a\xfa\x89\xbb\x82\xb3\x82\xea\x82\xdc\x82\xb5\x82\xbd\r\n");
    return 0;
}

} // namespace th18
