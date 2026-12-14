#include "AnmManager.hpp"
#include "AnmResourceMessages.hpp"
#include "DebugLog.hpp"
#include <string.h>

namespace th18 {

// The original diagnostic entry at 0x00489590 is disabled.
void AnmLoadDiagnostic(const char* format, ...);

AnmLoaded* AnmManager::PreloadFile(int slot, const char* path)
{
    AnmLoadDiagnostic("::preloadAnim : %s\n", path);
    if (slot >= 33) {
        g_LogBuffer.PrintError(ANM_NO_SLOT);
        return NULL;
    }
    AnmLoaded* file = new AnmLoaded;
    memset(file, 0, sizeof(*file));
    loaded[slot] = file;
    file->slot = slot;
    if (file->Preload(path) != 0) {
        delete file;
        return NULL;
    }
    return file;
}

} // namespace th18
