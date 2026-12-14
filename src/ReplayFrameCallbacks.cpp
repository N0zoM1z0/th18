#include "Replay.hpp"
#include "ReplayTiming.hpp"
#include "GameThread.hpp"
#include "Input.hpp"
#include "CardShop.hpp"
#include "Gui.hpp"

namespace th18 {

extern unsigned int g_GameOptionFlags; // 0x004CD014
void EndReplayPlayback(); // 0x004588F0, pause-menu transition

int __fastcall RecordReplayFrame(void* argument)
{
    ReplayManager* replay = static_cast<ReplayManager*>(argument);
    if (g_GameThread) {
        g_HardwareInput.gamePrevious = g_HardwareInput.gameCurrent;
        g_HardwareInput.gameCurrent = (unsigned short)g_HardwareInput.current;
        UpdateGameInputRepeats();
        if ((g_GameOptionFlags & 0x200) && (g_HardwareInput.gameCurrent & 1) &&
            g_HardwareInput.gameTotalHoldFrames[0] >= 10) {
            g_HardwareInput.gameCurrent |= kInputFocus;
        }
        if (replay->frameCounter >= 0 && !g_CardShop) {
            if (replay->frameCounter % 30 == 0) {
                float fps = g_ReplayTimingStatistics->framesPerSecond + 0.5f;
                unsigned char sample = fps >= 256.0f ? 255 : (unsigned char)(int)fps;
                ReplayChunk* chunk = replay->currentChunk->entry;
                *chunk->nextFps++ = sample;
            }
            if (replay->currentChunk->entry->AppendFrame(
                    (unsigned short)g_HardwareInput.gameCurrent,
                    (unsigned short)g_HardwareInput.gameRising,
                    (unsigned short)g_HardwareInput.gameFalling)) {
                replay->currentChunk = replay->NewChunk(replay->recordingStage);
            }
            ++replay->frameCounter;
        }
    }
    return 1;
}

int __fastcall PlayReplayFrame(void* argument)
{
    ReplayManager* replay = static_cast<ReplayManager*>(argument);
    if (!g_GameThread || (replay->saveFlags & 2)) return 1;
    if (replay->playbackStages[replay->recordingStage].frameCurrent < 0) {
        g_HardwareInput.gameCurrent = 0;
        g_HardwareInput.gameRising = 0;
        g_HardwareInput.gameFalling = 0;
        return 1;
    }
    if (g_CardShop) return 1;
    if (replay->recordingStage >= 0) {
        g_HardwareInput.gamePrevious = g_HardwareInput.gameCurrent;
        ReplayStageData& stage = replay->playbackStages[replay->recordingStage];
        if (stage.frameCurrent < stage.snapshot->frameCount) {
            ReplayFrame* frame = stage.inputCurrent;
            if (frame->input == 0xffff && frame->rising == 0xffff && frame->falling == 0xffff) {
                g_HardwareInput.gameCurrent = 0;
                g_HardwareInput.gameRising = 0;
                g_HardwareInput.gameFalling = 0;
                EndReplayPlayback();
                replay->recordingStage = -1;
                return 1;
            }
            g_HardwareInput.gameCurrent = frame->input;
            g_HardwareInput.gameRising = replay->playbackStages[replay->recordingStage].inputCurrent->rising;
            g_HardwareInput.gameFalling = replay->playbackStages[replay->recordingStage].inputCurrent->falling;
            UpdateGameInputRepeats();
            replay->fpsSample = *replay->playbackStages[replay->recordingStage].fpsCurrent;
            ++replay->playbackStages[replay->recordingStage].inputCurrent;
            if (replay->frameCounter % 30 == 0)
                ++replay->playbackStages[replay->recordingStage].fpsCurrent;
        } else {
            g_HardwareInput.gameCurrent = 0;
            g_HardwareInput.gameRising = 0;
            g_HardwareInput.gameFalling = 0;
        }
        ++replay->playbackStages[replay->recordingStage].frameCurrent;
    } else {
        g_HardwareInput.gameCurrent = 0;
        g_HardwareInput.gameRising = 0;
        g_HardwareInput.gameFalling = 0;
    }
    ++replay->frameCounter;
    return 1;
}

int __fastcall DrawReplayFps(void* argument)
{
    ReplayManager* replay = static_cast<ReplayManager*>(argument);
    if (g_GameThread && !(g_GameThread->anmFreezeFlags & 4) && replay->mode != 0 && replay->mode == 1) {
        Vec3 position = {383.0f, 450.0f, 0.0f};
        float fps = replay->fpsSample;
        D3DCOLOR color;
        if (fps < 30.0f) color = 0xff5050ff;
        else if (fps < 50.0f) color = 0xffa0a0ff;
        else color = 0xffffffff;
        g_AsciiManager->color = color;
        g_AsciiManager->DrawText(&position, "%3d", (int)replay->fpsSample);
        g_AsciiManager->color = 0xffffffff;
    }
    return 1;
}

} // namespace th18
