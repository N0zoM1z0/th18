#include "AbilityCards.hpp"
#include "PlayerOptions.hpp"
#include "GameThread.hpp"
#include "Replay.hpp"
#include "Sound.hpp"

namespace th18 {

void __stdcall SpawnNumberPopup(const Vec3* position, int value, unsigned int color); // 0x004645F0

class AbilityCardDangoInf : public AbilityCard {
public:
    int Slot00() override; // 0x0040A0B0
};

class AbilityCardPowerMaxInf : public AbilityCard {
public:
    int Slot04() override; // 0x0040D390
};

namespace {

inline void ApplyPowerCard(AbilityCard& card, int amount)
{
    const unsigned int activationPending = 2;
    if (g_GameThread && (card.flags & activationPending)) {
        int levelChanged = g_GameState.run.AddPower(amount);
        card.flags &= ~activationPending;
        if (levelChanged && g_Player) {
            g_Player->options.Rebuild(0);
            const Vec3* position = &g_Player->options.worldPosition;
            SpawnNumberPopup(position, -1, 0xFFFFFF40u);
            PlaySoundAtPosition(13, position->x);
        }
    }
}

} // namespace

int AbilityCardDangoInf::Slot00()
{
    ApplyPowerCard(*this, 50);
    return 1;
}

int AbilityCardPowerMaxInf::Slot04()
{
    ApplyPowerCard(*this, 100);
    return 0;
}

} // namespace th18
