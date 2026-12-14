#include "CardShop.hpp"
#include "AbilityCards.hpp"
#include "CardDescriptions.hpp"
#include "ScoreFile.hpp"
#include "Replay.hpp"
#include "GameThread.hpp"
#include "PlayerOptions.hpp"
#include "TrophyNotice.hpp"
#include "Input.hpp"
#include "CriticalSections.hpp"

namespace th18 {

extern int g_ShopSkipMode; // 0x004C5F8C; nonnegative value skips normal opening
extern void __stdcall PlaySound(int id, int unused); // 0x00476BE0

static inline AnmVm* ResolveOrFallback(AnmId& id)
{
    AnmManager* manager = g_AnmManager;
    AnmVm* vm = manager->FindVm(id.value);
    if (vm == NULL) {
        id.value = 0;
        vm = &manager->fallbackVm;
    }
    return vm;
}

static inline void CountDown(FrameTimer& timer)
{
    if (timer.current > 0) {
        float* speed = timer.Speed();
        timer.previous = timer.current;
        if (speed == NULL || (*speed > 0.99f && *speed < 1.01f)) {
            timer.fraction -= 1.0f;
        } else {
            timer.fraction -= *speed * 1.0f;
        }
        timer.current = (int)timer.fraction;
    }
}

// 0x00417CC0
int CardShop::Tick()
{
    if (stateTime.current == 30 &&
        ((g_ReplayManager != NULL && g_GameThread->replayPlayback != 0) ||
         (g_GameState.flags & 0x30) || g_ShopSkipMode >= 0)) {
        DeleteCardDescription();
        Finish();
        return kContinue;
    }
    if (g_PauseController != NULL && g_PauseController->paused != 0) {
        if (state == 4 || state == 5 || state == 9) {
            DeleteCardDescription();
            Finish();
        }
        return kContinue;
    }
    if (!g_AbilityCardManager->initialized) {
        return kContinue;
    }

    switch (state) {
    case 0:
        SetState(1);
        if (!(g_GameState.flags & 0x30) && g_ShopSkipMode < 0) {
            if (!ownsCardZero) {
                panel = g_AbilityCardManager->menuAnm->CreateWorldAt(13, &position, 0.0f, -1, NULL);
                InterruptAnm(panel.value, 27);
            } else {
                stateTime.SetFrame(60);
                panel = g_AbilityCardManager->menuAnm->CreateWorldAt(18, &position, 0.0f, -1, NULL);
            }
        }
        PlaySound(15, 0);
        // Opening falls through to the first timed state.
    case 1:
        if (stateTime.current > 60) {
            SetState(ownsCardZero != 0 ? 3 : 2);
            Vec3 iconPosition = {position.x + 0.0f, position.y + 280.0f, position.z + 0.0f};
            for (int i = 0; i < offerCount; ++i) {
                lockedIcons[i].Delete();
                if (!g_ScoreData->status.cardFlags[offers[i]->id]) {
                    AnmLoaded* anm = g_AbilityCardManager->menuAnm;
                    EnterLock(kAnmAllocationLock);
                    ++anm->numCreated;
                    AnmVm* vm = AllocateAnmVm();
                    anm->LoadPrototype(vm, 14);
                    vm->renderFlags.activeScript = 1;
                    vm->inheritedPosition = iconPosition;
                    vm->rotation.z = 0.0f;
                    vm->RunScript();
                    vm->createMode = 0;
                    AnmId id = InsertWorldVm(vm);
                    LeaveLock(kAnmAllocationLock);
                    lockedIcons[i] = id;
                }
                cardIcons[i].Delete();
                cardIcons[i] = CreateShopOfferIcon(&iconPosition, 13, offers[i]);
                if (g_GameState.run.shopFunds < CardPrice(offers[i]->shopTier)) {
                    InterruptAndRunAnm(cardIcons[i].value, 3);
                }
            }
            if (offerCursor.selected + 1 < offerCount) {
                InterruptAnm(cardIcons[offerCursor.selected + 1].value, 21);
            }
            InterruptAnm(cardIcons[offerCursor.selected].value, 20);
            if (offerCursor.selected > 0) {
                InterruptAnm(cardIcons[offerCursor.selected - 1].value, 19);
            }
            if (!ownsCardZero) {
                descriptionPosition = position;
                descriptionPosition.y += 140.0f;
                const CardDefinition* card = offers[offerCursor.selected];
                CreateCardDescription(&descriptionPosition, 1);
                SetCardCategory(card->category);
                UpdateCardDescription(&descriptionPosition, card->id, 1, 1);
            }
        }
        break;
    case 2:
        offerCursor.previous = offerCursor.selected;
        if (MenuPressed(kInputRight)) {
            offerCursor.Move(1);
            if (offerCursor.previous != offerCursor.selected) {
                if (offerCursor.selected + 1 < offerCount)
                    InterruptAnm(cardIcons[offerCursor.selected + 1].value, 17);
                InterruptAnm(cardIcons[offerCursor.selected].value, 15);
                if (offerCursor.selected > 0)
                    InterruptAnm(cardIcons[offerCursor.selected - 1].value, 11);
                if (offerCursor.selected >= 2)
                    InterruptAnm(cardIcons[offerCursor.selected - 2].value, 13);
            }
        }
        if (MenuPressed(kInputLeft)) {
            offerCursor.Move(-1);
            if (offerCursor.previous != offerCursor.selected) {
                if (offerCursor.selected > 0)
                    InterruptAnm(cardIcons[offerCursor.selected - 1].value, 18);
                InterruptAnm(cardIcons[offerCursor.selected].value, 16);
                if (offerCursor.selected + 1 < offerCount)
                    InterruptAnm(cardIcons[offerCursor.selected + 1].value, 12);
                if (offerCursor.selected + 2 < offerCount)
                    InterruptAnm(cardIcons[offerCursor.selected + 2].value, 14);
            }
        }
        if (offerCursor.previous != offerCursor.selected) {
            PlaySound(10, 0);
            const CardDefinition* card = offers[offerCursor.selected];
            SetCardCategory(card->category);
            UpdateCardDescription(&descriptionPosition, card->id, 1, 1);
            g_CardDescriptions->UpdateCategoryVisibility(card->id, 1);
        }
        if (g_HardwareInput.rising & (kInputEnter | kInputShot)) {
            int price = CardPrice(offers[offerCursor.selected]->shopTier);
            if (g_GameState.run.shopFunds < price) {
                if (g_GameState.run.shopFunds + g_GameState.run.power - 100 < price) {
                    PlaySound(16, 0);
                    InterruptAnm(panel.value, 37);
                    SetState(8);
                    HideCardDescription();
                } else {
                    PlaySound(16, 0);
                    commandCursor.count = 2;
                    commandCursor.Select(1);
                    commandCursor.wrap = 1;
                    InterruptAnm(panel.value, (short)(commandCursor.selected + 17));
                    SetState(7);
                    HideCardDescription();
                }
            } else {
                PlaySound(7, 0);
                commandCursor.count = 2;
                commandCursor.Select(0);
                commandCursor.wrap = 1;
                InterruptAnm(panel.value, (short)(commandCursor.selected + 7));
                SetState(6);
                HideCardDescription();
            }
        }
        break;
    case 3:
        if (g_HardwareInput.rising & (kInputEnter | kInputShot | kInputBomb)) {
            PlaySound(7, 0);
            InterruptAnm(panel.value, 7);
            SetState(4);
            g_AbilityCardManager->Clear(0);
            for (int i = 0; i < offerCount; ++i) {
                int id = offers[i]->id;
                if (offers[i]->allowDuplicates == 0) {
                    g_AbilityCardManager->AddCard(id, 2);
                    NotifyCardUnlock(id, 0);
                }
            }
            g_GameState.run.shopFunds = 0;
        }
        break;
    case 4:
        if (g_HardwareInput.rising & (kInputEnter | kInputShot | kInputBomb)) {
            DeleteCardDescription();
            Finish();
            return kContinue;
        }
        break;
    case 5:
        if (stateTime.current > 30) {
            DeleteCardDescription();
            Finish();
            return kContinue;
        }
        break;
    case 6:
    case 7:
        commandCursor.previous = commandCursor.selected;
        if (MenuPressed(kInputUp)) commandCursor.Move(-1);
        if (MenuPressed(kInputDown)) commandCursor.Move(1);
        if (commandCursor.previous != commandCursor.selected) {
            PlaySound(10, 0);
            InterruptAnm(panel.value, (short)(commandCursor.selected + (state == 7 ? 17 : 7)));
        }
        if (!(g_HardwareInput.rising & (kInputMenu | kInputBomb))) {
            if (!(g_HardwareInput.rising & (kInputEnter | kInputShot))) break;
            if (commandCursor.selected == 0) {
                PlaySound(7, 0);
                SetState(5);
                panel.FindChild(6, 0)->InterruptSelf(6);
                purchasedCard = offers[offerCursor.selected]->id;
                g_AbilityCardManager->AddCard(purchasedCard, 2);
                NotifyCardUnlock(offers[offerCursor.selected]->id, 0);
                int price = CardPrice(offers[offerCursor.selected]->shopTier);
                if (price <= g_GameState.run.shopFunds) {
                    g_GameState.run.shopFunds -= price;
                } else {
                    if (g_GameState.run.SpendPower(price - g_GameState.run.shopFunds) && g_Player != NULL) {
                        g_Player->options.Rebuild(0);
                    }
                    g_GameState.run.shopFunds = 0;
                }
                break;
            }
            if (commandCursor.selected != 1) break;
        }
        PlaySound(9, 0);
        SetState(2);
        InterruptAnm(panel.value, 27);
        ShowCardDescription(offers[offerCursor.selected]->id);
        g_CardDescriptions->UpdateCategoryVisibility(offers[offerCursor.selected]->id, 1);
        break;
    case 8:
        if (g_HardwareInput.rising & 0x801c3) {
            ShowCardDescription(offers[offerCursor.selected]->id);
            g_CardDescriptions->UpdateCategoryVisibility(offers[offerCursor.selected]->id, 1);
            InterruptAnm(panel.value, 27);
            PlaySound(9, 0);
            SetState(2);
        }
        break;
    case 9:
        if (stateTime.current >= 10) {
            DeleteCardDescription();
            Finish();
            return kContinue;
        }
        break;
    }

    Vec3 hiddenPosition = {-900.0f, 900.0f, 0.0f};
    for (int i = 0; i < offerCount; ++i) {
        AnmVm* locked = lockedIcons[i].Resolve();
        if (locked != NULL) {
            Vec3 cardPosition;
            ResolveOrFallback(cardIcons[i])->GetPosition(&cardPosition);
            Vec3 original = locked->position;
            float scale = ResolveOrFallback(cardIcons[i])->scale.x;
            float resolution = 2.0f / g_ResolutionScale;
            cardPosition.x = ((original.x * scale - locked->position.x) + cardPosition.x) * resolution;
            cardPosition.y = ((original.y * scale - locked->position.y) + cardPosition.y) * resolution;
            cardPosition.z = ((original.z * scale - locked->position.z) + cardPosition.z) * resolution;
            locked->inheritedPosition = cardPosition;
            locked->anchorFlags.rotationDirty = 1;
            locked->rotation.z = ResolveOrFallback(cardIcons[i])->rotation.z - 0.3490658402442932f;
            float y = ResolveOrFallback(cardIcons[i])->scale.y;
            float x = ResolveOrFallback(cardIcons[i])->scale.x;
            locked->anchorFlags.scaleDirty = 1;
            locked->scale.x = x;
            locked->scale.y = y;
            if (i < offerCursor.selected - 1 || i > offerCursor.selected + 1) {
                locked->inheritedPosition = hiddenPosition;
            }
        }
    }
    stateTime.TickInline();
    CountDown(animationTime);
    CountDown(inputTime);
    return kContinue;
}

} // namespace th18
