#include "UpdateRegistry.hpp"

namespace th18 {

// 0x004015A0
void UpdateRegistry::Unregister(UpdateFunction* function)
{
    if (function == NULL) {
        return;
    }
    UpdateNode* node;
    for (node = &tickHead.node; node != NULL; node = node->next) {
        if (node->entry == function) goto found;
    }
    for (node = &drawHead.node; node != NULL; node = node->next) {
        if (node->entry == function) goto found;
    }
    return;

found:
    if (iterNext == node) {
        iterNext = node->next;
    }
    if (node->previous == NULL) {
        return;
    }
    if (node->next != NULL) {
        node->next->previous = node->previous;
    }
    if (node->previous != NULL) {
        node->previous->next = node->next;
    }
    node->next = NULL;
    node->previous = NULL;
    function->function = NULL;
    if (function->flags & kHeapAllocated) {
        delete function;
    }
}

} // namespace th18
