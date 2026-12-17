#pragma once

#include "AnmManager.hpp"

namespace th18 {

struct AsciiTextEntry {
    char text[256];
    Vec3 position;
    D3DCOLOR color;
    int style19230;
    int style19234;
    int unknown118;
    int style19238;
    int font;
    int style19240;
    int style19248;
    int style1924C;
    int horizontalAlignment;
    int verticalAlignment;
};

struct AsciiManager {
    unsigned char unknown00000[0xC24];
    AsciiTextEntry textQueue[320];
    int textCount; // +0x19224
    D3DCOLOR color; // +0x19228
    D3DCOLOR shadow;
    int style19230;
    int style19234;
    int style19238;
    int unknown1923C;
    int style19240;
    int font; // +0x19244
    int style19248;
    int style1924C;
    int horizontalAlignment; // +0x19250
    int verticalAlignment;
    unsigned char unknown19258[8];
    AnmLoaded* asciiAnm;
    void QueueText(const Vec3* position, const char* text); // 0x00419B90
    void DrawText(const Vec3* position, const char* format, ...); // 0x00419CB0
};

static_assert(sizeof(AsciiTextEntry) == 0x138, "ASCII queue stride");
static_assert(offsetof(AsciiManager, textCount) == 0x19224, "ASCII text count");
static_assert(offsetof(AsciiManager, font) == 0x19244, "ASCII font");
static_assert(offsetof(AsciiManager, asciiAnm) == 0x19260, "ASCII animation");
extern AsciiManager* g_AsciiManager; // 0x004CF2AC

struct GuiDialogue;

struct Gui {
    unsigned char unknown000[0x4C];
    AnmVm* lifeIcons[7]; // +0x4C
    AnmVm* bombIcons[7]; // +0x68
    AnmVm* pauseHiddenVm1; // +0x84
    AnmVm* pauseHiddenVm2; // +0x88
    unsigned char unknown08C[4];
    AnmId bonusDigits[10]; // +0x90, eight digits and two commas
    AnmId spellNotice; // +0xB8
    AnmId notice; // +0xBC
    unsigned char unknown0C0[8];
    AnmId bossMarker; // +0xC8
    unsigned char unknown0CC[0x110 - 0xCC];
    AnmId spellBonusBackdrop; // +0x110
    AnmId secondaryOverlay; // +0x114
    unsigned char unknown118[0x134 - 0x118];
    int spellBonusShown; // +0x134
    unsigned char unknown138[0x158 - 0x138];
    unsigned int displayedScore; // +0x158
    unsigned char unknown15C[4];
    AnmLoaded* stageLogoAnm; // +0x160
    unsigned char unknown164[0x1B0 - 0x164];
    GuiDialogue* dialogue; // +0x1B0
    unsigned char unknown1B4[0x2C0 - 0x1B4];
    AnmLoaded* frontAnm; // +0x2C0

    void UpdateBombs(int bombs, int fragments, unsigned int capacity); // 0x004420E0
    void ShowBossMarker(); // 0x004422C0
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
void ShowStageLogo(); // 0x00441ED0
void HideGuiOverlay(); // 0x00442330
void ShowGuiOverlay(); // 0x00442370

} // namespace th18
