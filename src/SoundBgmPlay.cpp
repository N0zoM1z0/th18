#include "SoundWave.hpp"
#include <stdlib.h>

namespace th18 {

HRESULT BgmStream::Play(DWORD priority, DWORD flags, DWORD offset)
{
    if (!buffers) {
        return CO_E_NOTINITIALIZED;
    }

    DWORD index;
    for (index = 0; index < bufferCount; ++index) {
        if (buffers[index]) {
            DWORD status = 0;
            buffers[index]->GetStatus(&status);
            if (!(status & DSBSTATUS_PLAYING)) {
                break;
            }
        }
    }
    IDirectSoundBuffer* buffer = index == bufferCount
        ? buffers[(DWORD)rand() % bufferCount] : buffers[index];
    if (!buffer) {
        return E_FAIL;
    }

    DWORD status;
    HRESULT result = buffer->GetStatus(&status);
    if (FAILED(result)) {
        return result;
    }
    if (status & DSBSTATUS_BUFFERLOST) {
        do {
            if (buffer->Restore() == DSERR_BUFFERLOST) {
                Sleep(10);
            }
        } while (buffer->Restore() != DS_OK);
        result = FillBuffer(buffer, 0, offset);
        if (FAILED(result)) {
            return result;
        }
        if (buffers) {
            for (DWORD i = 0; i < bufferCount; ++i) {
                buffers[i]->SetCurrentPosition(0);
            }
        }
    }

    fadeMode = 0;
    fadeFrames = 0;
    fadeTotal = 0;
    SetVolume(0);
    playing = 1;
    playPriority = priority;
    playFlags = flags;
    unknown030 = 0;
    startedAt = GetSoundTime();
    pausedDuration = 0.0;
    unknown050 = 0.0;
    pausedAt = 0.0;
    return buffer->Play(0, priority, flags);
}

} // namespace th18
