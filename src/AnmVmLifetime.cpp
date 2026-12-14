#include "AnmVm.hpp"
#include <string.h>

namespace th18 {

// The optimized native constructor clears the full VM, leaving its
// sprite and instruction offset invalid until a prototype is loaded.
AnmVm::AnmVm()
{
    id = 0;
    memset(this, 0, sizeof(*this));
    spriteId = -1;
    instructionOffset = -1;
}

} // namespace th18
