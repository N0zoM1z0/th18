#include "SoundWave.hpp"
#include "DebugLog.hpp"
#include <stdlib.h>
#include <string.h>

namespace th18 {

extern int g_SoundLoaderState; // 0x005704A4

void SoundLog(const char* format, ...); // 0x00477AF0

int SoundBufferEntry::LoadWave(const char* filename)
{
    int chunkSize;
    int remaining;
    WAVEFORMATEX format;
    DSBUFFERDESC desc;
    void* first;
    DWORD firstSize;
    void* second;
    DWORD secondSize;

    if (g_SoundManager.soundDevice == 0) {
        return 0;
    }

    if (buffer != 0) {
        buffer->Release();
        buffer = 0;
    }

    for (int i = 0; i < id; ++i) {
        if (g_SoundManager.buffers[i].data->fileIndex == data->fileIndex) {
            g_SoundManager.device->DuplicateSoundBuffer(g_SoundManager.buffers[i].buffer, &buffer);
            return 0;
        }
    }

    while (g_SoundManager.waveFiles[data->fileIndex] == 0) {
        Sleep(10);
        // The sound loader publishes state 2 when it stops.
        if (g_SoundLoaderState == 2) {
            return 0;
        }
    }

    char* wave = g_SoundManager.waveFiles[data->fileIndex];
    if (wave != 0) {
        if (strncmp(wave, "RIFF", 4) != 0) {
            g_LogBuffer.Print("Wav \x83t\x83@\x83" "C\x83\x8b\x82\xb6\x82\xe1\x82\xc8\x82\xa2 %s\r\n", filename);
            goto fail;
        }

        chunkSize = reinterpret_cast<WaveChunk*>(wave)->size;
        wave += 8;
        if (strncmp(wave, "WAVE", 4) == 0) {
            remaining = chunkSize - 12;
            char* formatChunk = FindWaveChunk(wave + 4, "fmt ", &chunkSize, remaining);
            if (formatChunk != 0) {
                memcpy(&format, formatChunk, sizeof(format));
                char* samples = FindWaveChunk(wave + 4, "data", &chunkSize, remaining);
                if (samples != 0) {
                    memset(&desc, 0, sizeof(desc));
                    desc.dwBufferBytes = chunkSize;
                    desc.lpwfxFormat = &format;
                    desc.dwSize = sizeof(desc);
                    desc.dwFlags = DSBCAPS_GLOBALFOCUS | DSBCAPS_CTRLPAN | DSBCAPS_CTRLVOLUME | DSBCAPS_LOCSOFTWARE;

                    if (FAILED(g_SoundManager.device->CreateSoundBuffer(&desc, &buffer, 0))) {
                        goto fail;
                    }

                    if (FAILED(buffer->Lock(0, chunkSize, &first, &firstSize, &second, &secondSize, 0))) {
                        goto fail;
                    }
                    memcpy(first, samples, firstSize);
                    if (secondSize != 0) {
                        memcpy(second, samples + firstSize, secondSize);
                    }
                    buffer->Unlock(first, firstSize, second, secondSize);
                    if (g_SoundManager.waveFiles[data->fileIndex] != 0) {
                        free(g_SoundManager.waveFiles[data->fileIndex]);
                        g_SoundManager.waveFiles[data->fileIndex] = 0;
                    }
                    SoundLog("Create Sound Buffer %s\n", filename);
                    return 0;
                }
            }
        }
    }

    g_LogBuffer.Print("Wav \x83t\x83@\x83" "C\x83\x8b\x82\xb6\x82\xe1\x82\xc8\x82\xa2? %s\r\n", filename);
fail:
    if (g_SoundManager.waveFiles[data->fileIndex] != 0) {
        free(g_SoundManager.waveFiles[data->fileIndex]);
        g_SoundManager.waveFiles[data->fileIndex] = 0;
    }
    return -1;
}

} // namespace th18
