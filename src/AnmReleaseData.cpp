#include "AnmVm.hpp"
#include <stdlib.h>

namespace th18 {

// 0x0041B6F0
void AnmVm::ReleaseCustomData()
{
    if (customData != NULL) {
        free(customData);
    }
    customData = NULL;
    customDataSize = 0;
    id = 0;
    instructionOffset = -1;

    // This is the original's invariant-failure path. The field is not
    // yet mapped; the target does not progress when it is non-null.
    while (unknown5B4 != NULL) {
        id = 0;
    }
}

} // namespace th18
