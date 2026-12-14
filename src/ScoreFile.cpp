#include "ScoreFile.hpp"
#include <string.h>

namespace th18 {

// 0x00463350
void CharacterScores::Initialize()
{
    memset(this, 0, sizeof(*this));
    header.magic = 0x5243;
    header.version = 3;
    header.size = sizeof(*this);
    for (int difficulty = 0; difficulty < 6; ++difficulty) {
        for (int rank = 0; rank < 10; ++rank) {
            scores[difficulty][rank].score = 100000 - rank * 10000;
            scores[difficulty][rank].stage = 1;
            strcpy(scores[difficulty][rank].name, "--------");
            scores[difficulty][rank].date = 0;
            scores[difficulty][rank].continues = 0;
            scores[difficulty][rank].slowdown = 0.0f;
        }
    }
    for (int i = 0; i < 97; ++i) {
        SpellRecord* spell = &spells[i];
        spell->id = i;
        spell->difficulty = g_SpellDifficulty[i];
    }
}

// 0x00463250: the checksum excludes the tag, version and checksum itself.
unsigned int ScoreSectionHeader::ComputeChecksum(int sectionSize)
{
    unsigned int checksum = 0;
    const unsigned char* bytes = reinterpret_cast<const unsigned char*>(this) + 8;
    for (int i = 0; i < sectionSize - 8; ++i) {
        checksum += bytes[i];
    }
    return checksum;
}

} // namespace th18
