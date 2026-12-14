#include "AnmManager.hpp"
#include "CriticalSections.hpp"

namespace th18 {

// 0x00413180
AnmId AnmLoaded::CreateWorldAt(int script, const Vec3* position, float angle, int layer, AnmVm** result)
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
    if (position == NULL) {
        Vec3 origin = {0.0f, 0.0f, 0.0f};
        vm->SetInheritedPosition(&origin);
    } else {
        vm->SetInheritedPosition(position);
    }
    vm->rotation.z = angle;
    vm->RunScript();
    vm->createMode = 0;
    AnmId id;
    id = InsertWorldVm(vm);
    LeaveLock(kAnmAllocationLock);
    return id;
}

} // namespace th18
