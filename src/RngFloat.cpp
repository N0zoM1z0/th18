#include "Rng.hpp"
#include <float.h>

namespace th18 {

float Rng::NextUnitFloat()
{
    _fpreset();
    return (float)Next32() * (1.0f / 4294967296.0f);
}

float Rng::NextSignedFloat()
{
    _fpreset();
    return (float)Next32() * (1.0f / 2147483648.0f) - 1.0f;
}

} // namespace th18
