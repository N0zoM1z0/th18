#include "SoundWave.hpp"

namespace th18 {

HRESULT BgmStream::Rewind(DWORD offset)
{
    if (!buffers[0] || !reader) {
        return CO_E_NOTINITIALIZED;
    }

    lastPlayCursor = 0;
    playedBytes = 0;
    writeOffset = 0;
    unknown094 = 0;
    silence = 0;

    IDirectSoundBuffer* buffer = buffers[0];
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
        result = FillBuffer(buffers[0], 0, offset);
        if (FAILED(result)) {
            return result;
        }
    }

    reader->Seek(reader->looped == 1, offset);
    return buffers[0]->SetCurrentPosition(0);
}

} // namespace th18
