#include "GameSettings.hpp"
#include "SoundWave.hpp"
#include "CriticalSections.hpp"
#include <string.h>

namespace th18 {

// The window/supervisor argument is forwarded to the BGM worker, which
// does not consume it. Its containing object remains to be reviewed.
extern void* g_SoundThreadArgument; // 0x004CCE48

namespace {

enum SoundCommandType {
    kLoadBgm = 1,
    kPlayBgm = 2,
    kStopBgm = 3,
    kCloseBgm = 4,
    kFadeBgm = 5,
    kPauseBgm = 6,
    kResumeBgm = 7,
    kLowerBgmVolume = 8,
    kSwitchBgmAtTime = 9,
};

} // namespace

int SoundManager::Tick()
{
    SoundManager& sound = g_SoundManager;
    EnterLock(11);
    if (!sound.soundDevice) {
        LeaveLock(11);
        return 0;
    }

    SoundCommand* command = sound.commands;
    bool processMore;
    do {
        processMore = false;
        bool finished = false;

        switch (command->type) {
        case kLoadBgm:
            if (g_GameSettings.optionFlags & 0x10) {
                if (command->progress != 0) {
                    ++command->progress;
                    break;
                }
                sound.StopBgmThread();
            }
            LoadBgmFile(command->parameter, command->filename);
            processMore = true;
            finished = true;
            break;

        case kPlayBgm:
            if ((g_GameSettings.optionFlags & 0x10) && command->parameter >= 0) {
                int slot = command->parameter;
                if (command->progress == 0) {
                    if (!sound.soundDevice || !g_BgmEnabled || !sound.device ||
                        !sound.bgmFileData[slot]) {
                        finished = true;
                        break;
                    }

                    strcpy(sound.currentBgmFilename, sound.bgmFileNames[slot]);
                    BgmFileEntry* metadata = sound.bgmFileEntries[slot];
                    DWORD blockAlign = metadata->format.nBlockAlign;
                    DWORD notificationSize = (metadata->format.nSamplesPerSec * blockAlign * 4) / 8;
                    sound.streamEvent = CreateEventA(0, FALSE, FALSE, 0);
                    sound.thread = CreateThread(0, 0, BgmThreadProc, g_SoundThreadArgument,
                                                0, &sound.threadId);
                    notificationSize -= notificationSize % blockAlign;
                    if (FAILED(sound.soundDevice->CreateMemoryStream(&sound.stream,
                        sound.bgmFileCursor[slot], sound.bgmFileSize[slot],
                        sound.bgmFileEntries[slot], 0, GUID(), 8,
                        notificationSize, sound.streamEvent))) {
                        finished = true;
                        break;
                    }
                    sound.bgmCurrentSlot = slot;
                } else if (command->progress == 2) {
                    if (sound.stream && FAILED(sound.stream->Rewind(0))) {
                        finished = true;
                        break;
                    }
                } else if (command->progress == 5) {
                    BgmStream* stream = sound.stream;
                    IDirectSoundBuffer* buffer = stream->buffers && stream->bufferCount
                        ? stream->buffers[0] : 0;
                    command->parameter = stream->reader->entry->loopEnd != 0;
                    if (FAILED(stream->FillBuffer(buffer, command->parameter, 0))) {
                        finished = true;
                        break;
                    }
                } else if (command->progress == 7) {
                    sound.stream->Play(0, DSBPLAY_LOOPING, 0);
                } else if (command->progress >= 20) {
                    finished = true;
                    break;
                }
                ++command->progress;
            } else {
                BgmStream* stream = sound.stream;
                if (!stream) {
                    finished = true;
                    break;
                }
                if (command->progress == 0) {
                    stream->Reset(0);
                } else if (command->progress == 1) {
                    if (stream->updating) {
                        break;
                    }
                    const char* filename = command->parameter >= 0
                        ? sound.bgmFileNames[command->parameter] : command->filename;
                    strcpy(sound.pendingBgmFilename, filename);
                    command->parameter = sound.FindBgmEntry(filename);
                    sound.stream->PrepareTrack(&sound.bgmEntries[command->parameter]);
                } else if (command->progress == 2) {
                    stream->ChangeTrack(&sound.bgmEntries[command->parameter], 0);
                } else if (command->progress == 3) {
                    IDirectSoundBuffer* buffer = stream->buffers && stream->bufferCount
                        ? stream->buffers[0] : 0;
                    stream->Rewind(0);
                    command->parameter = sound.stream->reader->entry->loopEnd != 0;
                    if (FAILED(sound.stream->FillBuffer(buffer, command->parameter, 0))) {
                        finished = true;
                        break;
                    }
                } else if (command->progress == 4) {
                    stream->Play(0, DSBPLAY_LOOPING, 0);
                } else if (command->progress >= 7) {
                    finished = true;
                    break;
                }
                ++command->progress;
            }
            break;

        case kStopBgm:
            if (!sound.stream) {
                finished = true;
                break;
            }
            if (command->progress == 0) {
                sound.stream->Reset(1);
            } else if (command->progress == 1) {
                finished = true;
                break;
            }
            ++command->progress;
            break;

        case kCloseBgm:
            if (!sound.stream) {
                finished = true;
                break;
            }
            if (command->progress == 0) {
                sound.stream->Reset(1);
            } else if (command->progress == 1) {
                if (!sound.thread) {
                    finished = true;
                    break;
                }
                PostThreadMessageA(sound.threadId, WM_QUIT, 0, 0);
            } else if (command->progress == 2) {
                if (WaitForSingleObject(sound.thread, 256) != WAIT_OBJECT_0) {
                    PostThreadMessageA(sound.threadId, WM_QUIT, 0, 0);
                    break;
                }
                sound.thread = 0;
            } else if (command->progress == 3) {
                CloseHandle(sound.thread);
                CloseHandle(sound.streamEvent);
                sound.thread = 0;
                if (sound.stream) {
                    delete sound.stream;
                }
                sound.stream = 0;
            } else if (command->progress == 10) {
                finished = true;
                break;
            }
            ++command->progress;
            break;

        case kFadeBgm:
            if (sound.stream) {
                sound.stream->fadeMode = 1;
                sound.stream->fadeFrames = (int)(command->parameter * 60.0f);
                sound.stream->fadeTotal = sound.stream->fadeFrames;
            }
            finished = true;
            break;

        case kPauseBgm:
            if (g_BgmEnabled == 1 && sound.stream) {
                BgmStream* stream = sound.stream;
                if (stream->updating) {
                    break;
                }
                if (stream->buffers) {
                    if (stream->playing) {
                        stream->playing = 0;
                        stream->paused = 1;
                        stream->buffers[0]->Stop();
                        stream->pausedAt = GetSoundTime();
                        BgmWaveReader* wave = stream->reader;
                        DWORD position = SetFilePointer(wave->file, 0, 0, FILE_CURRENT);
                        stream->reader->resumeOffset = position - stream->reader->entry->fileOffset;
                        wave = stream->reader;
                        if (wave->sourceType == 1) {
                            CloseHandle(wave->file);
                            wave->file = INVALID_HANDLE_VALUE;
                        }
                    } else {
                        stream->paused = 0;
                    }
                }
            }
            finished = true;
            break;

        case kResumeBgm:
            if (g_BgmEnabled == 1 && sound.stream) {
                BgmStream* stream = sound.stream;
                if (stream->updating) {
                    break;
                }
                if (stream->buffers && stream->paused) {
                    stream->paused = 0;
                    stream->ChangeTrack(stream->reader->entry, stream->reader->resumeOffset);
                    IDirectSoundBuffer* buffer = stream->buffers[0];
                    stream->playing = 1;
                    stream->pausedDuration += GetSoundTime() - stream->pausedAt;
                    buffer->Play(0, stream->playPriority, stream->playFlags);
                }
            }
            finished = true;
            break;

        case kLowerBgmVolume:
            if (sound.stream) {
                if (sound.bgmVolume != 0) {
                    float attenuation = 1.0f - sound.bgmVolume / 100.0f;
                    sound.stream->buffers[0]->SetVolume(-5000 -
                        (LONG)((1.0f - attenuation * attenuation) * -5000.0f));
                } else {
                    sound.stream->buffers[0]->SetVolume(DSBVOLUME_MIN);
                }
            }
            finished = true;
            break;

        case kSwitchBgmAtTime:
            if (sound.stream) {
                BgmFileEntry* metadata = &sound.bgmEntries[sound.FindBgmEntry(command->filename)];
                BgmStream* stream = sound.stream;
                double elapsed = GetSoundTime() - (stream->pausedDuration + stream->startedAt);
                BgmFileEntry* previous = stream->reader->entry;
                double end = previous->loopEnd / (previous->format.nSamplesPerSec * 0.125)
                    / previous->format.wBitsPerSample / previous->format.nChannels;
                double length = (double)(previous->loopEnd - previous->loopStart)
                    / previous->format.nSamplesPerSec / (previous->format.wBitsPerSample * 0.125)
                    / previous->format.nChannels;
                while (elapsed >= end) {
                    elapsed -= length;
                }
                stream->reader->entry = metadata;
                stream->SeekSeconds(elapsed);
            }
            finished = true;
            break;
        }

        if (finished) {
            for (int i = 0; i < 31 && command->type != 0; ++i) {
                *command = command[1];
                ++command;
            }
        }
    } while (processMore);

    if (g_SoundEffectsEnabled) {
        for (int i = 0; i < 12; ++i) {
            int id = sound.queue.ids[i];
            if (id < 0) {
                break;
            }
            int count = sound.queue.counts[i];
            sound.queue.ids[i] = -1;

            SoundBufferEntry& entry = sound.buffers[id];
            if (count < 0) {
                entry.wasPlaying = 0;
                if (entry.buffer) {
                    DWORD status;
                    entry.buffer->GetStatus(&status);
                    entry.wasPlaying = status & DSBSTATUS_PLAYING;
                    entry.buffer->Stop();
                }
                sound.queue.counts[i] = 0;
                continue;
            }

            int pan = 0;
            if (count > 0) {
                for (int j = 0; j < count; ++j) {
                    pan += sound.queue.pans[i][j];
                }
                pan /= count;
            }
            sound.queue.counts[i] = 0;

            if (entry.buffer) {
                entry.buffer->Stop();
                entry.buffer->SetCurrentPosition(0);
                entry.buffer->SetPan(pan);
                entry.pan = pan;
                if (sound.soundVolume) {
                    float attenuation = 1.0f - sound.soundVolume / 100.0f;
                    entry.buffer->SetVolume((LONG)((1.0f - attenuation * attenuation * attenuation)
                        * (entry.data->volume + 5000)) - 5000);
                } else {
                    entry.buffer->SetVolume(DSBVOLUME_MIN);
                }
                entry.buffer->Play(0, 0, entry.data->playFlags);
            }
        }
    }
    LeaveLock(11);
    return sound.commands[0].type;
}

} // namespace th18
