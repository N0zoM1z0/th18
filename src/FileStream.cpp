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

// Release-build diagnostic sink (0x00404E80).
void FileDiagnostic(const char* format, ...);

// 0x004023E0
int OpenFileStream(const char* path)
{
    EnterLock(kFileStreamLock);
    g_FileStreamHandle = CreateFileA(path, GENERIC_WRITE, FILE_SHARE_READ, NULL,
                                    CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
    if (g_FileStreamHandle == INVALID_HANDLE_VALUE) {
        char* message;
        FormatMessageA(FORMAT_MESSAGE_ALLOCATE_BUFFER | FORMAT_MESSAGE_FROM_SYSTEM |
                           FORMAT_MESSAGE_IGNORE_INSERTS,
                       NULL, GetLastError(), MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT),
                       reinterpret_cast<char*>(&message), 0, NULL);
        FileDiagnostic("error : %s write error %s\r\n", path, message);
        LocalFree(message);
        LeaveLock(kFileStreamLock);
        return -1;
    }
    FileDiagnostic("%s open ...\r\n", path);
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
