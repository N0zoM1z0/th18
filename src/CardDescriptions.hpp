#pragma once

#include "AnmManager.hpp"

namespace th18 {

struct CardDescription {
    char text[7][64]; // name, followed by six description lines
};

struct CardDescriptions {
    CardDescription cards[57];
    AnmId title;
    AnmId body[6];
    AnmId category;

    int Load(); // 0x004160B0
};

static_assert(sizeof(CardDescription) == 0x1C0, "Card text stride");
static_assert(offsetof(CardDescriptions, title) == 0x63C0, "Card description title");
static_assert(sizeof(CardDescriptions) == 0x63E0, "Card description extent");
extern CardDescriptions* g_CardDescriptions; // 0x004CF29C

} // namespace th18
