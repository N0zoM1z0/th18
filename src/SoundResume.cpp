#include "SoundWave.hpp"
#include <stdint.h>

namespace th18 {

void ResumeSoundEffects()
{
    for (SoundBufferEntry* entry = g_SoundManager.buffers;
        reinterpret_cast<intptr_t>(entry) < reinterpret_cast<intptr_t>(g_SoundManager.buffers + 84);
        ++entry) {
        if (entry->buffer && entry->wasPlaying) {
            entry->buffer->Play(0, 0, entry->data->playFlags);
        }
    }
}

} // namespace th18
