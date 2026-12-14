#include "SoundWave.hpp"

namespace th18 {

HRESULT BgmWaveReader::Open(const char* path, BgmFileEntry* metadata, DWORD)
{
    sourceType = 1;
    memoryBacked = 0;
    if (!path) {
        return E_INVALIDARG;
    }

    BgmLog("Streaming File Open %s\r\n", path);
    file = CreateFileA(path, GENERIC_READ, FILE_SHARE_READ, 0, OPEN_EXISTING,
                       FILE_ATTRIBUTE_NORMAL | FILE_FLAG_SEQUENTIAL_SCAN, 0);
    if (file == INVALID_HANDLE_VALUE) {
        LPSTR message;
        FormatMessageA(FORMAT_MESSAGE_ALLOCATE_BUFFER | FORMAT_MESSAGE_FROM_SYSTEM |
                       FORMAT_MESSAGE_IGNORE_INSERTS, 0, GetLastError(),
                       MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT),
                       reinterpret_cast<LPSTR>(&message), 0, 0);
        BgmLog(message);
        LocalFree(message);
        return E_FAIL;
    }

    filename = path;
    entry = metadata;
    DWORD offset = 0;
    if (memoryBacked) {
        memoryCursor = memoryStart;
        if (metadata->loopEnd > 0) {
            memorySize = metadata->loopEnd;
        }
    } else if (file) {
        if (offset >= (DWORD)metadata->loopEnd) {
            offset += metadata->loopStart - metadata->loopEnd;
        }
        SetFilePointer(file, metadata->fileOffset + g_SoundManager.bgmArchiveOffset + offset,
                       0, FILE_BEGIN);
        remainingBytes = entry->loopEnd - offset;
    }
    initialBytes = remainingBytes;
    looped = 0;
    return S_OK;
}

} // namespace th18
