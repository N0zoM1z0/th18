#include "Vector.hpp"

namespace th18 {

// RunScript calls this helper for each of the four corners in both UV paths.
__declspec(noinline) void __fastcall NormalizeTexturePoint(Vec2* destination, const Vec3* pixel)
{
    destination->x = pixel->x / 640.0f;
    destination->y = pixel->y / 480.0f;
    if (destination->x < 0.0f) {
        destination->x = 0.0f;
    }
    if (destination->y < 0.0f) {
        destination->y = 0.0f;
    }
}

} // namespace th18
