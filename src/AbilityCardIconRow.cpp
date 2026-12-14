#include "AbilityCards.hpp"
#include "CriticalSections.hpp"

namespace th18 {

// 0x00408DE0
void AbilityCardManager::CreateIconRow(const Vec3* origin, int count, int category, int interruptMode)
{
    Vec3 position = *origin;
    AbilityCardNode* node = cards.next;
    float spacing = 80.0f;
    if (count == 0) {
        return;
    }
    float width = (float)(count - 1) * spacing;
    if (width > 304.0f) {
        spacing = 304.0f / (float)(count - 1);
        width = 304.0f;
    }
    position.x += width * 0.5f;

    AbilityCard** active = activeCards;
    AnmId* icon = cardIcons;
    for (; node != NULL; node = node->next, ++icon) {
        AbilityCard* card = node->card;
        CardIconData* data = card->icon;
        unsigned int flags = card->flags;
        if (category == 0) {
            if (!(flags & 8)) continue;
        } else if (category == 1) {
            if (!(flags & 0x40)) continue;
        } else {
            if ((flags & 0x48) || data->showPassiveIcon == 0) continue;
        }

        AnmLoaded* anm = cardAnm;
        EnterLock(kAnmAllocationLock);
        ++anm->numCreated;
        AnmVm* vm = AllocateAnmVm();
        anm->LoadPrototype(vm, 5);
        vm->renderFlags.activeScript = 1;
        vm->SetInheritedPosition(&position);
        vm->rotation.z = 0.0f;
        vm->RunScript();
        vm->createMode = 4;
        AnmId id = InsertOverlayVm(vm);
        vm->renderFlags.freezesWithWorld = 0;
        vm->renderFlags.freezesAfterFirstRun = 0;
        LeaveLock(kAnmAllocationLock);
        *icon = id;

        AnmManager* manager = g_AnmManager;
        vm = manager->FindVm(icon->value);
        if (vm == NULL) {
            icon->value = 0;
            vm = &manager->fallbackVm;
        }
        vm->RunScript();

        int sprite = data->sprite;
        vm = icon->FindChild(6, 0);
        manager = g_AnmManager;
        AnmLoaded* file = manager->loaded[vm->anmSlot];
        if (file != NULL) {
            file->SetSprite(vm, sprite);
        }
        sprite = data->sprite;
        vm = icon->FindChild(7, 0);
        file = manager->loaded[vm->anmSlot];
        if (file != NULL) {
            file->SetSprite(vm, sprite);
        }
        card->AttachIcon(icon->value);
        if (interruptMode == 0) {
            InterruptAnm(icon->value, 4);
        }
        if (category == 0) {
            activeIcons[active - activeCards] = *icon;
            *active++ = card;
        }
        position.x -= spacing;
    }
}

} // namespace th18
