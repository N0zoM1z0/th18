#include "SoundBgmRead.hpp"

namespace th18 {

HRESULT BgmStream::FillBuffer(IDirectSoundBuffer* buffer, int loop, DWORD offset)
{
    unsigned char* data = 0;
    DWORD bytes = 0;
    if (!buffer) {
        return CO_E_NOTINITIALIZED;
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
    }

    result = buffer->Lock(0, bufferBytes, (void**)&data, &bytes, 0, 0, 0);
    if (FAILED(result)) {
        return result;
    }
    reader->Seek(false, offset);
    DWORD read;
    result = reader->Read(data, bytes, &read);
    if (FAILED(result)) {
        return result;
    }
    if (read == 0) {
        memset(data, reader->entry->format.wBitsPerSample == 8 ? 128 : 0, bytes);
    } else if (read < bytes) {
        if (loop) {
            do {
                result = reader->Seek(true, 0);
                if (FAILED(result)) {
                    return result;
                }
                DWORD more;
                result = reader->Read(data + read, bytes - read, &more);
                if (FAILED(result)) {
                    return result;
                }
                read += more;
            } while (read < bytes);
        } else {
            memset(data + read, reader->entry->format.wBitsPerSample == 8 ? 128 : 0, bytes - read);
        }
    }

    buffer->Unlock(data, bytes, 0, 0);
    return S_OK;
}

} // namespace th18
