#pragma once

#include "AnmManager.hpp"
#include "UpdateRegistry.hpp"
#include "MenuCursor.hpp"
#include "CardDefinition.hpp"

namespace th18 {

struct CardShop {
    unsigned int flags;
    UpdateFunction* tick;
    UpdateFunction* draw;
    MenuCursor commandCursor; // +0x00C
    MenuCursor offerCursor; // +0x0E4
    FrameTimer stateTime; // +0x1BC
    Vec3 position; // +0x1D0
    Vec3 descriptionPosition; // +0x1DC
    unsigned char unknown1E8[0xC];
    FrameTimer animationTime; // +0x1F4
    FrameTimer inputTime; // +0x208
    unsigned char unknown21C[0xC];
    AnmId panel;
    AnmId cardIcons[256];
    AnmId lockedIcons[256]; // +0x62C
    int offerCount; // +0xA2C
    const CardDefinition* offers[256]; // +0xA30
    int purchasedCard; // +0xE30
    int ownsCardZero; // +0xE34
    int state; // +0xE38

    int Tick(); // 0x00417CC0
    int Draw(); // 0x00418990
    int Init(const Vec3* position); // 0x004171B0
    void SetState(int state); // 0x00416C80
    ~CardShop();
    void Finish(); // 0x00417880
    CardShop* Destroy(int unused); // 0x004176E0
};
static_assert(sizeof(CardShop) == 0xE3C, "Shop extent");
static_assert(offsetof(CardShop, commandCursor) == 0xC, "Shop command cursor");
static_assert(offsetof(CardShop, offerCursor) == 0xE4, "Shop offer cursor");
static_assert(offsetof(CardShop, stateTime) == 0x1BC, "Shop state time");
static_assert(offsetof(CardShop, panel) == 0x228, "Shop panel");
static_assert(offsetof(CardShop, offerCount) == 0xA2C, "Shop offer count");
static_assert(offsetof(CardShop, state) == 0xE38, "Shop state");
int __fastcall CardShopTick(void* argument); // 0x00418C20
int __fastcall CardShopDraw(void* argument); // 0x00418C30
AnmId __stdcall CreateShopOfferIcon(const Vec3* position, int script, const CardDefinition* card); // 0x004091A0
extern CardShop* g_CardShop; // 0x004CF2A4

} // namespace th18
