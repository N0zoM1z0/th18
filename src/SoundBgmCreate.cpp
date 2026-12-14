#include "SoundWave.hpp"

namespace th18 {

HRESULT SoundDevice::CreateMemoryStream(BgmStream** stream, char* data, DWORD bytes,
                                        BgmFileEntry* metadata, DWORD, GUID algorithm,
                                        DWORD, DWORD notificationSize, HANDLE event)
{
    if (!device) {
        return CO_E_NOTINITIALIZED;
    }
    IDirectSoundBuffer* buffer = 0;
    IDirectSoundNotify* notify = 0;
    BgmWaveReader* wave = new BgmWaveReader;
    wave->entry = metadata;
    wave->memoryStart = (unsigned char*)data;
    wave->memoryCursor = (unsigned char*)data;
    wave->memorySize = bytes;
    wave->memoryBacked = 1;

    DWORD bufferSize = notificationSize * 8;
    DSBUFFERDESC description;
    description.dwSize = sizeof(description);
    description.dwFlags = DSBCAPS_CTRLVOLUME | DSBCAPS_CTRLPOSITIONNOTIFY |
        DSBCAPS_GLOBALFOCUS | DSBCAPS_GETCURRENTPOSITION2 | DSBCAPS_LOCSOFTWARE;
    description.dwBufferBytes = bufferSize;
    description.dwReserved = 0;
    description.guid3DAlgorithm = algorithm;
    description.lpwfxFormat = &wave->entry->format;
    if (FAILED(device->CreateSoundBuffer(&description, &buffer, 0))) {
        return E_FAIL;
    }
    if (FAILED(buffer->QueryInterface(IID_IDirectSoundNotify, (void**)&notify))) {
        return E_FAIL;
    }

    DSBPOSITIONNOTIFY* positions = new DSBPOSITIONNOTIFY[8];
    for (DWORD i = 0; i < 8; ++i) {
        positions[i].dwOffset = notificationSize * (i + 1) - 1;
        positions[i].hEventNotify = event;
    }

    if (FAILED(notify->SetNotificationPositions(8, positions))) {
        if (notify) {
            notify->Release();
            notify = 0;
        }
        // The original uses scalar sized delete even for this trivial array.
        delete positions;
        return E_FAIL;
    }
    if (notify) {
        notify->Release();
        notify = 0;
    }
    delete positions;
    *stream = new BgmStream(buffer, bufferSize, wave, notificationSize);
    (*stream)->bufferDescription = description;
    (*stream)->soundDevice = this;
    (*stream)->notifyEvent = event;
    (*stream)->updating = 0;
    return S_OK;
}

HRESULT SoundDevice::CreateFileStream(BgmStream** stream, const char*, DWORD, GUID algorithm,
                                      DWORD, DWORD notificationSize, HANDLE event,
                                      BgmFileEntry* metadata)
{
    if (!device) {
        return CO_E_NOTINITIALIZED;
    }
    IDirectSoundBuffer* buffer = 0;
    IDirectSoundNotify* notify = 0;
    BgmWaveReader* wave = new BgmWaveReader;
    // The original always opens the default archive, not the supplied name.
    if (wave->Open("thbgm.dat", metadata, 0) != S_OK) {
        delete wave;
        return E_FAIL;
    }

    DWORD bufferSize = notificationSize * 8;
    DSBUFFERDESC description;
    description.dwSize = sizeof(description);
    description.dwFlags = DSBCAPS_CTRLVOLUME | DSBCAPS_CTRLPOSITIONNOTIFY |
        DSBCAPS_GLOBALFOCUS | DSBCAPS_GETCURRENTPOSITION2 | DSBCAPS_LOCSOFTWARE;
    description.dwBufferBytes = bufferSize;
    description.dwReserved = 0;
    description.guid3DAlgorithm = algorithm;
    description.lpwfxFormat = &wave->entry->format;
    if (FAILED(device->CreateSoundBuffer(&description, &buffer, 0))) {
        return E_FAIL;
    }
    if (FAILED(buffer->QueryInterface(IID_IDirectSoundNotify, (void**)&notify))) {
        return E_FAIL;
    }

    DSBPOSITIONNOTIFY* positions = new DSBPOSITIONNOTIFY[8];
    for (DWORD i = 0; i < 8; ++i) {
        positions[i].dwOffset = notificationSize * (i + 1) - 1;
        positions[i].hEventNotify = event;
    }

    if (FAILED(notify->SetNotificationPositions(8, positions))) {
        if (notify) {
            notify->Release();
            notify = 0;
        }
        // The original uses scalar sized delete even for this trivial array.
        delete positions;
        return E_FAIL;
    }
    if (notify) {
        notify->Release();
        notify = 0;
    }
    delete positions;
    *stream = new BgmStream(buffer, bufferSize, wave, notificationSize);
    (*stream)->bufferDescription = description;
    (*stream)->soundDevice = this;
    (*stream)->notifyEvent = event;
    (*stream)->updating = 0;
    return S_OK;
}

} // namespace th18
