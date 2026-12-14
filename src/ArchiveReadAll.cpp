#include "ArchiveFile.hpp"
#include "CriticalSections.hpp"
#include <stdlib.h>
#include <string.h>

namespace th18 {

void FileDiagnostic(const char* format, ...);

static inline ArchiveEntry* FindArchiveEntry(const char* name)
{
    ArchiveEntry* entry = g_Archive.entries;
    if (entry != NULL) {
        for (int i = g_Archive.count; i > 0; --i, ++entry) {
            if (_stricmp(name, entry->name) == 0) {
                return entry;
            }
        }
    }
    return NULL;
}

// 0x00402060
unsigned char* __fastcall ReadGameFile(const char* path, unsigned int* size, int fromDisk)
{
    unsigned char* data;
    DWORD fileSize;
    const char* originalPath = path;

    EnterLock(kFileStreamLock);
    if (!fromDisk) {
        const char* name = strrchr(path, '\\');
        name = name == NULL ? path : name + 1;
        name = strrchr(name, '/');
        name = name == NULL ? originalPath : name + 1;
        ArchiveEntry* entry = FindArchiveEntry(name);
        DWORD archiveSize = entry != NULL ? entry->size : 0;
        fileSize = archiveSize;
        if (size != NULL) {
            *size = archiveSize;
        }
        if (archiveSize == 0) {
            goto fail;
        }
        FileDiagnostic("%s Decode ... \r\n", name);
        data = static_cast<unsigned char*>(malloc(fileSize));
        if (data == NULL) {
            goto fail;
        }
        g_Archive.ReadEntry(name, data);
        LeaveCriticalSectionById(kFileStreamLock);
    } else {
        FileDiagnostic("%s Load ... \r\n", path);
        HANDLE handle = CreateFileA(path, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING,
                                    FILE_ATTRIBUTE_NORMAL | FILE_FLAG_SEQUENTIAL_SCAN, NULL);
        if (handle == INVALID_HANDLE_VALUE) {
            FileDiagnostic("error : %s is not found.\r\n", path);
            goto fail;
        }
        fileSize = GetFileSize(handle, NULL);
        data = static_cast<unsigned char*>(malloc(fileSize));
        if (data == NULL) {
            FileDiagnostic("error : %s allocation error.\r\n", path);
            CloseHandle(handle);
            goto fail;
        }
        ReadFile(handle, data, fileSize, &fileSize, NULL);
        if (size != NULL) {
            *size = fileSize;
        }
        CloseHandle(handle);
        LeaveLock(kFileStreamLock);
    }
    return data;
fail:
    LeaveLock(kFileStreamLock);
    return NULL;
}

} // namespace th18
