#include "SoundWave.hpp"
#include "CriticalSections.hpp"
#include <stdlib.h>
#include <string.h>

namespace th18 {

extern unsigned char g_SoundOptionFlags; // 0x004CD014; bit 0x10 enables BGM

int __stdcall LoadBgmFile(int slot, const char* filename)
{
    if (g_SoundManager.bgmFileData[slot] != 0 &&
        strcmp(filename, g_SoundManager.bgmFileNames[slot]) == 0) {
        return 0;
    }
    strcpy(g_SoundManager.bgmFileNames[slot], filename);
    if (!(g_SoundOptionFlags & 0x10) || g_SoundManager.soundDevice == 0) {
        return 0;
    }
    if (g_SoundManager.bgmFileData[slot] != 0) {
        free(g_SoundManager.bgmFileData[slot]);
        g_SoundManager.bgmFileData[slot] = 0;
    }

    EnterLock(kFileStreamLock);
    HANDLE file = CreateFileA(g_SoundManager.bgmArchivePath, GENERIC_READ,
                              FILE_SHARE_READ, 0, OPEN_EXISTING,
                              FILE_ATTRIBUTE_NORMAL | FILE_FLAG_SEQUENTIAL_SCAN, 0);
    if (file == INVALID_HANDLE_VALUE) {
        SoundLog("error : bgmfile is not find %s\r\n", g_SoundManager.bgmArchivePath);
        LeaveLock(kFileStreamLock);
        return -1;
    }

    int entryIndex = g_SoundManager.FindBgmEntry(filename);
    SetFilePointer(file, g_SoundManager.bgmEntries[entryIndex].fileOffset, 0, FILE_BEGIN);
    char* data = static_cast<char*>(malloc(g_SoundManager.bgmEntries[entryIndex].fileSize));
    if (data == 0) {
        CloseHandle(file);
        SoundLog("error : bgmfile is not find %s\r\n", g_SoundManager.bgmArchivePath);
        LeaveCriticalSectionById(kFileStreamLock);
        return -1;
    }

    DWORD read;
    ReadFile(file, data, g_SoundManager.bgmEntries[entryIndex].fileSize, &read, 0);
    CloseHandle(file);
    LeaveCriticalSectionById(kFileStreamLock);
    g_SoundManager.bgmFileEntries[slot] = &g_SoundManager.bgmEntries[entryIndex];
    g_SoundManager.bgmFileData[slot] = data;
    g_SoundManager.bgmFileCursor[slot] = data;
    g_SoundManager.bgmFileSize[slot] = g_SoundManager.bgmFileEntries[slot]->fileSize;
    return 0;
}

} // namespace th18
