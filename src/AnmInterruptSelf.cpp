#include "AnmManager.hpp"

namespace th18 {

// 0x00412F20
void AnmVm::InterruptSelf(int value)
{
    if (interruptCallback != 0) {
        g_AnmInterruptCallbacks[interruptCallback](this, value);
    }
    interrupt = value;
}

} // namespace th18
