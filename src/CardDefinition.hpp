#pragma once

#include <stddef.h>

namespace th18 {

// The table is made of 58 records, beginning four bytes before the id
// address used by the compiler's search loop.
struct CardDefinition {
    const char* name;
    int id;
    unsigned char unknown008[0x24 - 8];
    unsigned char initialFlag;
    unsigned char unknown025[0x2C - 0x25];
    int trophySprite;
    unsigned char unknown030[4];
};

static_assert(sizeof(CardDefinition) == 0x34, "Card definition extent");
static_assert(offsetof(CardDefinition, id) == 4, "Card id offset");
static_assert(offsetof(CardDefinition, initialFlag) == 0x24, "Default unlock flag");
static_assert(offsetof(CardDefinition, trophySprite) == 0x2C, "Trophy sprite");

extern CardDefinition g_CardDefinitions[58]; // 0x004C53C0

inline const CardDefinition& FindCardDefinition(int id)
{
    for (int i = 0; i < 58; ++i) {
        if (g_CardDefinitions[i].id == id) {
            return g_CardDefinitions[i];
        }
    }
    return g_CardDefinitions[56];
}

const CardDefinition* __fastcall LookupCardDefinition(int id); // 0x00407D70

} // namespace th18
