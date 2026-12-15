#include "PlayerOptions.hpp"

namespace th18 {

// Assigned to the card-supplied option by its activation at 0x0040B390.
int PlayerOption::UpdateCardAnchor()
{
    Player* player = g_Player;
    int focus = player->focused;
    const int anchorX = player->cardOptionAnchor.x;
    targetPosition.x = anchorX;
    const int anchorY = player->cardOptionAnchor.y;
    targetPosition.y = anchorY;
    const OptionPosition& playerPosition = player->options.playerPosition;
    if (focus == 0) {
        const int offsetX = anchorX - playerPosition.x;
        const int offsetY = anchorY - playerPosition.y;
        normalOffset.x = offsetX;
        normalOffset.y = offsetY;
    }
    const int x = playerPosition.x + normalOffset.x;
    const int y = normalOffset.y + playerPosition.y;
    targetPosition.y = y;
    targetPosition.x = x;
    lastFocus = focus;
    return 0;
}

} // namespace th18
