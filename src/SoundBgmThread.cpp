#include "SoundWave.hpp"

namespace th18 {

DWORD __stdcall BgmThreadProc(void*)
{
    int done = 0;
    do {
        DWORD result = MsgWaitForMultipleObjects(1, &g_SoundManager.streamEvent,
                                                FALSE, INFINITE, QS_ALLINPUT & ~QS_SENDMESSAGE);
        BgmStream* stream = g_SoundManager.stream;
        if (stream == 0) {
            done = 1;
        }
        switch (result) {
        case WAIT_OBJECT_0 + 1:
            MSG msg;
            while (PeekMessageA(&msg, 0, 0, 0, PM_REMOVE)) {
                if (msg.message == WM_QUIT) {
                    done = 1;
                }
            }
            break;
        case WAIT_OBJECT_0:
            if (stream != 0 && stream->playing != 0) {
                stream->updating = 1;
                g_SoundManager.stream->Update(stream);
                g_SoundManager.stream->updating = 0;
            }
            break;
        }
    } while (!done);
    return 0;
}

} // namespace th18
