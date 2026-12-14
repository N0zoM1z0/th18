#include "SoundWave.hpp"
#include <string.h>

namespace th18 {

char* __fastcall FindWaveChunk(char* first, const char* id, int* size, int remaining)
{
    while (remaining != 0) {
        WaveChunk* chunk = reinterpret_cast<WaveChunk*>(first);
        *size = chunk->size;
        if (strncmp(chunk->id, id, 4) == 0) {
            return first + sizeof(WaveChunk);
        }
        int chunkSize = *size;
        remaining -= sizeof(WaveChunk) + chunkSize;
        first = first + sizeof(WaveChunk) + chunkSize;
    }
    return 0;
}

} // namespace th18
