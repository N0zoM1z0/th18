#include "SoundWave.hpp"

namespace th18 {

void SoundManager::StopBgmThread()
{
    if (stream != 0) {
        stream->Reset(1);
        if (thread != 0) {
            PostThreadMessageA(threadId, WM_QUIT, 0, 0);
            while (WaitForSingleObject(thread, 256) != WAIT_OBJECT_0) {
                PostThreadMessageA(threadId, WM_QUIT, 0, 0);
            }
            CloseHandle(thread);
            CloseHandle(streamEvent);
            thread = 0;
        }
        if (stream != 0) {
            delete stream;
            stream = 0;
        }
    }
}

} // namespace th18
