#include "FileStream.hpp"

#include "CriticalSections.hpp"

namespace th18 {

// 0x00402220
int FileExists(const char* path)
{
    EnterLock(kFileStreamLock);
    HANDLE file = CreateFileA(path, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING,
                              FILE_ATTRIBUTE_NORMAL | FILE_FLAG_SEQUENTIAL_SCAN, NULL);
    if (file != INVALID_HANDLE_VALUE) {
        CloseHandle(file);
        LeaveLock(kFileStreamLock);
        return 1;
    }
    LeaveLock(kFileStreamLock);
    return 0;
}

// 0x00402500
int CloseFileStream()
{
    if (g_FileStreamHandle != INVALID_HANDLE_VALUE) {
        CloseHandle(g_FileStreamHandle);
        LeaveLock(kFileStreamLock);
    }
    return 0;
}

} // namespace th18
