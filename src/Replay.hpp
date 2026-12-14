#pragma once

#include <stddef.h>
#include <string.h>
#include "GameRunState.hpp"

namespace th18 {

struct ReplayFrame {
    unsigned short input;
    unsigned short rising;
    unsigned short falling;
};
struct ReplayChunk;
struct ReplayChunkNode {
    ReplayChunk* entry;
    ReplayChunkNode* next;
    ReplayChunkNode* previous;
    ReplayChunkNode* alternate;

    void Init(ReplayChunk* owner)
    {
        entry = owner;
        next = 0;
        previous = 0;
        alternate = 0;
    }
};

struct ReplayChunk {
    ReplayFrame frames[900];
    ReplayFrame* nextFrame;
    unsigned char fpsSamples[30];
    unsigned char unknown153A[0x18A0 - 0x153A];
    unsigned char* nextFps;
    ReplayChunkNode node;

    int AppendFrame(unsigned short input, unsigned short rising, unsigned short falling); // 0x00463060
};

struct ReplayFileHeader {
    unsigned int magic;
    unsigned short version;
    unsigned char unknown006[0x10 - 6];
    unsigned int unknown010;
    unsigned char unknown014[8];
    unsigned int compressedSize;
    unsigned int decompressedSize;
};
static_assert(sizeof(ReplayFileHeader) == 0x24, "Replay file header");

struct ReplayDataHeader {
    unsigned char unknown000[0xA8];
    int stageCount;
    unsigned char unknown0AC[0xC8 - 0xAC];
};
static_assert(sizeof(ReplayDataHeader) == 0xC8, "Replay data header");

struct ReplaySnapshot {
    short stage;
    short unknown002;
    int frameCount;
    int inputBytes;
    unsigned char unknown00C[0x968 - 0xC];
    GameRunState run;
    int cardIds[256];
    int cardStates[256];
    int selectedCard;
    int unknown1268;
};

struct ReplayStageData {
    ReplayFrame* inputBegin;
    ReplayFrame* inputCurrent;
    unsigned char* fpsBegin;
    unsigned char* fpsCurrent;
    ReplaySnapshot* snapshot;
    int frameCurrent;
    unsigned char unknown018[0x10];
};

struct ReplayManager {
    unsigned char unknown000[0x14];
    ReplayFileHeader* fileHeader; // +0x14
    ReplayDataHeader* dataHeader; // +0x18
    ReplaySnapshot* snapshots[8]; // +0x1C
    ReplayChunkNode chunksByStage[8];
    ReplayChunkNode* currentChunk;
    int chunkCount;
    ReplayStageData playbackStages[8]; // +0xC4
    unsigned char* playbackData; // +0x204
    unsigned char unknown208[0x21C - 0x208];
    char filename[256]; // +0x21C

    int LoadPlayback(const char* path); // 0x00462680

    ReplayChunkNode* NewChunk(int stage); // 0x004630E0
    void FreeChunks(int stage); // 0x00463180
};

static_assert(sizeof(ReplaySnapshot) == 0x126C, "Replay stage record extent");
static_assert(offsetof(ReplayManager, playbackData) == 0x204, "Replay decoded data");
static_assert(offsetof(ReplayManager, filename) == 0x21C, "Replay filename");
static_assert(sizeof(ReplayManager) == 0x31C, "Replay manager extent");
static_assert(offsetof(ReplaySnapshot, cardIds) == 0xA64, "Replay card ids");
static_assert(offsetof(ReplaySnapshot, selectedCard) == 0x1264, "Replay selected card");
static_assert(sizeof(ReplayStageData) == 0x28, "Replay playback stage extent");
static_assert(offsetof(ReplayManager, playbackStages) + offsetof(ReplayStageData, snapshot) == 0xD4, "Playback snapshot");
extern ReplayManager* g_ReplayManager; // 0x004CF418

static_assert(sizeof(ReplayChunk) == 0x18B4, "Replay chunk extent");
static_assert(offsetof(ReplayChunk, nextFrame) == 0x1518, "Replay frame pointer");
static_assert(offsetof(ReplayChunk, node) == 0x18A4, "Replay node offset");
static_assert(offsetof(ReplayManager, chunkCount) == 0xC0, "Replay chunk count");

struct GameState {
    unsigned char unknown000[8];
    union {
        unsigned int flags;
        struct {
            unsigned int unknown0 : 4;
            unsigned int mode : 2;
            unsigned int unknown6 : 26;
        };
    };
    unsigned char unknown00C[0x1C - 0xC];
    GameRunState run; // +0x1C
    void SetMode(unsigned int mode); // 0x004630B0
};

static_assert(offsetof(GameState, run) == 0x1C, "Run snapshot offset");
static_assert(offsetof(GameState, run) + offsetof(GameRunState, spellId) == 0x54, "Game spell id");
extern GameState g_GameState; // 0x004CCCC0

} // namespace th18
