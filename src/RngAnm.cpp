#include "Rng.hpp"

namespace th18 {

__declspec(noinline) float Rng::NextSignedAngle()
{
    return NextSignedFloat() * 3.1415927f;
}

__declspec(noinline) float Rng::NextScaledFloat(float scale)
{
    return NextUnitFloat() * scale;
}

} // namespace th18
