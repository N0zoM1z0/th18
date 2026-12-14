#pragma once

#include "AnmManager.hpp"

namespace th18 {

struct CardDescription {
    char text[7][64]; // name, followed by six description lines
};

struct CardDescriptions {
    CardDescription cards[57];
    AnmId textHandles[7]; // title followed by six body lines
    AnmId category;

    void UpdateCategoryVisibility(int id, int reveal); // 0x00416940
    int Load(); // 0x004160B0
};

static_assert(sizeof(CardDescription) == 0x1C0, "Card text stride");
static_assert(offsetof(CardDescriptions, textHandles) == 0x63C0, "Card description title");
static_assert(sizeof(CardDescriptions) == 0x63E0, "Card description extent");
int __stdcall CreateCardDescription(const Vec3* position, int showBody); // 0x004162B0
void DeleteCardDescription(); // 0x004132B0
void HideCardDescription(); // 0x004133D0
void __stdcall ShowCardDescription(int id); // 0x00416C10
void __stdcall SetCardCategory(int category); // 0x004168A0
void __stdcall UpdateCardDescription(const Vec3* position, int id, int showBody, int reveal); // 0x00416540
extern CardDescriptions* g_CardDescriptions; // 0x004CF29C

} // namespace th18
