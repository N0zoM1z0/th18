#include "Replay.hpp"
#include "UpdateRegistry.hpp"
#include "CriticalSections.hpp"

namespace th18 {

ReplayStageData::ReplayStageData()
{
    memset(this, 0, sizeof(*this));
    fpsCurrent = fpsBegin;
    node.entry = this;
    node.next = NULL;
    node.previous = NULL;
    node.alternate = NULL;
}

ReplayStageData::~ReplayStageData() noexcept(false)
{
    if (node.next != NULL) node.next->previous = node.previous;
    if (node.previous != NULL) node.previous->next = node.next;
    node.previous = node.next = NULL;
}

ReplayManager::ReplayManager()
{
    memset(this, 0, sizeof(*this));
}

namespace {
inline void UnregisterReplayCallback(UpdateFunction* callback)
{
    if (callback != NULL) {
        UpdateRegistry* registry = g_UpdateRegistry;
        EnterLock(0);
        registry->Unregister(callback);
        LeaveLock(0);
    }
}
}

ReplayManager::~ReplayManager() noexcept
{
    delete fileHeader;
    for (int stage = 0; stage < 8; ++stage) {
        FreeChunks(stage);
    }
    delete dataHeader;
    dataHeader = NULL;
    for (int stage = 0; stage < 8; ++stage) {
        delete snapshots[stage];
        snapshots[stage] = NULL;
    }
    UnregisterReplayCallback(tickCallback);
    UnregisterReplayCallback(auxiliaryCallback);
    UnregisterReplayCallback(drawCallback);
    if (this == g_ReplayManager) g_ReplayManager = NULL;
}

// The pause menu calls this factory both while listing slots and after saving.
__declspec(noinline) ReplayManager* __fastcall CreateReplayInspector(const char* path)
{
    ReplayManager* replay = new ReplayManager;
    replay->mode = 2;
    if (replay->LoadPlayback(path) != 0) {
        delete replay;
        return NULL;
    }
    return replay;
}

} // namespace th18
