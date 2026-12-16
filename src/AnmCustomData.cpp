#include "AnmVm.hpp"
#include <stdlib.h>

namespace th18 {

// Primitive allocation opcodes call this owner after publishing their mode.
__declspec(noinline) void AnmVm::AllocateCustomData(unsigned int size)
{
    customDataSize = size;
    customData = malloc(size);
}

} // namespace th18
