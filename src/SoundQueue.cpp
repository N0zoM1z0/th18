#include "Sound.hpp"

namespace th18 {

// 0x00476BE0
void __stdcall PlaySound(int id, int)
{
    int parameter = g_SoundEffects[id].requestParameter;
    int i;
    for (i = 0; i < 12; ++i) {
        if (g_SoundQueue.ids[i] < 0) {
            break;
        }
        if (g_SoundQueue.ids[i] == id) {
            if (g_SoundQueue.counts[i] < 60 && g_SoundQueue.counts[i] >= 0) {
                g_SoundQueue.pans[i][g_SoundQueue.counts[i]] = 0;
                ++g_SoundQueue.counts[i];
            }
            return;
        }
    }
    if (i >= 12) {
        return;
    }
    g_SoundQueue.ids[i] = id;
    g_SoundQueue.pans[i][0] = 0;
    g_SoundQueue.counts[i] = 1;
    g_SoundBuffers[id].requestParameter = parameter;
}

// 0x00476C70
void __stdcall PlaySoundAtPosition(int id, float x)
{
    int pan = (int)(x * 1000.0f / 192.0f);
    int parameter = g_SoundEffects[id].requestParameter;
    int i;
    for (i = 0; i < 12; ++i) {
        if (g_SoundQueue.ids[i] < 0) {
            break;
        }
        if (g_SoundQueue.ids[i] == id) {
            if (g_SoundQueue.counts[i] < 60 && g_SoundQueue.counts[i] >= 0) {
                g_SoundQueue.pans[i][g_SoundQueue.counts[i]] = pan;
                ++g_SoundQueue.counts[i];
            }
            return;
        }
    }
    if (i >= 12) {
        return;
    }
    g_SoundQueue.ids[i] = id;
    g_SoundQueue.pans[i][0] = pan;
    g_SoundQueue.counts[i] = 1;
    g_SoundBuffers[id].requestParameter = parameter;
}

} // namespace th18
