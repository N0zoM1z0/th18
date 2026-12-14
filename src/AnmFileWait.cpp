#include "AnmManager.hpp"
#include "Supervisor.hpp"

namespace th18 {

// The original diagnostic entry at 0x00489590 is disabled.
void AnmLoadDiagnostic(const char* format, ...);

AnmLoaded* AnmManager::LoadFile(int slot, const char* path)
{
    AnmManager* manager = g_AnmManager;
    if (manager->loaded[slot]) {
        AnmLoadDiagnostic("::preloadAnim already : %s\n", path);
        return manager->loaded[slot];
    }
    AnmLoaded* file = manager->PreloadFile(slot, path);
    if (!file) return NULL;
    file->scriptLoadBlocked = 1;
    while (!(g_Supervisor.resourceWaitFlags & 0x180)) {
        Sleep(1);
        if (!file->scriptLoadBlocked) break;
    }
    AnmLoadDiagnostic("::preloadAnimEnd : %s\n", path);
    return file;
}

} // namespace th18
