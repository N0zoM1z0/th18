#include "ArchiveFile.hpp"
#include <stdlib.h>
#include <string.h>

namespace th18 {
namespace Pbg {

// 0x0046F3E0
void File::Close()
{
    if (handle != INVALID_HANDLE_VALUE) {
        CloseHandle(handle);
        handle = INVALID_HANDLE_VALUE;
        access = 0;
    }
}

// 0x0046F410
unsigned int File::Read(void* buffer, unsigned int size)
{
    DWORD bytesRead = 0;
    if (access != GENERIC_READ) {
        return 0;
    }
    ReadFile(handle, buffer, size, &bytesRead, NULL);
    return bytesRead;
}

// 0x0046F450
bool File::Write(const void* buffer, unsigned int size)
{
    DWORD bytesWritten = 0;
    if (access != GENERIC_WRITE) {
        return false;
    }
    WriteFile(handle, buffer, size, &bytesWritten, NULL);
    return size == bytesWritten;
}

// 0x0046F490
unsigned int File::Tell()
{
    if (handle == INVALID_HANDLE_VALUE) {
        return 0;
    }
    return SetFilePointer(handle, 0, NULL, FILE_CURRENT);
}

// 0x0046F4B0
unsigned int File::Size()
{
    if (handle == INVALID_HANDLE_VALUE) {
        return 0;
    }
    return GetFileSize(handle, NULL);
}

// 0x0046F4D0
bool File::Seek(unsigned int offset, unsigned int origin)
{
    if (handle == INVALID_HANDLE_VALUE) {
        return false;
    }
    SetFilePointer(handle, offset, NULL, origin);
    return true;
}

// 0x0046F500
void* File::ReadWhole(unsigned int maxSize)
{
    if (access != GENERIC_READ) {
        return NULL;
    }
    unsigned int size = Size();
    if (size > maxSize) {
        return NULL;
    }
    void* data = malloc(size);
    if (data == NULL) {
        return NULL;
    }
    unsigned int position = Tell();
    if (!Seek(position, FILE_BEGIN)) {
        return NULL;
    }
    if (Read(data, size) == 0) {
        free(data);
        return NULL;
    }
    Seek(position, FILE_BEGIN);
    return data;
}

} // namespace Pbg
} // namespace th18
