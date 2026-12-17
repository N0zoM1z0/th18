#include "SoundWave.hpp"
#include <string.h>

namespace th18 {

int __stdcall QueueBgmTrack(int slot, const char* name)
{
    char filename[256];
    strcpy(filename, name);
    strcpy(filename + strlen(filename), ".wav");
    g_SoundManager.QueueCommand(1, slot, filename);
    return 1;
}

} // namespace th18
