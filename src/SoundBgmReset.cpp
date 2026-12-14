#include "SoundWave.hpp"

namespace th18 {

HRESULT BgmStream::Reset(int closeFile)
{
    if (buffers == 0) {
        return CO_E_NOTINITIALIZED;
    }
    HRESULT result = S_OK;
    playing = 0;
    unknown5C = 0;
    for (DWORD i = 0; i < bufferCount; ++i) {
        result |= buffers[i]->Stop();
        result |= buffers[i]->SetCurrentPosition(0);
    }
    playbackOffset = 0;
    if (closeFile) {
        BgmWaveReader* wave = reader;
        if (wave->sourceType == 1) {
            CloseHandle(wave->file);
            wave->file = INVALID_HANDLE_VALUE;
        }
    }
    return result;
}

} // namespace th18
