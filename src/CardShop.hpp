#pragma once

#include "AnmManager.hpp"
#include "UpdateRegistry.hpp"

namespace th18 {

struct CardShop {
    unsigned int flags;
    UpdateFunction* tick;
    UpdateFunction* draw;
    unsigned char unknown00C[0x228 - 0xC];
    AnmId panel;
    AnmId cardIcons[256];
    unsigned char unknown62C[0xE3C - 0x62C];

    ~CardShop();
    void Finish(); // 0x00417880
    CardShop* Destroy(int unused); // 0x004176E0
};
static_assert(sizeof(CardShop) == 0xE3C, "Shop extent");
extern CardShop* g_CardShop; // 0x004CF2A4

} // namespace th18
