#pragma once

#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include "GameRunState.hpp"
#include "GameSettings.hpp"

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
    unsigned char unknown006[6];
    unsigned int userDataOffset; // +0x0C
    unsigned int unknown010;
    unsigned char unknown014[8];
    unsigned int compressedSize;
    unsigned int decompressedSize;
};
static_assert(sizeof(ReplayFileHeader) == 0x24, "Replay file header");

struct ReplayDataHeader {
    char name[10];
    unsigned char modeFlags; // +0xA
    unsigned char unknown00B[5];
    int64_t timestamp; // +0x10, 64-bit CRT time
    int score; // +0x18
    GameSettings settings; // +0x1C
    float slowdown;
    int stageCount;
    int character, characterVariant, difficulty;
    int completionStage; // +0xB8
    int unknown0BC;
    int spellId; // +0xC0
    unsigned char unknown0C4[4];
};
static_assert(sizeof(ReplayDataHeader) == 0xC8, "Replay data header");

struct ReplaySnapshot {
    short stage;
    unsigned short rngSeed;
    int frameCount;
    int inputBytes;
    int playerPositionX, playerPositionY; // +0x0C
    int playerState; // +0x14
    unsigned int initialPattern[20]; // +0x18
    GameRunState initialRun; // +0x68
    unsigned char unknown164[0x968 - 0x164];
    GameRunState run;
    int cardIds[256];
    int cardStates[256];
    int selectedCard;
    unsigned int stageFlags; // +0x1268
};

struct UpdateFunction;
struct ReplayStageData;
struct ReplayStageNode {
    ReplayStageData* entry;
    ReplayStageNode* next;
    ReplayStageNode* previous;
    ReplayStageNode* alternate;
};

struct ReplayStageData {
    ReplayFrame* inputBegin;
    ReplayFrame* inputCurrent;
    unsigned char* fpsBegin;
    unsigned char* fpsCurrent;
    ReplaySnapshot* snapshot;
    int frameCurrent;
    ReplayStageNode node;

    ReplayStageData();
    ~ReplayStageData() noexcept(false);
};

struct ReplayManager {
    unsigned int unknown000;
    UpdateFunction* tickCallback; // +0x04
    UpdateFunction* drawCallback; // +0x08
    int mode; // +0x0C
    int fastForward; // +0x10
    ReplayFileHeader* fileHeader; // +0x14
    ReplayDataHeader* dataHeader; // +0x18
    ReplaySnapshot* snapshots[8]; // +0x1C
    ReplayChunkNode chunksByStage[8];
    ReplayChunkNode* currentChunk;
    int chunkCount;
    ReplayStageData playbackStages[8]; // +0xC4
    unsigned char* playbackData; // +0x204
    unsigned char fpsSample; // +0x208
    unsigned char unknown209[3];
    int frameCounter; // +0x20C
    UpdateFunction* auxiliaryCallback; // +0x210
    int recordingStage; // +0x214
    unsigned int saveFlags; // +0x218
    char filename[256]; // +0x21C

    ReplayManager();
    ~ReplayManager() noexcept;

    int Initialize(int mode, const char* path); // 0x004615E0
    int LoadPlayback(const char* path); // 0x00462680

    ReplayChunkNode* NewChunk(int stage); // 0x004630E0
    void FreeChunks(int stage); // 0x00463180
};

ReplayManager* __fastcall CreateReplayInspector(const char* path); // 0x00461CF0
int __stdcall FinishReplayMetadata(int cleared); // 0x00461E40
int __fastcall RecordReplayFrame(void* argument); // 0x00462940
int __fastcall PlayReplayFrame(void* argument); // 0x00462A50
int __fastcall ReplayAuxiliaryTick(void* argument); // 0x00462C30
int __fastcall ReplayFastForward(void* argument); // 0x00461DB0
int __fastcall DrawReplayFps(void* argument); // 0x00462C50
int __stdcall SaveReplay(const char* path, const char* playerName, int unused, int finishRecording); // 0x00461E90

static_assert(offsetof(ReplayStageData, node) == 0x18, "Replay stage node");
static_assert(offsetof(ReplayManager, auxiliaryCallback) == 0x210, "Replay auxiliary callback");
static_assert(offsetof(ReplaySnapshot, initialRun) == 0x68, "Initial run state");
static_assert(offsetof(ReplayDataHeader, settings) == 0x1C, "Replay config snapshot");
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
    unsigned int highScore; // +0x00
    unsigned int unknown004;
    union {
        unsigned int flags;
        struct {
            unsigned int unknown0 : 4;
            unsigned int mode : 2;
            unsigned int unknown6 : 26;
        };
    };
    unsigned char unknown00C[4];
    int continuesRemaining; // +0x10
    unsigned char unknown014[8];
    GameRunState run; // +0x1C
    unsigned char unknown118[8];
    double playTimeStart; // +0x120
    void AccumulatePlayTime(); // 0x00443DC0
    int GetChapter() const; // 0x00406AA0
    void SetMode(unsigned int mode); // 0x004630B0
};

static_assert(offsetof(GameState, playTimeStart) == 0x120, "Play time origin");
static_assert(offsetof(GameState, run) == 0x1C, "Run snapshot offset");
static_assert(offsetof(GameState, run) + offsetof(GameRunState, spellId) == 0x54, "Game spell id");
extern GameState g_GameState; // 0x004CCCC0

} // namespace th18
