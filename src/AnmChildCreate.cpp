#include "AnmManager.hpp"
#include "CriticalSections.hpp"

namespace th18 {

AnmId AnmLoaded::CreateChild(int script, AnmVm* parent, int mode)
{
    EnterLock(kAnmAllocationLock);
    ++numCreated;
    AnmVm* vm = AllocateAnmVm();
    vm->renderFlags.activeScript = 1;
    vm->renderMode = parent->renderMode;
    Vec3 zero = {0.0f, 0.0f, 0.0f};
    vm->inheritedPosition = zero;
    LoadPrototype(vm, script);
    vm->renderFlagsRaw = (vm->renderFlagsRaw & ~0x08000000u) | (parent->renderFlagsRaw & 0x08000000u);
    vm->parent = parent;
    AnmVm* transformParent = parent->transformParent;
    vm->transformParent = transformParent ? transformParent : parent;
    vm->RunScript();
    vm->createMode = mode;

    AnmId id;
    if ((mode & 6) == 6) {
        id = InsertOverlayVmFront(vm);
    } else if (mode & 4) {
        id = InsertOverlayVm(vm);
    } else if (mode & 2) {
        id = InsertWorldVmFront(vm);
    } else {
        id = InsertWorldVm(vm);
    }

    AnmVmNode* head = &parent->childList;
    AnmVmNode* node = &vm->parentNode;
    if (head->next) {
        node->next = head->next;
        head->next->previous = node;
    }
    if (head->unknown0C) {
        head->unknown0C = node;
    }
    head->next = node;
    node->previous = head;

    LeaveLock(kAnmAllocationLock);
    return id;
}

AnmId AnmLoaded::CreateFromVm(int script, AnmVm* source, int)
{
    EnterLock(kAnmAllocationLock);
    ++numCreated;
    AnmVm* vm = AllocateAnmVm();
    LoadPrototype(vm, script);
    vm->renderMode = source->renderMode;
    vm->renderFlags.activeScript = 1;
    vm->renderFlagsRaw = (vm->renderFlagsRaw & ~0x08000000u) | (source->renderFlagsRaw & 0x08000000u);
    vm->inheritedPosition = source->inheritedPosition;
    vm->rotation.x = source->rotation.x;
    vm->rotation.y = source->rotation.y;
    vm->rotation.z = source->rotation.z;
    vm->positionOffset = source->position;
    vm->RunScript();
    vm->createMode = 0;
    AnmId id;
    id = InsertWorldVm(vm);
    LeaveLock(kAnmAllocationLock);
    return id;
}

} // namespace th18
