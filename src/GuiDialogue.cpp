#include "GuiDialogue.hpp"

namespace th18 {

static inline void HideVm(AnmManager* manager, AnmId id)
{
    AnmVm* vm = manager->FindVm(id.value);
    if (vm != NULL) {
        vm->DisableHierarchy();
    }
}

static inline void ShowVm(AnmManager* manager, AnmId id)
{
    AnmVm* vm = manager->FindVm(id.value);
    if (vm != NULL) {
        vm->EnableHierarchy();
    }
}

// 0x004412B0
void GuiDialogue::Hide()
{
    AnmManager* manager = g_AnmManager;
    for (int i = 0; i < 4; ++i) {
        HideVm(manager, playerFaces[i]);
        HideVm(manager, enemyFaces[i]);
    }
    HideVm(manager, speakerIndicator);
    HideVm(manager, textLine1);
    HideVm(manager, textLine2);
    HideVm(manager, furigana1);
    HideVm(manager, furigana2);
    HideVm(manager, intro);
    HideVm(manager, auxiliaryText);
    HideVm(manager, textbox);
}

// 0x004414C0
void GuiDialogue::Show()
{
    AnmManager* manager = g_AnmManager;
    for (int i = 0; i < 4; ++i) {
        ShowVm(manager, playerFaces[i]);
        ShowVm(manager, enemyFaces[i]);
    }
    ShowVm(manager, speakerIndicator);
    ShowVm(manager, textLine1);
    ShowVm(manager, textLine2);
    ShowVm(manager, furigana1);
    ShowVm(manager, furigana2);
    ShowVm(manager, intro);
    ShowVm(manager, auxiliaryText);
    ShowVm(manager, textbox);
}

} // namespace th18
