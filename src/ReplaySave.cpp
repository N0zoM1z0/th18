#include "Replay.hpp"
#include "ReplayTiming.hpp"
#include "ArchiveFile.hpp"
#include "CriticalSections.hpp"
#include "FileStream.hpp"
#include "GameWindow.hpp"
#include "Lzss.hpp"
#include "TextFormat.hpp"

#include <direct.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

namespace th18 {

extern const char* g_ReplayCharacterNames[]; // 0x004B41E0
extern const char* g_ReplayDifficultyNames[]; // 0x004B41C0

namespace {

struct ReplayUserBlock {
    unsigned int magic;
    unsigned int size;
    unsigned char type;
    unsigned char unknown009[3];
    char text[1];
};
static_assert(offsetof(ReplayUserBlock, text) == 0xC, "Replay USER block text");

inline int FrameCount(const ReplayChunk* chunk)
{
    return chunk->nextFrame - chunk->frames;
}

inline int FpsBytes(const ReplayChunk* chunk)
{
    return chunk->nextFps - chunk->fpsSamples;
}

__forceinline void WriteStreamBytes(HANDLE stream, const void* data, DWORD size)
{
    if (stream != INVALID_HANDLE_VALUE) {
        DWORD written;
        WriteFile(stream, data, size, &written, NULL);
        if (size != written) {
            CloseHandle(g_FileStreamHandle);
            LeaveLock(kFileStreamLock);
        }
    }
}

__forceinline void WriteUserBlock(ReplayUserBlock* block, char* end)
{
    ++end; // Include the terminating NUL.
    char* start = reinterpret_cast<char*>(block);
    const int remainder = (int)(end - start) % 4;
    if (remainder != 0) end += 4 - remainder;
    const int size = (int)(end - start);
    const HANDLE stream = g_FileStreamHandle;
    block->size = size;
    WriteStreamBytes(stream, block, size);
}

} // namespace

// 0x00461E90. Serialize the existing recording, including the original
// per-stage frame/FPS split and the two trailing USER metadata records.
int __stdcall SaveReplay(const char* path, const char* playerName, int, int finishRecording)
{
    ReplayManager* replay = g_ReplayManager;
    int lastStage = 0;
    int firstStage = 0;
    strcpy(replay->dataHeader->name, playerName);
    for (int i = (int)strlen(playerName); i < 8; ++i) {
        replay->dataHeader->name[i] = ' ';
    }

    if (!(replay->saveFlags & 1) && finishRecording) {
        if (replay->currentChunk->entry->AppendFrame(0xffff, 0xffff, 0xffff)) {
            replay->currentChunk = replay->NewChunk(replay->recordingStage);
        }
    }

    char fullPath[260];
    FormatText(fullPath, "replay/%s", path);
    int size = sizeof(ReplayDataHeader);
    int stageCount = 0;
    for (int i = 0; i < 8; ++i) {
        ReplaySnapshot* stage = replay->snapshots[i];
        if (stage != NULL) {
            lastStage = i;
            if (!firstStage) firstStage = i;
            if (!(replay->saveFlags & 1)) {
                stage->inputBytes = 0;
            }
            size += sizeof(ReplaySnapshot);
            for (ReplayChunkNode* node = replay->chunksByStage[i].next; node; node = node->next) {
                ReplayChunk* chunk = node->entry;
                int frames = FrameCount(chunk);
                int bytes = frames * sizeof(ReplayFrame) + FpsBytes(chunk);
                size += bytes;
                if (!(replay->saveFlags & 1)) {
                    stage->inputBytes += bytes;
                    stage->frameCount += frames;
                }
            }
            ++stageCount;
        }
    }
    replay->dataHeader->stageCount = stageCount;
    replay->dataHeader->score = g_GameState.run.unknown020;
    replay->dataHeader->slowdown = 100.0f -
        (float)(g_ReplayTimingStatistics->elapsedFrames / g_ReplayTimingStatistics->expectedFrames) * 100.0f;

    unsigned char* data = static_cast<unsigned char*>(malloc(size));
    memcpy(data, replay->dataHeader, sizeof(ReplayDataHeader));
    int offset = sizeof(ReplayDataHeader);
    for (int i = 0; i < 8; ++i) {
        const ReplaySnapshot* stage = replay->snapshots[i];
        if (stage == NULL) continue;
        memcpy(data + offset, stage, sizeof(ReplaySnapshot));
        offset += sizeof(ReplaySnapshot);
        const ReplayChunkNode* firstChunk = replay->chunksByStage[i].next;
        for (const ReplayChunkNode* node = firstChunk; node; node = node->next) {
            ReplayChunk* chunk = node->entry;
            memcpy(data + offset, chunk->frames, FrameCount(chunk) * sizeof(ReplayFrame));
            offset += FrameCount(chunk) * sizeof(ReplayFrame);
        }
        for (const ReplayChunkNode* node = firstChunk; node; node = node->next) {
            ReplayChunk* chunk = node->entry;
            memcpy(data + offset, chunk->fpsSamples, FpsBytes(chunk));
            offset += FpsBytes(chunk);
        }
    }

    int compressedSize;
    unsigned char* compressed = CompressLzss(data, offset, &compressedSize);
    free(data);
    const int encodedSize = compressedSize;
    EncodeResourceBlock(compressed, encodedSize, 0x7d, 0x3a, 0x100, encodedSize);
    EncodeResourceBlock(compressed, encodedSize, 0x5c, 0xe1, 0x400, encodedSize);
    replay->fileHeader->decompressedSize = offset;
    replay->fileHeader->compressedSize = encodedSize;
    ReplayFileHeader* header = replay->fileHeader;
    header->userDataOffset = header->compressedSize + sizeof(ReplayFileHeader);

    _chdir(g_SaveDirectory);
    OpenFileStream(fullPath);
    WriteStreamBytes(g_FileStreamHandle, replay->fileHeader, sizeof(ReplayFileHeader));
    WriteStreamBytes(g_FileStreamHandle, compressed, compressedSize);
    if (compressed) free(compressed);

    ReplayUserBlock* block = static_cast<ReplayUserBlock*>(malloc(0xffff));
    memset(block, 0, 0xffff);
    block->magic = 0x52455355; // USER
    char* text = block->text;
    text += FormatText(text, "%s \x83\x8a\x83\x76\x83\x8c\x83\x43\x83\x74\x83\x40\x83\x43\x83\x8b\x8f\xee\x95\xf1\r\n",
                    "\x93\x8c\x95\xfb\x93\xf8\x97\xb4\x93\xb4");
    text += FormatText(text, "Version %s\r\n", "1.00a");
    text += FormatText(text, "Name %s\r\n", replay->dataHeader->name);
    const tm* date = _gmtime64(&replay->dataHeader->timestamp);
    text += FormatText(text, "Date %.2d/%.2d/%.2d %.2d:%.2d\r\n",
        date->tm_year % 100, date->tm_mon + 1, date->tm_mday, date->tm_hour, date->tm_min);
    text += FormatText(text, "Chara %s\r\n",
        g_ReplayCharacterNames[replay->dataHeader->character + replay->dataHeader->characterVariant]);
    text += FormatText(text, "Rank %s\r\n", g_ReplayDifficultyNames[replay->dataHeader->difficulty]);
    int stageLength;
    if (replay->dataHeader->completionStage >= 8) {
        if (firstStage == 7) stageLength = FormatText(text, "Extra Stage Clear\r\n");
        else stageLength = FormatText(text, "Stage All Clear\r\n");
    } else if (firstStage == lastStage) {
        if (firstStage == 7) stageLength = FormatText(text, "Extra Stage\r\n");
        else stageLength = FormatText(text, "Stage %d\r\n", firstStage);
    } else {
        stageLength = FormatText(text, "Stage %d \x81\x60 %d\r\n", firstStage, lastStage);
    }
    text += stageLength;
    text += FormatText(text, "Score %d\r\n", replay->dataHeader->score);
    text += FormatText(text, "Slow Rate %2.2f\r\n", replay->dataHeader->slowdown);
    WriteUserBlock(block, text);

    memset(block, 0, 0xffff);
    block->magic = 0x52455355;
    block->type = 1;
    text = block->text;
    text += FormatText(text, "\x83\x52\x83\x81\x83\x93\x83\x67\x82\xf0\x8f\x91\x82\xaf\x82\xdc\x82\xb7");
    WriteUserBlock(block, text);
    free(block);
    if (g_FileStreamHandle != INVALID_HANDLE_VALUE) {
        CloseHandle(g_FileStreamHandle);
        LeaveLock(kFileStreamLock);
    }
    _chdir(g_GameDirectory);
    replay->saveFlags |= 1;
    return 0;
}

} // namespace th18
