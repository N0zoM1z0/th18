#pragma once

#include <stddef.h>
#include <stdint.h>

namespace th18 {

struct ScoreSectionHeader {
    unsigned short magic;
    unsigned short version;
    unsigned int checksum;
    unsigned int size;
};

#pragma pack(push, 4)
struct ScoreEntry {
    unsigned int score;
    signed char stage;
    signed char continues;
    char name[9];
    unsigned char unknown0F;
    int64_t date;
    float slowdown;
    int unknown1C;
};

// Spell record prefix; the remainder of the record is not yet mapped.
struct SpellRecord {
    unsigned char unknown000[0xB0];
    int id;
    int difficulty;
    unsigned char unknown0B8[0xDC - 0xB8];
};

struct CharacterScores {
    ScoreSectionHeader header;
    int character;
    ScoreEntry scores[6][10];
    unsigned char unknown790[0x8F0 - 0x790];
    SpellRecord spells[97];
    unsigned char unknownTail[0x130F0 - 0x8F0 - sizeof(SpellRecord) * 97];

    void Initialize(); // 0x00463350
};
#pragma pack(pop)

static_assert(sizeof(ScoreEntry) == 0x20, "Score entry size");
static_assert(offsetof(CharacterScores, scores) == 0x10, "Default score table");
static_assert(sizeof(SpellRecord) == 0xDC, "Spell record size");
static_assert(offsetof(CharacterScores, spells) + offsetof(SpellRecord, id) == 0x9A0, "Spell id offset");
static_assert(sizeof(CharacterScores) == 0x130F0, "Character score section size");

extern const signed char g_SpellDifficulty[97]; // 0x004B3F30

} // namespace th18
