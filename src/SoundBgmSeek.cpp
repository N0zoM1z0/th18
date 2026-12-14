#include "SoundWave.hpp"

namespace th18 {

HRESULT BgmWaveReader::Seek(bool loop, DWORD offset)
{
    if (memoryBacked) {
        memoryCursor = memoryStart;
        if (entry->loopEnd > 0) {
            memorySize = entry->loopEnd;
        }
        if (loop && entry->loopStart > 0) {
            memoryCursor = memoryStart + entry->loopStart;
        }
    } else {
        if (file == INVALID_HANDLE_VALUE || file == 0) {
            return CO_E_NOTINITIALIZED;
        }

        if (loop && entry->loopStart > 0) {
            SetFilePointer(file, entry->fileOffset + entry->loopStart + g_SoundManager.bgmArchiveOffset,
                           0, FILE_BEGIN);
            remainingBytes = entry->loopEnd - entry->loopStart;
            return S_OK;
        }

        if (offset >= (DWORD)entry->loopEnd) {
            offset += entry->loopStart - entry->loopEnd;
        }
        SetFilePointer(file, entry->fileOffset + g_SoundManager.bgmArchiveOffset + offset, 0, FILE_BEGIN);
        remainingBytes = entry->loopEnd - offset;
    }
    return S_OK;
}

} // namespace th18
