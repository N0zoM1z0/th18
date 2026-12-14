#pragma once

#include <windows.h>

namespace th18 {

// Observed members of the game's Win32 worker-thread wrapper.
struct WorkerThread {
    DWORD unknown00;
    HANDLE handle;
    unsigned int id;
    int stopRequested;
    int running;
    DWORD unknown14;
    int (*callback)();

    void Wait(); // 0x00402B30
    void Start(int (*callback)(), void* argument); // 0x00402BB0
};

} // namespace th18
