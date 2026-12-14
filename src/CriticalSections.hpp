// Global critical-section table shared by the game's worker threads.
//
// WinMain initializes all fourteen sections in a loop at 0x004712DF and then
// sets `initialized`. Every lock helper checks that flag first and keeps a
// per-section nesting count next to the sections.
#pragma once

#include <windows.h>

namespace th18 {

enum CriticalSectionId {
    // Guards the single global file stream (see FileStream.cpp).
    kFileStreamLock = 2,
    // Guards appends to a LogBuffer (see DebugLog.cpp).
    kLogLock = 3,
    kScreenshotLock = 6,
    kAnmAllocationLock = 9,
    kRngLock = 10,
    kReplayRngLock = 10,
    kCriticalSectionCount = 14,
};

struct CriticalSectionTable {
    CRITICAL_SECTION sections[kCriticalSectionCount]; // +0x000
    unsigned char depth[kCriticalSectionCount];       // +0x150
    bool initialized;                                 // +0x15E
};

extern CriticalSectionTable g_CriticalSections; // 0x00521660

inline void EnterLock(int id)
{
    if (g_CriticalSections.initialized) {
        EnterCriticalSection(&g_CriticalSections.sections[id]);
        g_CriticalSections.depth[id]++;
    }
}

inline void LeaveLock(int id)
{
    if (g_CriticalSections.initialized) {
        LeaveCriticalSection(&g_CriticalSections.sections[id]);
        g_CriticalSections.depth[id]--;
    }
}

// Out-of-line dynamic-index variants at 0x00404F90 and 0x00404F60.
void __stdcall EnterCriticalSectionById(int id);
void __stdcall LeaveCriticalSectionById(int id);

} // namespace th18
