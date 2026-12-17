#include "PauseSubmenus.hpp"
#include "CriticalSections.hpp"
#include "WorkerThread.hpp"

namespace th18 {

extern WorkerThread g_MenuLoadWorker; // 0x004CD884

int __stdcall StartMenuLoadingThread(void (*load)(), void* /* context */)
{
    EnterLock(6);
    // Native x86 passes the no-argument loader directly to the CRT worker.
    WorkerThread::Callback entry = reinterpret_cast<WorkerThread::Callback>(load);
    g_MenuLoadWorker.Start(entry, nullptr);

    LeaveLock(6);
    return 0;
}

} // namespace th18
