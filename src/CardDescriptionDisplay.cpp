#include "CardDescriptions.hpp"
#include "CardDefinition.hpp"
#include "ScoreFile.hpp"

namespace th18 {

// 0x004168A0
void __stdcall SetCardCategory(int category)
{
    CardDescriptions* descriptions = g_CardDescriptions;
    if (category != 4) {
        AnmManager* manager = g_AnmManager;
        AnmVm* vm = manager->FindVm(descriptions->category.value);
        if (vm != NULL) {
            manager->loaded[vm->anmSlot]->SetSprite(vm, category + 5);
        }
        InterruptAnm(descriptions->category.value, 2);
    } else {
        AnmVm* vm = g_AnmManager->FindVm(descriptions->category.value);
        if (vm != NULL) {
            vm->DisableHierarchy();
        }
    }
}

// 0x00416940
void CardDescriptions::UpdateCategoryVisibility(int id, int reveal)
{
    if (g_ScoreData->status.cardFlags[id] != 0 || reveal != 0) {
        if (FindCardDefinition(id).category != 4) {
            AnmVm* vm = g_AnmManager->FindVm(category.value);
            if (vm != NULL) {
                vm->EnableHierarchy();
            }
            return;
        }
    }
    AnmVm* vm = g_AnmManager->FindVm(category.value);
    if (vm != NULL) {
        vm->DisableHierarchy();
    }
}

// 0x00416540
void __stdcall UpdateCardDescription(const Vec3* position, int id, int showBody, int reveal)
{
    CardDescriptions* descriptions = g_CardDescriptions;
    Vec3 textPosition = {position->x + 0.0f, position->y + 310.0f, position->z + 0.0f};
    bool unlocked;
    AnmVm* title;
    D3DCOLOR color;
    const char* text;
    AnmManager* manager;
    if (g_ScoreData->status.cardFlags[id] != 0 || reveal != 0) {
        unlocked = true;
        manager = g_AnmManager;
        title = manager->FindVm(descriptions->textHandles[0].value);
        if (title == NULL) descriptions->textHandles[0].value = 0;
        color = 0xffffff;
        text = descriptions->cards[id].text[0];
    } else {
        unlocked = false;
        manager = g_AnmManager;
        title = descriptions->textHandles[0].Resolve();
        color = 0x808080;
        text = "\x82\xdc\x82\xbe\x8e\xe8\x82\xc9\x93\xfc\x82\xea\x82\xc4\x82\xc8\x82\xa2";
    }
    manager->DrawTextCentered(title, color, 0, 10, 0, text);
    manager = g_AnmManager;
    descriptions->textHandles[0].SetInheritedPosition(&textPosition);
    if (unlocked && showBody != 0) {
        textPosition.y += 188.0f;
        const char (*rows)[64] = descriptions->cards[id].text + 1;
        AnmId* line = descriptions->textHandles + 1;
        for (int i = 0; i < 6; ++i, ++rows, ++line) {
            AnmVm* vm = manager->FindVm(line->value);
            if (vm == NULL) line->value = 0;
            manager->DrawTextCentered(vm, 0xffffff, 0, 0, 0, *rows);
            manager = g_AnmManager;
            vm = manager->FindVm(line->value);
            if (vm != NULL) {
                vm->inheritedPosition = textPosition;
            }
            textPosition.y += 38.0f;
            vm = manager->FindVm(line->value);
            if (vm != NULL) vm->EnableHierarchy();
        }
    } else {
        for (int i = 0; i < 6; ++i) {
            AnmVm* vm = manager->FindVm(descriptions->textHandles[i + 1].value);
            if (vm != NULL) vm->DisableHierarchy();
        }
    }
}

} // namespace th18
