#include "SoundWave.hpp"

namespace th18 {

DWORD __stdcall SoundInitThreadProc(void*)
{
    g_SoundManager.Initialize(g_SoundManager.loaderWindow);
    while (g_SoundManager.loaderState == 0) {
        Sleep(1);
    }
    g_SoundManager.loaderFinished = 1;
    return 0;
}

} // namespace th18
