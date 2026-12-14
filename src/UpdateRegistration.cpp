#include "UpdateRegistry.hpp"
#include "CriticalSections.hpp"

namespace th18 {

static inline void InsertAfter(UpdateNode* position, UpdateNode* node)
{
    if (position->next != NULL) {
        node->next = position->next;
        position->next->previous = node;
    }
    if (position->alternate != NULL) {
        position->alternate = node;
    }
    position->next = node;
    node->previous = position;
}

// 0x00401180
int __stdcall RegisterTick(UpdateFunction* function, int priority)
{
    UpdateRegistry* registry = g_UpdateRegistry;
    int result = 0;
    if (function->onRegistration != NULL) {
        result = function->onRegistration(function->argument);
        function->onRegistration = NULL;
    }
    EnterLock(0);
    function->priority = priority;
    UpdateNode* node = &registry->tickHead.node;
    for (UpdateNode* next = node->next; next != NULL && next->entry->priority < priority; next = node->next) {
        node = next;
    }
    InsertAfter(node, &function->node);
    LeaveLock(0);
    return result;
}

// 0x00401230
int __stdcall RegisterDraw(UpdateFunction* function, int priority)
{
    UpdateRegistry* registry = g_UpdateRegistry;
    int result = 0;
    if (function->onRegistration != NULL) {
        result = function->onRegistration(function->argument);
        function->onRegistration = NULL;
    }
    EnterLock(0);
    function->priority = priority;
    UpdateNode* node = &registry->drawHead.node;
    for (UpdateNode* next = node->next; next != NULL && next->entry->priority < priority; next = node->next) {
        node = next;
    }
    InsertAfter(node, &function->node);
    LeaveLock(0);
    return result;
}

// 0x00401530
UpdateFunction* __stdcall CreateUpdateFunction(UpdateCallback function)
{
    UpdateFunction* f = new UpdateFunction;
    f->flags |= kHeapAllocated;
    f->function = function;
    f->onRegistration = NULL;
    f->onCleanup = NULL;
    return f;
}

} // namespace th18
