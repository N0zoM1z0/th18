#include "AnmVm.hpp"

namespace th18 {

// The interpreter and the ECL speed instruction call this setter out of line.
__declspec(noinline) void SetAnmGameSpeed(float& state, float value)
{
    state = value;
}

} // namespace th18
