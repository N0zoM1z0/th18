#include "AnmVm.hpp"

namespace th18 {

// Native RunScript calls the packed three-byte constructor for both endpoints.
__declspec(noinline) AnmRgb::AnmRgb(unsigned char r, unsigned char g, unsigned char b)
{
    blue = b;
    green = g;
    red = r;
}

} // namespace th18
