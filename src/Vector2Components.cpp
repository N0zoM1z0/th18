#include "Vector.hpp"

namespace th18 {

__declspec(noinline) Vec2& Vec2::InitializeComponents(float x, float y)
{
    this->x = x;
    this->y = y;
    return *this;
}

} // namespace th18
