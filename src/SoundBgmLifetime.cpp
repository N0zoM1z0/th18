#include "SoundBgmRead.hpp"

namespace th18 {

BgmWaveReader::BgmWaveReader()
{
    entry = 0;
    unknown000 = 0;
    initialBytes = 0;
    memoryBacked = 0;
}

BgmWaveReader::~BgmWaveReader()
{
    if (sourceType == 1) {
        CloseHandle(file);
        file = INVALID_HANDLE_VALUE;
    }
}

SoundBufferGroup::SoundBufferGroup(IDirectSoundBuffer** source, DWORD bytes, DWORD, BgmWaveReader* wave)
{
    buffers = new IDirectSoundBuffer*[1];
    buffers[0] = source[0];
    bufferBytes = bytes;
    reader = wave;
    bufferCount = 1;

    IDirectSoundBuffer* buffer = buffers[0];
    if (buffer) {
        DWORD status;
        if (SUCCEEDED(buffer->GetStatus(&status))) {
            if (status & DSBSTATUS_BUFFERLOST) {
                do {
                    if (buffer->Restore() == DSERR_BUFFERLOST) {
                        Sleep(10);
                    }
                } while (buffer->Restore() != DS_OK);
            }
            unsigned char* samples = 0;
            DWORD locked = 0;
            if (SUCCEEDED(buffer->Lock(0, bufferBytes, (void**)&samples, &locked, 0, 0, 0))) {
                reader->Seek(false, 0);
                DWORD read;
                if (SUCCEEDED(reader->Read(samples, locked, &read))) {
                    if (read == 0) {
                        memset(samples, reader->entry->format.wBitsPerSample == 8 ? 128 : 0, locked);
                    } else if (read < locked) {
                        memset(samples + read, reader->entry->format.wBitsPerSample == 8 ? 128 : 0, locked - read);
                    }
                    buffer->Unlock(samples, locked, 0, 0);
                }
            }
        }
    }
    buffers[0]->SetCurrentPosition(0);
    playing = 0;
    paused = 0;
}

SoundBufferGroup::~SoundBufferGroup()
{
    for (DWORD i = 0; i < bufferCount; ++i) {
        if (buffers[i]) {
            buffers[i]->Release();
            buffers[i] = 0;
        }
    }
    if (buffers) {
        delete[] buffers;
        buffers = 0;
    }
    if (reader) {
        delete reader;
        reader = 0;
    }
}

BgmStream::BgmStream(IDirectSoundBuffer* buffer, DWORD bytes, BgmWaveReader* wave, DWORD notificationSize)
    : SoundBufferGroup(&buffer, bytes, 1, wave)
{
    notifyBytes = notificationSize;
    lastPlayCursor = 0;
    playedBytes = 0;
    writeOffset = 0;
    silence = 0;
}

BgmStream::~BgmStream()
{
}

} // namespace th18
