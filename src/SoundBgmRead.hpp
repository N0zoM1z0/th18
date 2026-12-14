#pragma once

#include "SoundWave.hpp"
#include <string.h>

namespace th18 {

__forceinline HRESULT BgmWaveReader::Read(unsigned char* destination, DWORD bytes, DWORD* read)
{
    if (memoryBacked) {
        if (!memoryCursor) {
            return CO_E_NOTINITIALIZED;
        }
        if (memoryCursor + bytes > memoryStart + memorySize) {
            bytes = memoryStart + memorySize - memoryCursor;
        }
        memcpy(destination, memoryCursor, bytes);
        memoryCursor += bytes;
    } else {
        if (!file) {
            return CO_E_NOTINITIALIZED;
        }
        if (!destination) {
            return E_INVALIDARG;
        }
        if (bytes > remainingBytes) {
            bytes = remainingBytes;
        }
        remainingBytes -= bytes;
        DWORD actual;
        ReadFile(file, destination, bytes, &actual, 0);
        bytes = actual;
    }
    *read = bytes;
    return S_OK;
}

} // namespace th18
