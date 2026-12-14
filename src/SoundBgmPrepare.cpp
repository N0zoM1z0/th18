#include "SoundWave.hpp"

namespace th18 {

HRESULT BgmStream::PrepareTrack(BgmFileEntry* metadata)
{
    playing = 0;
    for (DWORD i = 0; i < bufferCount; ++i) {
        if (buffers[i]) {
            buffers[i]->Release();
            buffers[i] = 0;
        }
    }
    if (buffers) {
        delete[] buffers;
        buffers = 0;
    }

    IDirectSoundNotify* notify = 0;
    buffers = new IDirectSoundBuffer*[bufferCount];
    DSBUFFERDESC description = bufferDescription;
    description.lpwfxFormat = &metadata->format;

    for (DWORD i = 0; i < bufferCount; ++i) {
        if (FAILED(soundDevice->device->CreateSoundBuffer(&description, &buffers[i], 0))) {
            return E_FAIL;
        }
        if (FAILED(buffers[i]->QueryInterface(IID_IDirectSoundNotify, (void**)&notify))) {
            return E_FAIL;
        }

        DSBPOSITIONNOTIFY* positions = new DSBPOSITIONNOTIFY[8];
        for (DWORD j = 0; j < 8; ++j) {
            positions[j].dwOffset = notifyBytes * (j + 1) - 1;
            positions[j].hEventNotify = notifyEvent;
        }

        if (FAILED(notify->SetNotificationPositions(8, positions))) {
            if (notify) {
                notify->Release();
                notify = 0;
            }
            delete[] positions;
            return E_FAIL;
        }
        if (notify) {
            notify->Release();
            notify = 0;
        }
        delete[] positions;
    }

    return S_OK;
}

} // namespace th18
