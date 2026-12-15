#include "PlayerOptions.hpp"

namespace th18 {

// Shared by the bomb transition from normal input and the card-triggered path.
void Player::EnterBombPhase()
{
    FrameTimer& timer = options.phaseTimer;
    if (!(timer.flags & 1)) {
        timer.speedIndex = 0;
        timer.flags |= 1;
    }
    timer.current = 60;
    timer.fraction = 60.0f;
    timer.previous = 59;
    actionPhase = 1;
}

} // namespace th18
