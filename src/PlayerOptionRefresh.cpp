#include "PlayerOptions.hpp"

namespace th18 {

__declspec(noinline) void Player::RequestOptionRefresh(PlayerOptionController*)
{
    for (int i = 0; i < 4; ++i) {
        options.mainOptions[i].refreshRequested = 1;
    }
    for (int i = 0; i < 12; ++i) {
        options.extraOptions[i].refreshRequested = 1;
    }
}

} // namespace th18
