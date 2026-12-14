#include "Replay.hpp"
#include "GameThread.hpp"
#include "Rng.hpp"
#include "UpdateRegistry.hpp"

namespace th18 {

extern int g_ReplayStartFlag; // 0x004CD5F4, low bit saved in stage flags

namespace {

inline UpdateFunction* CreateRecordingCallback(ReplayManager* replay, UpdateCallback callback)
{
    UpdateFunction* update = new UpdateFunction;
    update->function = callback;
    update->onRegistration = NULL;
    update->onCleanup = NULL;
    update->argument = replay;
    update->flags = (update->flags & ~kActive) | kHeapAllocated;
    return update;
}

inline UpdateFunction* CreatePlaybackCallback(ReplayManager* replay, UpdateCallback callback)
{
    UpdateFunction* update = CreateUpdateFunction(callback);
    update->flags &= ~kActive;
    update->argument = replay;
    return update;
}

} // namespace

int ReplayManager::Initialize(int requestedMode, const char* path)
{
    mode = requestedMode;
    if (requestedMode == 0) {
        g_ReplayManager = this;
        FreeChunks(g_GameState.run.stage);
        currentChunk = NewChunk(g_GameState.run.stage);

        ReplayFileHeader* header = new ReplayFileHeader;
        memset(header, 0, sizeof(*header));
        header->magic = 0x72383174;
        header->version = 6;
        header->unknown010 = 0x100;
        fileHeader = header;

        ReplayDataHeader* data = new ReplayDataHeader;
        memset(data, 0, sizeof(*data));
        dataHeader = data;
        ReplaySnapshot* snapshot = new ReplaySnapshot;
        memset(snapshot, 0, sizeof(*snapshot));
        snapshots[g_GameState.run.stage] = snapshot;
        snapshot = snapshots[g_GameState.run.stage];

        dataHeader->character = g_GameState.run.character;
        dataHeader->characterVariant = g_GameState.run.unknown01C;
        dataHeader->difficulty = g_GameState.run.difficulty;
        dataHeader->modeFlags = (dataHeader->modeFlags & ~1u) | ((g_GameState.flags >> 4) & 1u);
        dataHeader->modeFlags = (dataHeader->modeFlags & ~2u) | (g_GameState.mode == 2 ? 2u : 0u);
        dataHeader->spellId = g_GameState.run.spellId;
        if (g_GameThread) {
            dataHeader->settings = g_GameThread->settings;
        }

        snapshot->stage = (short)g_GameState.run.stage;
        snapshot->rngSeed = g_ReplayRng.seed;
        g_ReplayRng.generationCount = 0;
        snapshot->stageFlags = (snapshot->stageFlags & ~1u) | (g_ReplayStartFlag & 1u);
        if (g_ReplayStartFlag != 0) {
            snapshot->playerPositionX = 0;
            snapshot->playerPositionY = 0;
        }
        snapshot->initialRun = g_GameState.run;
        unsigned int value = 0;
        for (int i = 0; i < 20; ++i, value += 0xdeaddeadU) {
            snapshot->initialPattern[i] = value;
        }
        dataHeader->unknown0BC = g_GameState.run.unknown028;

        UpdateFunction* update = CreateRecordingCallback(this, RecordReplayFrame);
        RegisterTick(update, 17);
        tickCallback = update;
        update = CreateRecordingCallback(this, ReplayAuxiliaryTick);
        RegisterTick(update, 35);
        auxiliaryCallback = update;
        update = CreateRecordingCallback(this, DrawReplayFps);
        RegisterDraw(update, 77);
        drawCallback = update;
        recordingStage = g_GameState.run.stage;
        frameCounter = -1;
        return 0;
    }
    if (requestedMode == 1) {
        g_ReplayManager = this;
        if (LoadPlayback(path) != 0) return -1;

        g_GameThread->settings = dataHeader->settings;
        ReplayStageData& stage = playbackStages[g_GameState.run.stage];
        ReplaySnapshot* snapshot = stage.snapshot;
        stage.inputCurrent = stage.inputBegin;
        stage.fpsCurrent = stage.fpsBegin;
        stage.frameCurrent = -1;
        g_GameState.run.character = dataHeader->character;
        g_GameState.run.unknown01C = dataHeader->characterVariant;
        g_GameState.run.difficulty = dataHeader->difficulty;
        g_ReplayRng.seed = snapshot->rngSeed;
        g_ReplayRng.generationCount = 0;
        g_GameState.run = snapshot->initialRun;
        int spellId = g_GameState.run.spellId;
        unsigned int flags = g_GameState.flags;
        if ((flags & 0x30) != 0x20) spellId = -1;
        if (g_GameState.run.spellId < 0) {
            flags &= ~0x30u;
        } else {
            flags = (flags & ~0x10u) | 0x20u;
        }
        g_GameState.flags = flags;
        g_GameState.run.spellId = spellId;

        UpdateFunction* update = CreatePlaybackCallback(this, PlayReplayFrame);
        RegisterTick(update, 17);
        tickCallback = update;
        update = CreatePlaybackCallback(this, ReplayAuxiliaryTick);
        RegisterTick(update, 35);
        auxiliaryCallback = update;
        update = CreatePlaybackCallback(this, DrawReplayFps);
        RegisterDraw(update, 77);
        drawCallback = update;
        recordingStage = -1;
        return 0;
    }
    if (requestedMode == 2 && LoadPlayback(path) != 0) return -1;
    return 0;
}

} // namespace th18
