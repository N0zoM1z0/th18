#include "SoundWave.hpp"

namespace th18 {

int SoundManager::StopLoaders()
{
    if (g_SoundManager.loaderThreads[0]) {
        if (g_SoundManager.loaderState == 0) {
            g_SoundManager.loaderState = 1;
        }
        while (WaitForSingleObject(g_SoundManager.loaderThreads[0], 100) == WAIT_TIMEOUT) {
            Sleep(1);
        }
        while (WaitForSingleObject(g_SoundManager.loaderThreads[1], 100) == WAIT_TIMEOUT) {
            Sleep(1);
        }
        CloseHandle(g_SoundManager.loaderThreads[0]);
        CloseHandle(g_SoundManager.loaderThreads[1]);
        g_SoundManager.loaderThreads[0] = 0;
        g_SoundManager.loaderThreads[1] = 0;
    }
    return 0;
}

} // namespace th18
