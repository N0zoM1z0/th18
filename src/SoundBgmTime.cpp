#include "SoundWave.hpp"

namespace th18 {

double BgmStream::GetTrackTime()
{
    const double now = GetSoundTime();
    double elapsed = now - (pausedDuration + startedAt);

    const BgmFileEntry* metadata = reader->entry;
    const double loopEnd = metadata->loopEnd;
    const double samplesPerSecond = metadata->format.nSamplesPerSec;
    const double bitsPerSample = metadata->format.wBitsPerSample;
    const double channels = metadata->format.nChannels;
    const double endTime = loopEnd / (samplesPerSecond * 0.125) / bitsPerSample / channels;
    const double loopDuration = (loopEnd - metadata->loopStart) / samplesPerSecond
        / (bitsPerSample * 0.125) / channels;
    while (elapsed >= endTime) {
        elapsed -= loopDuration;
    }
    return elapsed;
}

} // namespace th18
