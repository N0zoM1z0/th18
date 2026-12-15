#include "PauseSubmenus.hpp"
#include "DebugLog.hpp"

namespace th18 {

AnmLoaded* __stdcall LoadAnmFile(int slot, const char* path); // 0x00486880

// The initial loads are shared with the main-thread wait/poll path.
extern int g_MenuLoadComplete; // 0x004CD890
extern int g_MenuLoadRunning; // 0x004CD894

void LoadPauseSubmenuAResources()
{
    AnmLoaded* anm = LoadAnmFile(19, "help.anm");
    PauseSubmenuA* menu = g_PauseSubmenuA;
    menu->anm = anm;
    if (!anm) {
        g_LogBuffer.Print("\x89\xe6\x96\xca\x8d\x5c\x90\xac"
            "\x83\x66\x81\x5b\x83\x5e\x82\xaa\x8c\xa9\x82\xc2\x82\xa9"
            "\x82\xe8\x82\xdc\x82\xb9\x82\xf1\x81\x42"
            "\x83\x66\x81\x5b\x83\x5e\x82\xaa\x89\xf3\x82\xea\x82\xc4"
            "\x82\xa2\x82\xdc\x82\xb7\x0d\x0a");
        return;
    }
    g_MenuLoadRunning = 0;
    g_MenuLoadComplete = 1;
    menu->tick->flags |= kActive;
    menu->draw->flags |= kActive;
}

} // namespace th18
