#include "SoundBgmRead.hpp"
#include "CriticalSections.hpp"
#include <string.h>

namespace th18 {

HRESULT BgmStream::Update(BgmStream*)
{
    DWORD playCursor, writeCursor, status, newPlayCursor;
    unsigned char* first;
    unsigned char* second;
    DWORD firstBytes, secondBytes;
    DWORD read;
    HRESULT result;

    if (!buffers || !reader) {
        return CO_E_NOTINITIALIZED;
    }

    EnterLock(12);
    buffers[0]->GetCurrentPosition(&playCursor, &writeCursor);
    DWORD start = writeCursor - notifyBytes;
    if ((writeOffset >= start && writeOffset < writeCursor) ||
        ((int)start < 0 && writeOffset >= bufferBytes - notifyBytes)) {
        result = CO_E_NOTINITIALIZED;
        goto done;
    }

    {
        IDirectSoundBuffer* buffer = buffers[0];
        if (!buffer) {
            result = CO_E_NOTINITIALIZED;
            goto done;
        }
        result = buffer->GetStatus(&status);
        if (FAILED(result)) {
            goto done;
        }
        if (status & DSBSTATUS_BUFFERLOST) {
            do {
                if (buffer->Restore() == DSERR_BUFFERLOST) {
                    Sleep(10);
                }
            } while (buffer->Restore() != DS_OK);
            result = FillBuffer(buffers[0], 0, 0);
            goto done;
        }
    }

    first = 0;
    second = 0;
    result = buffers[0]->Lock(writeOffset, notifyBytes,
                             (void**)&first, &firstBytes, (void**)&second, &secondBytes, 0);
    if (FAILED(result)) {
        goto done;
    }
    // Preserve the original early return for a split lock.
    if (second != 0) {
        return E_UNEXPECTED;
    }

    if (!silence) {
        result = reader->Read(first, firstBytes, &read);
        if (FAILED(result)) {
            goto done;
        }
        if (read < firstBytes) {
            reader->looped = 1;
            while (read < firstBytes) {
                result = reader->Seek(true, 0);
                if (FAILED(result)) {
                    goto done;
                }
                DWORD more;
                result = reader->Read(first + read, firstBytes - read, &more);
                if (FAILED(result)) {
                    goto done;
                }
                read += more;
            }
        }
    } else {
        memset(first, reader->entry->format.wBitsPerSample == 8 ? 128 : 0, firstBytes);
    }

    buffers[0]->Unlock(first, firstBytes, 0, 0);
    result = buffers[0]->GetCurrentPosition(&newPlayCursor, 0);
    if (FAILED(result)) {
        goto done;
    }
    playedBytes += newPlayCursor < lastPlayCursor ? bufferBytes - lastPlayCursor + newPlayCursor : newPlayCursor - lastPlayCursor;
    lastPlayCursor = newPlayCursor;
    writeOffset = (writeOffset + firstBytes) % bufferBytes;
    result = S_OK;

done:
    LeaveLock(12);
    return result;
}

} // namespace th18
