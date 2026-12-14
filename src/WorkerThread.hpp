#pragma once

#include <windows.h>

namespace th18 {

// Observed members of the game's Win32 worker-thread wrapper.
struct WorkerThread {
    typedef unsigned (__stdcall *Callback)(void*);
    // Native vtable contains the scalar-deleting destructor.
    HANDLE handle;
    unsigned int id;
    int stopRequested;
    int running;
    DWORD unknown14;
    Callback callback;

    WorkerThread() : handle(NULL), id(0), stopRequested(0), running(0) {}
    virtual ~WorkerThread() noexcept(false) { Wait(); }

    void Wait(); // 0x00402B30
    void Start(Callback callback, void* argument); // 0x00402BB0
};

static_assert(sizeof(WorkerThread) == 0x1C, "Worker thread extent");

} // namespace th18
