#include "SoundWave.hpp"
#include "CriticalSections.hpp"
#include <string.h>

namespace th18 {

void SoundManager::QueueCommand(int type, int parameter, const char* filename)
{
    EnterLock(11);
    int index;
    for (index = 0; index < 31; ++index) {
        if (commands[index].type == 0) {
            commands[index].type = type;
            commands[index].parameter = parameter;
            strcpy(commands[index].filename, filename);
            commands[index].progress = 0;
            break;
        }
    }
    LeaveLock(11);
}

} // namespace th18
