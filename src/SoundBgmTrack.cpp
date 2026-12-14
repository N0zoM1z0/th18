#include "SoundWave.hpp"

namespace th18 {

HRESULT BgmStream::ChangeTrack(BgmFileEntry* metadata, DWORD offset)
{
    BgmWaveReader* wave = reader;
    if (wave->memoryBacked) {
        return E_FAIL;
    }
    if (wave->file == INVALID_HANDLE_VALUE) {
        wave->Open(wave->filename, metadata, 0);
        if (wave->file == INVALID_HANDLE_VALUE) {
            return E_FAIL;
        }
    }

    wave->looped = 0;
    wave->entry = metadata;
    BgmLog("%s %d %d\n", metadata->name, metadata->loopStart, metadata->loopEnd);
    wave->Seek(false, offset);
    wave->initialBytes = wave->remainingBytes;
    return S_OK;
}

} // namespace th18
