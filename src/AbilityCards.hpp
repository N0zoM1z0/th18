#pragma once

#include "AnmManager.hpp"

namespace th18 {

struct AbilityCard;
struct AbilityCardNode {
    AbilityCard* card;
    AbilityCardNode* next;
    AbilityCardNode* previous;
    AbilityCardNode* alternate;
};

struct CardIconData {
    unsigned char unknown000[0x28];
    int showPassiveIcon;
    unsigned char unknown02C[4];
    int sprite;
};

// Only the observed portion of the original virtual interface is mapped.
struct AbilityCard {
    virtual int Slot00();
    virtual int Slot04();
    virtual int Slot08();
    virtual int Slot0C();
    virtual int Slot10();
    virtual int Slot14();
    virtual int Slot18();
    virtual int Slot1C();
    virtual unsigned int Refresh(); // +0x20
    virtual int Slot24();
    virtual int Slot28();
    virtual int Slot2C();
    virtual int Slot30();
    virtual int Slot34();
    virtual int LoadState(int state); // +0x38
    virtual int SaveState(); // +0x3C
    virtual int IsReady(); // +0x40
    virtual void AttachIcon(unsigned int id); // +0x44
    virtual int Slot48();
    virtual void ResetForStage(); // +0x4C
    virtual void Destroy(int releaseStorage); // +0x50

    int id;
    unsigned char unknown008[4];
    AbilityCardNode link; // +0x0C
    unsigned char unknown01C[0x38 - 0x1C];
    int cooldownState;
    float cooldown;
    unsigned char unknown040[8];
    int cooldownDuration;

    CardIconData* icon;
    unsigned int flags; // +0x50, bit 3 = selectable
};

struct AbilityCardManager {
    unsigned char unknown000[0x10];
    AnmLoaded* cardAnm; // +0x10
    AnmLoaded* menuAnm; // +0x14
    AbilityCardNode cards;
    int cardCount;
    int activeCount;
    int equipmentCount;
    int passiveCount;
    AbilityCard* selected;
    AnmId selectedIcon;
    int iconPosition;
    FrameTimer selectionTime;
    AnmId cardIcons[256]; // +0x58
    AnmId activeIcons[256]; // +0x458
    AbilityCard* activeCards[256]; // +0x858
    float displayScale; // +0xC58
    int defaultSet; // +0xC5C
    int initialized; // +0xC60
    unsigned char unknownC64[0x20];
    int cardCounts[56]; // +0xC84

    void UpdateGauge(AnmId root, int fillScript, int overlayScript, AbilityCard* card, int move); // 0x00408890

    void RebuildIcons(int interruptMode); // 0x00408D00
    void CreateIconRow(const Vec3* origin, int count, int category, int interruptMode); // 0x00408DE0
    void Clear(int restoreDefaults); // 0x00407DA0
    AbilityCard* AddCard(int id, int mode); // 0x00411460
    int Select(int id); // 0x00408B00
    void RefreshSelectedIcon(); // 0x00408C30
};

extern AbilityCardManager* g_AbilityCardManager; // 0x004CF298

void HideCardIcons(); // 0x004094C0
void ResetAbilityCardsForStage(); // 0x004080E0
unsigned int RefreshAbilityCards(); // 0x00408AD0
int __stdcall SaveAbilityCardStates(int* states); // 0x00408BA0
int __stdcall SaveAbilityCardIds(int* ids, int unused); // 0x00418C70

static_assert(offsetof(AbilityCard, id) == 4, "Card id");
static_assert(offsetof(AbilityCard, link) == 0x0C, "Card link");
static_assert(offsetof(AbilityCard, icon) == 0x4C, "Card icon data");
static_assert(offsetof(AbilityCardManager, cards) == 0x18, "Card list");
static_assert(offsetof(AbilityCardManager, selected) == 0x38, "Selected card");

} // namespace th18
