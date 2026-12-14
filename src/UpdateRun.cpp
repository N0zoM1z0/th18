#include "UpdateRegistry.hpp"
#include "CriticalSections.hpp"

namespace th18 {

// 0x004012E0
int UpdateRegistry::RunTick()
{
    int count;
    UpdateNode* node;
    UpdateFunction* function;

    EnterLock(0);
restart:
    count = 0;
    for (node = tickHead.node.next; node != NULL; node = iterNext) {
        iterNext = node->next;
        function = node->entry;
        if (function->function == NULL) {
            continue;
        }
        while (function->flags & kActive) {
            if (cleaningUp) goto cleanup;
            LeaveLock(0);
            int result = function->function(function->argument);
            EnterLock(0);
            switch (result) {
            case kRemove:
                Unregister(function);
                break;
            case kExecuteAgain:
                continue;
            case kExitSuccess:
            case kExitSuccess8:
                count = 0;
                goto done;
            case kBreak:
                count = 1;
                goto done;
            case kExitError:
                count = -1;
                goto done;
            case kRestart:
                goto restart;
            case kCleanup:
cleanup:
                if (function->onCleanup != NULL) {
                    function->onCleanup(function->argument);
                }
                break;
            }
            break;
        }
        ++count;
    }
done:
    LeaveLock(0);
    return count;
}

// 0x00401420
int RunDraw()
{
    UpdateRegistry* registry = g_UpdateRegistry;
    EnterLock(0);
    int count = 0;
    for (UpdateNode* node = registry->drawHead.node.next; node != NULL; node = registry->iterNext) {
        registry->iterNext = node->next;
        UpdateFunction* function = node->entry;
        if (function->function == NULL) {
            continue;
        }
        while (function->flags & kActive) {
            LeaveLock(0);
            int result = function->function(function->argument);
            EnterLock(0);
            switch (result) {
            case kRemove:
                registry->Unregister(function);
                break;
            case kExecuteAgain:
                continue;
            case kExitSuccess:
                count = 0;
                goto done;
            case kBreak:
                count = 1;
                goto done;
            case kExitError:
                count = -1;
                goto done;
            }
            break;
        }
        ++count;
    }
done:
    LeaveLock(0);
    return count;
}

} // namespace th18
