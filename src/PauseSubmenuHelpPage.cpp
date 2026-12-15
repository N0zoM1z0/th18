#include "PauseSubmenus.hpp"
#include "ArchiveFile.hpp"

namespace th18 {

void LoadPauseHelpPage()
{
    PauseSubmenuA* menu = g_PauseSubmenuA;
    unsigned char* data = ReadGameFile(menu->pagePath, &menu->pageDataSize, 0);
    menu = g_PauseSubmenuA;
    menu->pageData = data;
    menu->helpState = 3;
    g_MenuLoadRunning = 0;
    g_MenuLoadComplete = 1;
}

} // namespace th18
