#include "FileStream.hpp"
#include "CriticalSections.hpp"
#include <stdlib.h>

namespace th18 {

void FileDiagnostic(const char* format, ...);

// 0x004022A0. One-shot write, unlike OpenFileStream which retains the lock.
int __fastcall WriteFileBuffer(const char* path, const void* data, DWORD size)
{
    EnterLock(kFileStreamLock);
    HANDLE file = CreateFileA(path, GENERIC_WRITE, FILE_SHARE_READ, NULL,
                              CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
    if (file == INVALID_HANDLE_VALUE) {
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
    DWORD written;
    WriteFile(file, data, size, &written, NULL);
    if (size != written) {
        CloseHandle(file);
        FileDiagnostic("error : %s write error\r\n", path);
        LeaveLock(kFileStreamLock);
        return -2;
    }
    CloseHandle(file);
    FileDiagnostic("%s write ...\r\n", path);
    LeaveLock(kFileStreamLock);
    return 0;
}

// 0x004024A0. The caller owns the returned allocation and stream lock.
void* __fastcall ReadFileStream(DWORD size)
{
    if (g_FileStreamHandle == INVALID_HANDLE_VALUE) {
        return NULL;
    }
    void* buffer = malloc(size);
    if (!buffer) {
        CloseHandle(g_FileStreamHandle);
        return NULL;
    }
    DWORD read;
    ReadFile(g_FileStreamHandle, buffer, size, &read, NULL);
    return buffer;
}

} // namespace th18
