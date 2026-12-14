#include "AnmVm.hpp"
#include <stdlib.h>

namespace th18 {

void AnmVm::AllocateCustomData(unsigned int size)
{
    customDataSize = size;
    customData = malloc(size);
}

} // namespace th18
