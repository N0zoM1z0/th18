#include "WorkerThread.hpp"

#include <process.h>

namespace th18 {

// 0x00402B30
void WorkerThread::Wait()
{
    if (handle != NULL) {
        stopRequested = 1;
        running = 0;
        while (WaitForSingleObject(handle, 200) == WAIT_TIMEOUT) {
            stopRequested = 1;
            running = 0;
            Sleep(1);
        }
        CloseHandle(handle);
        handle = NULL;
        callback = NULL;
    }
}

// 0x00402BB0
void WorkerThread::Start(Callback entry, void* argument)
{
    Wait();
    callback = entry;
    running = 1;
    stopRequested = 0;
    handle = reinterpret_cast<HANDLE>(_beginthreadex(NULL, 0, entry, argument, 0, &id));
}

} // namespace th18
