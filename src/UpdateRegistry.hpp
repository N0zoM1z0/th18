#pragma once

#include <stddef.h>

namespace th18 {

struct UpdateFunction;
struct UpdateNode {
    UpdateFunction* entry;
    UpdateNode* next;
    UpdateNode* previous;
    UpdateNode* alternate;

    void Init(UpdateFunction* owner)
    {
        entry = owner;
        next = 0;
        previous = 0;
        alternate = 0;
    }
};

typedef int (__fastcall *UpdateCallback)(void* argument);

enum UpdateResult {
    kRemove = 0, kContinue = 1, kExecuteAgain = 2, kBreak = 3,
    kExitSuccess = 4, kExitError = 5, kRestart = 6,
    kCleanup = 7, kExitSuccess8 = 8
};

enum UpdateFlags {
    kHeapAllocated = 1,
    kActive = 2
};

struct UpdateFunction {
    int priority;
    unsigned int flags;
    UpdateCallback function;
    UpdateCallback onRegistration;
    UpdateCallback onCleanup;
    UpdateNode node;
    void* argument;

    UpdateFunction()
    {
        flags &= ~kHeapAllocated;
        function = 0;
        onRegistration = 0;
        onCleanup = 0;
        priority = 0;
        node.Init(this);
    }

    ~UpdateFunction()
    {
        function = 0;
        onRegistration = 0;
        onCleanup = 0;
    }
};

struct UpdateRegistry {
    UpdateFunction tickHead;
    UpdateFunction drawHead;
    UpdateNode* iterNext;
    int cleaningUp;

    int RunTick(); // 0x004012E0
    void Unregister(UpdateFunction* function); // 0x004015A0
};

static_assert(sizeof(UpdateFunction) == 0x28, "Update function extent");
static_assert(offsetof(UpdateFunction, node) == 0x14, "Update node offset");
static_assert(offsetof(UpdateRegistry, iterNext) == 0x50, "Update iterator offset");

extern UpdateRegistry* g_UpdateRegistry; // 0x004CF294

int __stdcall RegisterTick(UpdateFunction* function, int priority); // 0x00401180
int __stdcall RegisterDraw(UpdateFunction* function, int priority); // 0x00401230
int RunDraw(); // 0x00401420
UpdateFunction* __stdcall CreateUpdateFunction(UpdateCallback function); // 0x00401530

} // namespace th18
