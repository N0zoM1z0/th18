#include "SoundWave.hpp"
#include <string.h>

namespace th18 {

int SoundManager::FindBgmEntry(const char* filename)
{
    int index = 0;
    char basename[128];
    const char* slash = strrchr(filename, '/');
    if (slash == 0) {
        slash = strrchr(filename, '\\');
    }
    if (slash == 0) {
        strcpy(basename, filename);
    } else {
        strcpy(basename, slash + 1);
    }

    for (; bgmEntries[index].name[0] != 0; ++index) {
        if (strcmp(bgmEntries[index].name, basename) == 0) {
            break;
        }
    }
    return bgmEntries[index].name[0] != 0 ? index : 0;
}

} // namespace th18
