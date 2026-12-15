#include "PlayerOptions.hpp"
#include "PlayerOptionAngles.hpp"

namespace th18 {

int PlayerOption::UpdateOrbit()
{
    float angle = NormalizeOptionAngle(g_Player->optionOrbitRotation + orbitAngle);
    OptionPolarOffset displacement;
    displacement.Set(angle, orbitRadius);
    const OptionPosition& playerPosition = g_Player->options.playerPosition;
    targetPosition.x = playerPosition.x - (int)(displacement.x * -128.0f);
    targetPosition.y = playerPosition.y - (int)(displacement.y * -128.0f);
    return 0;
}

} // namespace th18
