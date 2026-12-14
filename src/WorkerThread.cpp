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

} // namespace th18
