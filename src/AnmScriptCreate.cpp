#include "AnmManager.hpp"
#include "CriticalSections.hpp"

namespace th18 {

// 0x00405BF0
AnmId AnmLoaded::CreateScript(int script, int layer, AnmVm** result)
{
    EnterLock(kAnmAllocationLock);
    ++numCreated;
    AnmVm* vm = AllocateAnmVm();
    if (result != NULL) {
        *result = vm;
    }
    LoadPrototype(vm, script);
    vm->renderFlags.activeScript = 1;
    if (layer >= 0) {
        vm->renderMode = layer;
        if (layer < 24) {
            vm->renderFlags.coordinateMode = 1;
        }
    }

    Vec3 position = {0.0f, 0.0f, 0.0f};
    vm->inheritedPosition = position;
    vm->rotation.z = 0.0f;
    vm->RunScript();
    vm->createMode = 0;
    AnmId id;
    id = InsertWorldVm(vm);
    LeaveLock(kAnmAllocationLock);
    return id;
}

} // namespace th18
