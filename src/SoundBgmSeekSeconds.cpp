#include "SoundWave.hpp"
#include "CriticalSections.hpp"

namespace th18 {

// The native pause caller keeps this call out of line; LTCG passes seconds in XMM1.
__declspec(noinline) void BgmStream::SeekSeconds(double seconds)
{
    EnterLock(12);
    buffers[0]->Stop();

    BgmFileEntry* metadata = reader->entry;
    int offset = (int)(metadata->format.nSamplesPerSec * seconds)
        * (metadata->format.wBitsPerSample >> 3) * metadata->format.nChannels
        - metadata->format.nBlockAlign;
    if (offset < 0) {
        offset = 0;
    }
    PrepareTrack(metadata);
    Rewind(offset);
    reader->initialBytes = reader->remainingBytes;
    FillBuffer(buffers[0], reader->entry->loopEnd != 0, offset);
    Play(playPriority, playFlags, offset);
    startedAt -= seconds;
    LeaveLock(12);
}

} // namespace th18
