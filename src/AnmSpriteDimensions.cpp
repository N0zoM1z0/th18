#include "AnmVm.hpp"

namespace th18 {

float AnmVm::GetScaledSpriteWidth() const
{
    return spriteSize.x * scale.x;
}

float AnmVm::GetScaledSpriteHeight() const
{
    return spriteSize.y * scale.y;
}

} // namespace th18
