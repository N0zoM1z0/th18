#pragma once

#include "AnmManager.hpp"
#include "UpdateRegistry.hpp"
#include <string.h>

namespace th18 {

// Pending card-unlock notifications, packed as card id and reason.
struct TrophyQueue {
    unsigned int entries[128];
    int count;
    int capacity;

    TrophyQueue()
    {
        memset(this, 0, sizeof(*this));
        capacity = 128;
    }

    void Push(unsigned int value)
    {
        if (count < capacity) {
            entries[count++] = value;
        }
    }

    unsigned int Pop(); // 0x00419360
};

struct TrophyNotice {
    unsigned int flags;
    UpdateFunction* tick;
    UpdateFunction* draw;
    AnmLoaded* anm;
    TrophyQueue queue;
    int previousState;
    int state;
    int stateCounter;
    int delay;
    FrameTimer timer;
    AnmId banner;
    AnmId name;
    AnmId caption;

    void SetState(int next); // 0x00418D70
    TrophyNotice* Destroy(int); // 0x00419090
    int Run(); // 0x00419170

    void ChangeState(int next)
    {
        previousState = state;
        state = next;
        stateCounter = 0;
        timer.Reset();
    }
};

static_assert(sizeof(TrophyQueue) == 0x208, "Trophy queue extent");
static_assert(offsetof(TrophyNotice, state) == 0x21C, "Trophy state offset");
static_assert(offsetof(TrophyNotice, timer) == 0x228, "Trophy timer offset");
static_assert(sizeof(TrophyNotice) == 0x248, "Trophy notice extent");
extern TrophyNotice* g_TrophyNotice; // 0x004CF2A8

TrophyNotice* __fastcall NotifyCardUnlock(unsigned int id, int reason); // 0x00418DE0

} // namespace th18
