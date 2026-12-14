#include "SoundWave.hpp"
#include "ArchiveFile.hpp"
#include "DebugLog.hpp"

namespace th18 {

extern const char* g_SoundFileNames[]; // 0x004B47A0

DWORD __stdcall SoundWaveReaderThreadProc(void*)
{
    for (int i = 0; i < 72; ++i) {
        if (g_SoundManager.loaderState == 2) {
            return 1;
        }
        g_SoundManager.waveFiles[i] = reinterpret_cast<char*>(ReadGameFile(g_SoundFileNames[i], 0, 0));
        if (g_SoundManager.waveFiles[i] == 0) {
            g_LogBuffer.Print("error : Sound \x83t\x83@\x83" "C\x83\x8b\x82\xaa\x93\xc7\x82\xdd\x8d\x9e\x82\xdf\x82\xc8\x82\xa2 \x83" "f\x81[\x83^\x82\xf0\x8a\x6d\x94" "F %s\r\n", g_SoundFileNames[i]);
            return 1;
        }
    }
    while (g_SoundManager.loaderState == 0) {
        Sleep(1);
    }
    return 0;
}

} // namespace th18
