#pragma once

#include "AnmManager.hpp"

namespace th18 {

struct AsciiManager {
    unsigned char unknown00000[0x19260];
    AnmLoaded* asciiAnm;
};
extern AsciiManager* g_AsciiManager; // 0x004CF2AC

struct Gui {
    unsigned char unknown000[0x4C];
    AnmVm* lifeIcons[7]; // +0x4C
    unsigned char unknown068[0x90 - 0x68];
    AnmId bonusDigits[10]; // +0x90, eight digits and two commas
    AnmId spellNotice; // +0xB8
    AnmId notice; // +0xBC
    unsigned char unknown0C0[0x110 - 0xC0];
    AnmId spellBonusBackdrop; // +0x110
    AnmId secondaryOverlay; // +0x114
    unsigned char unknown118[0x134 - 0x118];
    int spellBonusShown; // +0x134
    unsigned char unknown138[0x2C0 - 0x138];
    AnmLoaded* frontAnm; // +0x2C0

    void UpdateLives(int lives, int fragments, unsigned int capacity); // 0x00441F10
};

static_assert(offsetof(Gui, lifeIcons) == 0x4C, "GUI life icons");
static_assert(offsetof(Gui, spellNotice) == 0xB8, "GUI spell notice");
static_assert(offsetof(Gui, frontAnm) == 0x2C0, "GUI front ANM");

extern Gui* g_Gui; // 0x004CF2E0

enum GuiNotice {
    kSpellBonus = 0, kBonusFailed = 1, kFullPower = 2,
    kHiScore = 3, kExtend = 4, kNoticeUnused = 5, kNotice6 = 6
};

void __stdcall ShowGuiNotice(int kind, int bonus); // 0x00441A50
void HideGuiOverlay(); // 0x00442330
void ShowGuiOverlay(); // 0x00442370

} // namespace th18
