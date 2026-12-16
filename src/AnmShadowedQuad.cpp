#include "AnmManager.hpp"

namespace th18 {

__declspec(noinline) int AnmManager::DrawShadowedQuad(float x, float y, float width, float height, float angle,
                                 D3DCOLOR first, D3DCOLOR second, int anchorX, int anchorY)
{
    D3DCOLOR firstShadow = (first & 0xffffff) | ((first >> 1) & 0x7f000000);
    D3DCOLOR secondShadow = (second & 0xffffff) | ((second >> 1) & 0x7f000000);
    DrawColoredQuad(x, y, width + 1.0f, height + 1.0f, angle, firstShadow, secondShadow, anchorX, anchorY);
    DrawColoredQuad(x, y, width, height, angle, first, second, anchorX, anchorY);
    return 0;
}

} // namespace th18
