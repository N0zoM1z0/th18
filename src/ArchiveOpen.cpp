#include "ArchiveFile.hpp"
#include <string.h>

namespace th18 {
namespace Pbg {

static inline void MakeArchivePath(char* fullPath, const char* path)
{
    if (strchr(path, ':') != NULL) {
        strcpy(fullPath, path);
        return;
    }
    GetModuleFileNameA(NULL, fullPath, MAX_PATH);
    char* slash = strrchr(fullPath, '\\');
    if (slash == NULL) {
        *fullPath = '\0';
    }
    slash[1] = '\0';
    strcat(fullPath, path);
}

// 0x0046F230
bool File::Open(const char* path, const char* mode)
{
    BOOL append = FALSE;
    DWORD disposition = 0;
    char fullPath[MAX_PATH];

    Close();
    const char* m;
    for (m = mode; *m != '\0'; ++m) {
        if (*m == 'r') {
            access = GENERIC_READ;
            disposition = OPEN_EXISTING;
            break;
        }
        if (*m == 'w') {
            DeleteFileA(path);
            access = GENERIC_WRITE;
            disposition = CREATE_ALWAYS;
            break;
        }
        if (*m == 'a') {
            append = TRUE;
            access = GENERIC_WRITE;
            disposition = OPEN_ALWAYS;
            break;
        }
    }
    if (*m == '\0') {
        return false;
    }
    MakeArchivePath(fullPath, path);
    handle = CreateFileA(fullPath, access, FILE_SHARE_READ, NULL, disposition,
                         FILE_ATTRIBUTE_NORMAL | FILE_FLAG_SEQUENTIAL_SCAN, NULL);
    if (handle == INVALID_HANDLE_VALUE) {
        return false;
    }
    if (append) {
        SetFilePointer(handle, 0, NULL, FILE_END);
    }
    return true;
}

} // namespace Pbg
} // namespace th18
