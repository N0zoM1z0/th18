#include "AnmManager.hpp"
#include "CriticalSections.hpp"

namespace th18 {

int AnmManager::TickWorld()
{
    EnterLock(kAnmAllocationLock);
    AnmVmNode releaseList;
    releaseList.Init(NULL);
    for (int i = 0; i < 37; ++i) {
        worldScratch[i].unknown5B4 = NULL;
    }
    for (AnmVmNode* node = dynamicList; node != NULL;) {
        AnmVmNode* next = node->next;
        AnmVm* vm = node->vm;
        unsigned int state = vm->renderFlagsRaw & 0x180;
        vm->unknown5B8 = NULL;
        vm->unknown5B4 = NULL;
        if (state == 0x80 || (state == 0 && vm->RunScript() != 0)) {
            QueueVmRelease(vm, &releaseList);
        }
        node = next;
    }
    for (AnmVmNode* node = releaseList.next; node != NULL;) {
        AnmVmNode* next = node->next;
        ReleaseVm(node->vm);
        node = next;
    }
    LeaveLock(kAnmAllocationLock);
    return 1;
}

int AnmManager::TickOverlay()
{
    EnterLock(kAnmAllocationLock);
    for (int i = 0; i < 9; ++i) {
        overlayScratch[i].unknown5B4 = NULL;
    }
    drawnVmCount = 0;
    AnmVmNode releaseList;
    releaseList.Init(NULL);
    for (AnmVmNode* node = secondaryDynamicList; node != NULL;) {
        AnmVmNode* next = node->next;
        AnmVm* vm = node->vm;
        unsigned int state = vm->renderFlagsRaw & 0x180;
        vm->unknown5B8 = NULL;
        vm->unknown5B4 = NULL;
        if (state == 0x80 || (state == 0 && vm->RunScript() != 0)) {
            QueueVmRelease(vm, &releaseList);
        }
        node = next;
    }
    for (AnmVmNode* node = releaseList.next; node != NULL;) {
        AnmVmNode* next = node->next;
        ReleaseVm(node->vm);
        node = next;
    }
    LeaveLock(kAnmAllocationLock);
    return 1;
}

int AnmManager::DrawLayer(int layer)
{
    EnterLock(kAnmAllocationLock);
    for (AnmVmNode* node = dynamicList; node != NULL;) {
        AnmVm* vm = node->vm;
        AnmVmNode* next = node->next;
        if (!(vm->renderFlagsRaw & 0x180)) {
            int drawLayer = vm->renderMode;
            if (drawLayer >= 37 && drawLayer <= 45) drawLayer -= 13;
            if (drawLayer == layer) {
                DrawVm(vm);
                ++drawnVmCount;
            }
        }
        node = next;
    }
    for (AnmVmNode* node = secondaryDynamicList; node != NULL;) {
        AnmVm* vm = node->vm;
        AnmVmNode* next = node->next;
        if (!(vm->renderFlagsRaw & 0x180)) {
            int drawLayer = vm->renderMode;
            if (drawLayer >= 24 && drawLayer <= 32) drawLayer += 13;
            else if (drawLayer < 37 || drawLayer > 45) drawLayer = 39;
            if (drawLayer == layer) {
                DrawVm(vm);
                ++drawnVmCount;
            }
        }
        node = next;
    }
    LeaveLock(kAnmAllocationLock);
    return 1;
}

} // namespace th18
