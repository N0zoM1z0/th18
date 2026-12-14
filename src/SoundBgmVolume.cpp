#include "SoundWave.hpp"

namespace th18 {

HRESULT BgmStream::SetVolume(LONG volume)
{
    if (g_SoundManager.bgmVolume != 0) {
        float scale = (float)g_SoundManager.bgmVolume / 100.0f;
        float attenuation = 1.0f - scale;
        IDirectSoundBuffer* buffer = buffers[0];
        return buffer->SetVolume((LONG)((1.0f - attenuation * attenuation) * (volume + 5000)) - 5000);
    }
    return buffers[0]->SetVolume(DSBVOLUME_MIN);
}

} // namespace th18
