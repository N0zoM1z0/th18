#include "GameSettings.hpp"
#include "Input.hpp"
#include <string.h>

namespace th18 {

void GameSettings::Initialize()
{
    memset(this, 0, sizeof(*this));
    optionFlags |= 0x100;
    versionAndSize = 0x180002;
    deadZoneX = deadZoneY = 600;
    unknown045 = 1;
    unknown046 = 1;
    unknown047 = 8;
    memcpy(directInput, g_InputBindings.directInput, sizeof(directInput));
    memcpy(xinput, g_InputBindings.xinput, sizeof(xinput));
    memcpy(keyboard, g_InputBindings.keyboard, sizeof(keyboard));
    unknown049 = 2;
    unknown04A = 100;
    unknown04C = 0x200;
    unknown04B = 80;
    unknown054 = (int)0x80000000;
    unknown058 = (int)0x80000000;
}

} // namespace th18
