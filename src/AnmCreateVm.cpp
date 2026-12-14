#include "AnmManager.hpp"
#include "CriticalSections.hpp"

namespace th18 {

AnmId AnmLoaded::CreateVm(int script, const Vec3* position, float angle,
                          int layer, int mode, AnmVm** result)
{
    EnterLock(kAnmAllocationLock);
    ++numCreated;
    AnmVm* vm = AllocateAnmVm();
    if (result) *result = vm;
    LoadPrototype(vm, script);
    vm->renderFlags.activeScript = 1;
    if (layer >= 0) {
        vm->renderMode = layer;
        if (layer < 24) vm->renderFlags.coordinateMode = 1;
    }

    if (!position && !(mode & 8)) {
        Vec3 zero = {0.0f, 0.0f, 0.0f};
        vm->inheritedPosition = zero;
    } else if (position) {
        if (mode & 1) {
            vm->inheritedPosition.x = position->x + 320.0f;
            vm->inheritedPosition.y = position->y + 16.0f;
            vm->inheritedPosition.z = position->z;
        } else {
            vm->inheritedPosition = *position;
        }
    }
    vm->rotation.z = angle;
    vm->RunScript();
    vm->createMode = mode;

    AnmId id;
    if ((mode & 6) == 6) {
        id = InsertOverlayVmFront(vm);
        vm->renderFlagsRaw &= ~0x30000u;
    } else if (mode & 4) {
        id = InsertOverlayVm(vm);
        vm->renderFlagsRaw &= ~0x30000u;
    } else if (mode & 2) {
        id = InsertWorldVmFront(vm);
    } else {
        id = InsertWorldVm(vm);
    }
    LeaveLock(kAnmAllocationLock);
    return id;
}

} // namespace th18
