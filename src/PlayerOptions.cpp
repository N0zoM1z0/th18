#include "PlayerOptions.hpp"

namespace th18 {

// 0x00416CD0
void Player::ActivateOptionAnimations()
{
    optionFlags |= 2u;
    for (int i = 0; i < 4; ++i) {
        InterruptAnm(options.mainOptions[i].animation.value, 3);
        InterruptAnm(options.mainOptions[i].secondaryAnimation.value, 3);
    }
    for (int i = 0; i < 12; ++i) {
        InterruptAnm(options.extraOptions[i].animation.value, 3);
        InterruptAnm(options.extraOptions[i].secondaryAnimation.value, 3);
    }
    optionState = 0;
}

// 0x00416D50
void Player::ResetOptionAnimations()
{
    optionFlags &= ~2u;
    for (int i = 0; i < 4; ++i) {
        InterruptAnm(options.mainOptions[i].animation.value, 2);
        InterruptAnm(options.mainOptions[i].secondaryAnimation.value, 2);
    }
    for (int i = 0; i < 12; ++i) {
        InterruptAnm(options.extraOptions[i].animation.value, 2);
        InterruptAnm(options.extraOptions[i].secondaryAnimation.value, 2);
    }
    optionState = 0;
}

} // namespace th18
