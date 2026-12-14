#include "FileStream.hpp"

#include "CriticalSections.hpp"

namespace th18 {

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
