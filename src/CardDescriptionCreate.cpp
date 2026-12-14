#include "CardDescriptions.hpp"
#include "AbilityCards.hpp"
#include "CriticalSections.hpp"

namespace th18 {

extern AnmLoaded* g_CardTextAnm; // 0x004CD61C

// 0x004162B0
int __stdcall CreateCardDescription(const Vec3* position, int showBody)
{
    CardDescriptions* descriptions = g_CardDescriptions;
    Vec3 textPosition = {0.0f, 0.0f, 0.0f};
    if (showBody != 0) {
        descriptions->textHandles[0] = g_CardTextAnm->CreateOverlayScript(3, 0);
        for (int i = 0; i < 6; ++i) {
            AnmLoaded* anm = g_CardTextAnm;
            EnterLock(kAnmAllocationLock);
            ++anm->numCreated;
            AnmVm* vm = AllocateAnmVm();
            anm->LoadPrototype(vm, i + 4);
            vm->renderFlags.activeScript = 1;
            vm->SetInheritedPosition(&textPosition);
            vm->rotation.z = 0.0f;
            vm->RunScript();
            vm->createMode = 4;
            AnmId id = InsertOverlayVm(vm);
            vm->renderFlags.freezesWithWorld = 0;
            vm->renderFlags.freezesAfterFirstRun = 0;
            LeaveLock(kAnmAllocationLock);
            descriptions->textHandles[i + 1] = id;
        }
    } else {
        descriptions->textHandles[0] = g_CardTextAnm->CreateOverlayScript(3, 0);
        AnmManager* manager = g_AnmManager;
        AnmVm* vm = manager->FindVm(descriptions->textHandles[0].value);
        if (vm == NULL) {
            descriptions->textHandles[0].value = 0;
        }
        manager->DrawTextCentered(vm, 0xffffff, 0, 10, 0,
                                  "\x89\xbd\x82\xe0\x8e\x9d\x82\xc1\x82\xc4\x82\xa2\x82\xdc\x82\xb9\x82\xf1\x81I");
        textPosition = Vec3{position->x + 0.0f, position->y + 370.0f, position->z + 0.0f};
        descriptions->textHandles[0].SetInheritedPosition(&textPosition);
    }
    textPosition = Vec3{position->x + 0.0f, position->y + 160.0f, position->z + 0.0f};
    descriptions->category = g_AbilityCardManager->menuAnm->CreateOverlayAt(5, &textPosition, 0);
    return 0;
}

} // namespace th18
