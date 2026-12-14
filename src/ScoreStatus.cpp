#include "ScoreFile.hpp"
#include "Rng.hpp"
#include "CriticalSections.hpp"
#include <string.h>

namespace th18 {

// Only the two fields consumed by score initialization are recovered.
struct CardDefinition {
    int id;
    unsigned char unknown04[0x20 - 4];
    unsigned char initialFlag;
    unsigned char unknown21[0x34 - 0x21];
};
extern CardDefinition g_CardDefinitions[58]; // 0x004C53C4

static inline const CardDefinition& FindCardDefinition(int id)
{
    for (int i = 0; i < 58; ++i) {
        if (g_CardDefinitions[i].id == id) {
            return g_CardDefinitions[i];
        }
    }
    return g_CardDefinitions[56];
}

// 0x00463670
void ScoreStatus::Initialize()
{
    memset(this, 0, sizeof(*this));
    header.magic = 0x5453;
    header.version = 6;
    header.size = sizeof(*this);
    strcpy(name, "        ");
    for (int card = 0; card < 57; ++card) {
        cardFlags[card] = FindCardDefinition(card).initialFlag;
    }
    memset(defaultCards, 0x38, sizeof(defaultCards));
    defaultCards[0][0] = 0x2a;
    defaultCardCount[0] = 1;
    defaultCardCount[1] = 3;
    defaultCards[1][0] = 0x2a;
    defaultCards[1][1] = 0x10;
    defaultCards[1][2] = 0x18;
    defaultCardCount[2] = 5;
    defaultCards[2][0] = 0x2a;
    defaultCardCount[3] = 0;
    for (int i = 0; i < 256; ++i) {
        EnterLock(kReplayRngLock);
        ++g_ReplayRng.generationCount;
        unsigned short a = (g_ReplayRng.seed ^ 0x9630) - 0x6553;
        g_ReplayRng.seed = (unsigned short)((a >> 14) + a * 4);
        LeaveLock(kReplayRngLock);
        random[i] = g_ReplayRng.seed;
    }
}

} // namespace th18
