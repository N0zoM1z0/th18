#include "AnmManager.hpp"
#include "CriticalSections.hpp"

namespace th18 {

// 0x00416A10
AnmId AnmLoaded::CreateOverlayScript(int script, int)
{
    EnterLock(kAnmAllocationLock);
    ++numCreated;
    AnmVm* vm = AllocateAnmVm();
    LoadPrototype(vm, script);
    vm->renderFlags.activeScript = 1;
    Vec3 position = {0.0f, 0.0f, 0.0f};
    vm->inheritedPosition = position;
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

} // namespace th18
