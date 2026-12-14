#include "TrophyNotice.hpp"
#include "CardDefinition.hpp"
#include "DebugLog.hpp"

namespace th18 {

struct CardUnlockState {
    unsigned char unknown000[0x5F588];
    unsigned char unlocked[57];
};
extern CardUnlockState* g_ScoreData; // 0x004CF41C

extern void __fastcall AwardAchievement(int id); // 0x0046E490
extern AnmLoaded* __stdcall LoadAnmFile(int slot, const char* name); // 0x00486880

static int __fastcall TrophyTick(void* owner)
{
    return static_cast<TrophyNotice*>(owner)->Run();
}

static int __fastcall TrophyDraw(void*)
{
    return kContinue;
}

// 0x00418DE0
TrophyNotice* __fastcall NotifyCardUnlock(unsigned int id, int reason)
{
    CardUnlockState* score = g_ScoreData;
    if (score->unlocked[id]) {
        return NULL;
    }
    score->unlocked[id] = 1;
    int i = 0;
    const CardDefinition* definition = g_CardDefinitions;
    do {
        if (!score->unlocked[definition->id]) {
            goto notAllUnlocked;
        }
        ++i;
        ++definition;
    } while (i < 56);
    AwardAchievement(29);
notAllUnlocked:

    TrophyNotice* notice = g_TrophyNotice;
    if (notice != NULL) {
        notice->queue.Push((reason << 8) | id);
        return notice;
    }

    notice = new TrophyNotice;
    memset(notice, 0, sizeof(*notice));
    notice->flags |= 2;
    notice->previousState = notice->state;
    notice->state = 0;
    notice->stateCounter = 0;
    g_TrophyNotice = notice;
    if (!(notice->timer.flags & 1)) {
        notice->timer.previous = -999999;
        notice->timer.speedIndex = 0;
        notice->timer.flags |= 1;
    }
    notice->timer.current = 0;
    notice->timer.fraction = 0.0f;
    notice->timer.previous = -1;
    notice->queue.capacity = 60;
    notice->anm = LoadAnmFile(27, "trophy.anm");
    if (notice->anm == NULL) {
        g_LogBuffer.Print("\x89\xe6\x96\xca\x8d\x5c\x90\xac\x83\x66\x81\x5b\x83\x5e\x82\xaa\x8c\xa9\x82\xc2\x82\xa9\x82\xe8\x82\xdc\x82\xb9\x82\xf1\x81\x42\x83\x66\x81\x5b\x83\x5e\x82\xaa\x89\xf3\x82\xea\x82\xc4\x82\xa2\x82\xdc\x82\xb7\x0d\x0a");
        notice->Destroy(0);
        return NULL;
    }

    UpdateFunction* tick = CreateUpdateFunction(TrophyTick);
    tick->flags |= kActive;
    tick->argument = notice;
    RegisterTick(tick, 14);
    notice->tick = tick;

    UpdateFunction* draw = new UpdateFunction;
    draw->flags |= kHeapAllocated | kActive;
    draw->function = TrophyDraw;
    draw->onRegistration = NULL;
    draw->onCleanup = NULL;
    draw->argument = notice;
    RegisterDraw(draw, 79);
    notice->draw = draw;

    notice->queue.Push((reason << 8) | id);
    notice->previousState = notice->state;
    notice->state = 0;
    notice->stateCounter = 0;
    if (!(notice->timer.flags & 1)) {
        notice->timer.previous = -999999;
        notice->timer.speedIndex = 0;
        notice->timer.flags |= 1;
    }
    notice->timer.current = 0;
    notice->timer.fraction = 0.0f;
    notice->timer.previous = -1;
    return notice;
}

} // namespace th18
