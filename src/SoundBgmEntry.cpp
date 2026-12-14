#include "SoundWave.hpp"
#include <string.h>

namespace th18 {

int SoundManager::FindBgmEntry(const char* filename)
{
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

    BgmFileEntry* entries = bgmEntries;
    int index = 0;
    while (entries[index].name[0] != 0 && strcmp(entries[index].name, basename) != 0) {
        ++index;
    }
    return entries[index].name[0] != 0 ? index : 0;
}

} // namespace th18
