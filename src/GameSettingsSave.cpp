#include "GameSettings.hpp"
#include "GameWindow.hpp"
#include "FileStream.hpp"
#include "DebugLog.hpp"
#include <direct.h>

namespace th18 {

int SaveGameSettings()
{
    _chdir(g_SaveDirectory);
    if (WriteFileBuffer("th18.cfg", &g_GameSettings, sizeof(g_GameSettings)) != 0) {
        g_LogBuffer.PrintError("\x83\x74\x83\x40\x83\x43\x83\x8b\x82\xaa\x8f\x91\x82\xab\x8f\x6f\x82\xb9\x82\xdc\x82\xb9\x82\xf1 %s\r\n",
            "th18.cfg");
        _chdir(g_GameDirectory);
        return -1;
    }
    _chdir(g_GameDirectory);
    return 0;
}

} // namespace th18
