#include "Gui.hpp"

namespace th18 {

static inline void DeleteAndClear(AnmId& id)
{
    DeleteAnm(id.value);
    id.value = 0;
}

// 0x00441A50
void __stdcall ShowGuiNotice(int kind, int bonus)
{
    Gui* gui = g_Gui;
    switch (kind) {
    case kSpellBonus: {
        DeleteAndClear(gui->spellNotice);
        gui->spellNotice = gui->frontAnm->CreateScript(0x31, -1, NULL);

        int divisor = 10000000;
        int rest = bonus;
        int shown = 0;
        for (int i = 0; i < 8; ++i) {
            DeleteAndClear(gui->bonusDigits[i]);
            gui->bonusDigits[i] = g_AsciiManager->asciiAnm->CreateScript(i + 4, -1, NULL);
            AnmManager* manager = g_AnmManager;
            int digit = rest / divisor;
            rest %= divisor;
            if (digit != 0) shown = 1;
            AnmVm* vm = manager->FindVm(gui->bonusDigits[i].value);
            if (vm != NULL) {
                manager->loaded[vm->anmSlot]->SetSprite(vm, digit + 0xEF);
            }
            vm = manager->FindVm(gui->bonusDigits[i].value);
            if (!shown) {
                if (vm != NULL) vm->DisableHierarchy();
            } else {
                if (vm != NULL) vm->EnableHierarchy();
            }
            divisor /= 10;
        }
        DeleteAndClear(gui->bonusDigits[8]);
        if (bonus >= 1000000) {
            gui->bonusDigits[8] = g_AsciiManager->asciiAnm->CreateScript(12, -1, NULL);
            AnmManager* manager = g_AnmManager;
            AnmVm* vm = manager->FindVm(gui->bonusDigits[8].value);
            if (vm != NULL) {
                manager->loaded[vm->anmSlot]->SetSprite(vm, 0xFD);
            }
        }
        DeleteAndClear(gui->bonusDigits[9]);
        if (bonus >= 1000) {
            gui->bonusDigits[9] = g_AsciiManager->asciiAnm->CreateScript(13, -1, NULL);
            AnmManager* manager = g_AnmManager;
            AnmVm* vm = manager->FindVm(gui->bonusDigits[9].value);
            if (vm != NULL) {
                manager->loaded[vm->anmSlot]->SetSprite(vm, 0xFD);
            }
        }
        gui->spellBonusShown = 1;
        gui->spellBonusBackdrop = gui->frontAnm->CreateScript(0x54, -1, NULL);
        break;
    }
    case kBonusFailed:
        DeleteAndClear(gui->spellNotice);
        gui->spellNotice = gui->frontAnm->CreateScript(0x32, -1, NULL);
        gui->spellBonusShown = 1;
        gui->spellBonusBackdrop = gui->frontAnm->CreateScript(0x54, -1, NULL);
        break;
    case kFullPower:
        DeleteAndClear(gui->notice);
        gui->notice = gui->frontAnm->CreateScript(0x33, -1, NULL);
        break;
    case kHiScore:
        DeleteAndClear(gui->notice);
        gui->notice = gui->frontAnm->CreateScript(0x34, -1, NULL);
        break;
    case kExtend:
        DeleteAndClear(gui->notice);
        gui->notice = gui->frontAnm->CreateScript(0x35, -1, NULL);
        break;
    case kNotice6:
        DeleteAndClear(gui->spellNotice);
        gui->spellNotice = gui->frontAnm->CreateScript(0x36, -1, NULL);
        break;
    default:
        break;
    }
}

// 0x00442330
void HideGuiOverlay()
{
    AnmVm* vm = g_AnmManager->FindVm(g_Gui->secondaryOverlay.value);
    if (vm != NULL) {
        vm->DisableHierarchy();
    }
}

// 0x00442370
void ShowGuiOverlay()
{
    AnmVm* vm = g_AnmManager->FindVm(g_Gui->secondaryOverlay.value);
    if (vm != NULL) {
        vm->EnableHierarchy();
    }
}

} // namespace th18
