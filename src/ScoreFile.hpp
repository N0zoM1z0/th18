#pragma once

#include <stddef.h>
#include <stdint.h>

namespace th18 {

struct ScoreSectionHeader {
    unsigned short magic;
    unsigned short version;
    unsigned int checksum;
    unsigned int size;

    unsigned int ComputeChecksum(int sectionSize); // 0x00463250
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
    unsigned char unknown5C4C[0x64C8 - 0x8F0 - sizeof(SpellRecord) * 97];
    int64_t playCentiseconds; // +0x64C8
    unsigned char unknown64D0[0x12EF0 - 0x64D0];
    struct StageScore { unsigned int score, unknown; };
    StageScore stageScores[64]; // +0x12EF0

    int InsertCurrentScore(); // 0x00457870
    void Initialize(); // 0x00463350
};
struct ScoreStatus {
    ScoreSectionHeader header;
    char name[9];
    unsigned char unknown015[0x26 - 0x15];
    unsigned char musicSeen[0x48 - 0x26]; // +0x26, observed prefix
    int64_t playCentiseconds; // +0x48
    unsigned char unknown050[0xD0 - 0x50];
    unsigned char cardFlags[57]; // +0xD0
    unsigned char unknown109[0x150 - 0x109];
    unsigned char defaultCards[4][16]; // +0x150
    unsigned char unknown190[0x1C0 - 0x190];
    int defaultCardCount[4]; // +0x1C0
    unsigned short random[256]; // +0x1D0

    void Initialize(); // 0x00463670
};
#pragma pack(pop)

static_assert(sizeof(ScoreStatus) == 0x3D0, "Score status size");
static_assert(offsetof(ScoreStatus, cardFlags) == 0xD0, "Card state table");
static_assert(offsetof(ScoreStatus, random) == 0x1D0, "Score filler offset");

static_assert(sizeof(ScoreEntry) == 0x20, "Score entry size");
static_assert(offsetof(CharacterScores, scores) == 0x10, "Default score table");
static_assert(sizeof(SpellRecord) == 0xDC, "Spell record size");
static_assert(offsetof(CharacterScores, spells) + offsetof(SpellRecord, id) == 0x9A0, "Spell id offset");
static_assert(sizeof(CharacterScores) == 0x130F0, "Character score section size");

// Shared score-file storage. The status section lies after the character records.
struct ScoreData {
    unsigned char unknown000[8];
    CharacterScores characters[5];
    ScoreStatus status;
    unsigned char backupHeader[8]; // +0x5F888, second score image prefix
    CharacterScores backupCharacters[5];
    ScoreStatus backupStatus;
};
static_assert(offsetof(ScoreData, characters) + offsetof(CharacterScores, playCentiseconds) == 0x64D0, "Character play time");
static_assert(offsetof(ScoreData, status) + offsetof(ScoreStatus, musicSeen) == 0x5F4DE, "Music flags");
static_assert(offsetof(ScoreData, status) + offsetof(ScoreStatus, playCentiseconds) == 0x5F500, "Total play time");
static_assert(offsetof(ScoreData, status) + offsetof(ScoreStatus, cardFlags) == 0x5F588, "Unlock table");
static_assert(offsetof(ScoreData, backupCharacters) == 0x5F890, "Backup character records");
static_assert(offsetof(ScoreData, backupStatus) == 0xBED40, "Backup score status");

int SaveCardHistory(); // 0x00413510
extern ScoreData* g_ScoreData; // 0x004CF41C

extern const signed char g_SpellDifficulty[97]; // 0x004B3F30

} // namespace th18
