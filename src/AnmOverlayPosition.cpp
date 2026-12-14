#include "AnmManager.hpp"
#include "CriticalSections.hpp"

namespace th18 {

// 0x00409670
AnmId AnmLoaded::CreateOverlayAt(int script, const Vec3* position, int)
{
    EnterLock(kAnmAllocationLock);
    ++numCreated;
    AnmVm* vm = AllocateAnmVm();
    LoadPrototype(vm, script);
    vm->renderFlags.activeScript = 1;
    if (position == NULL) {
        Vec3 origin = {0.0f, 0.0f, 0.0f};
        vm->SetInheritedPosition(&origin);
    } else {
        vm->SetInheritedPosition(position);
    }
    vm->rotation.z = 0.0f;
    vm->RunScript();
    vm->createMode = 4;
    AnmId id;
    id = InsertOverlayVm(vm);
    vm->renderFlags.freezesWithWorld = 0;
    vm->renderFlags.freezesAfterFirstRun = 0;
    LeaveLock(kAnmAllocationLock);
    return id;
}

// 0x00409590
AnmId AnmLoaded::CreateOverlayFrontAt(int script, const Vec3* position, int)
{
    EnterLock(kAnmAllocationLock);
    ++numCreated;
    AnmVm* vm = AllocateAnmVm();
    LoadPrototype(vm, script);
    vm->renderFlags.activeScript = 1;
    if (position == NULL) {
        Vec3 origin = {0.0f, 0.0f, 0.0f};
        vm->SetInheritedPosition(&origin);
    } else {
        vm->SetInheritedPosition(position);
    }
    vm->rotation.z = 0.0f;
    vm->RunScript();
    vm->createMode = 6;
    AnmId id;
    id = InsertOverlayVmFront(vm);
    vm->renderFlags.freezesWithWorld = 0;
    vm->renderFlags.freezesAfterFirstRun = 0;
    LeaveLock(kAnmAllocationLock);
    return id;
}

} // namespace th18
