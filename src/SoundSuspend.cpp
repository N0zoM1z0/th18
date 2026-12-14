#include "SoundWave.hpp"
#include <stdint.h>

namespace th18 {

void SuspendSoundEffects()
{
    g_SoundManager.queue.ids[0] = -1;
    for (SoundBufferEntry* entry = g_SoundManager.buffers;
         reinterpret_cast<intptr_t>(entry) < reinterpret_cast<intptr_t>(g_SoundManager.buffers + 84); ++entry) {
        entry->wasPlaying = 0;
        if (entry->buffer) {
            DWORD status;
            entry->buffer->GetStatus(&status);
            entry->wasPlaying = status & DSBSTATUS_PLAYING;
            entry->buffer->Stop();
        }
    }
}

} // namespace th18
