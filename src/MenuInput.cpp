#include "Input.hpp"

namespace th18 {

// 0x00416B70
int __stdcall MenuPressed(unsigned int mask)
{
    if ((g_HardwareInput.rising & mask) || (g_HardwareInput.repeat & mask)) {
        return 1;
    }
    return 0;
}

} // namespace th18
