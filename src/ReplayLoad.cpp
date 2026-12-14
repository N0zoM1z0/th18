#include "Replay.hpp"
#include "ArchiveFile.hpp"
#include "CriticalSections.hpp"
#include "FileStream.hpp"
#include "GameWindow.hpp"
#include "Lzss.hpp"

#include <direct.h>
#include <stdio.h>
#include <stdlib.h>

namespace th18 {

void FileDiagnostic(const char* format, ...);

int ReplayManager::LoadPlayback(const char* path)
{
    strcpy(filename, path);
    unsigned char* compressed;
    if (!(g_GameState.flags & 0x40)) {
        _chdir(g_SaveDirectory);
        char fullPath[4096];
        sprintf(fullPath, "replay/%s", path);
        if (!FileExists(fullPath)) {
            _chdir(g_GameDirectory);
            return -1;
        }

        EnterLock(kFileStreamLock);
        g_FileStreamHandle = CreateFileA(fullPath, GENERIC_READ, FILE_SHARE_READ, NULL,
            OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL | FILE_FLAG_SEQUENTIAL_SCAN, NULL);
        if (g_FileStreamHandle == INVALID_HANDLE_VALUE) {
            char* message;
            FormatMessageA(FORMAT_MESSAGE_ALLOCATE_BUFFER | FORMAT_MESSAGE_FROM_SYSTEM |
                               FORMAT_MESSAGE_IGNORE_INSERTS,
                           NULL, GetLastError(), MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT),
                           reinterpret_cast<char*>(&message), 0, NULL);
            FileDiagnostic("error : %s write error %s\r\n", fullPath, message);
            LocalFree(message);
            LeaveLock(kFileStreamLock);
            _chdir(g_GameDirectory);
            return -1;
        }
        FileDiagnostic("%s open ...\r\n", fullPath);
        fileHeader = static_cast<ReplayFileHeader*>(ReadFileStream(sizeof(ReplayFileHeader)));
        if (fileHeader->magic != 0x72383174 || fileHeader->version != 6) {
            CloseFileStream();
            _chdir(g_GameDirectory);
            return -1;
        }
        compressed = static_cast<unsigned char*>(ReadFileStream(fileHeader->compressedSize));
        CloseFileStream();
    } else {
        unsigned int size;
        fileHeader = reinterpret_cast<ReplayFileHeader*>(ReadGameFile(path, &size, 0));
        compressed = reinterpret_cast<unsigned char*>(fileHeader + 1);
    }

    playbackData = static_cast<unsigned char*>(malloc(fileHeader->decompressedSize));
    DecodeResourceBlock(compressed, fileHeader->compressedSize, 0x5C, 0xE1, 0x400, fileHeader->compressedSize);
    DecodeResourceBlock(compressed, fileHeader->compressedSize, 0x7D, 0x3A, 0x100, fileHeader->compressedSize);
    DecompressLzss(compressed, fileHeader->compressedSize, playbackData, fileHeader->decompressedSize);
    dataHeader = reinterpret_cast<ReplayDataHeader*>(playbackData);

    ReplaySnapshot* stage = reinterpret_cast<ReplaySnapshot*>(dataHeader + 1);
    for (int i = 0; i < (dataHeader->stageCount >= 8 ? 6 : dataHeader->stageCount); ++i) {
        playbackStages[stage->stage].snapshot = stage;
        playbackStages[stage->stage].inputBegin = reinterpret_cast<ReplayFrame*>(stage + 1);
        playbackStages[stage->stage].fpsBegin = reinterpret_cast<unsigned char*>(
            playbackStages[stage->stage].inputBegin + stage->frameCount);
        stage = reinterpret_cast<ReplaySnapshot*>(reinterpret_cast<unsigned char*>(stage + 1) + stage->inputBytes);
    }
    if (!(g_GameState.flags & 0x40) && compressed) {
        free(compressed);
    }
    _chdir(g_GameDirectory);
    return 0;
}

} // namespace th18
