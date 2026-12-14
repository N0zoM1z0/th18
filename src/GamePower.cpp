#include "GameRunState.hpp"

namespace th18 {

// 0x00457480
int GameRunState::SpendPower(int amount)
{
    if (power <= powerPerLevel) {
        return 0;
    }
    power -= amount;
    if (power < powerPerLevel) {
        power = powerPerLevel;
    }
    return (power + amount) / powerPerLevel != power / powerPerLevel;
}

} // namespace th18
