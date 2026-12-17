#include "GameThread.hpp"
#include "PauseSubmenus.hpp"
#include "Replay.hpp"
#include "ScoreFile.hpp"
#include "Gui.hpp"
#include "GuiDialogue.hpp"
#include "Input.hpp"
#include "SoundWave.hpp"
#include "CardShop.hpp"
#include "PlayerOptions.hpp"
#include "TextFormat.hpp"
#include <time.h>
#include <string.h>

namespace th18 {

extern int g_NextGameMode; // 0x004CD5E8
extern unsigned int g_GameExitFlags; // 0x004CD624, provisional name
extern int g_DisplayState; // 0x0056AD00

namespace {

inline CharacterScores& CurrentCharacterScores()
{
    return g_ScoreData->characters[g_GameState.run.character + g_GameState.run.unknown01C];
}

inline void InterruptMenuChild(AnmId& menu, int script, int interrupt)
{
    InterruptAnm(menu.FindChildId(script, 0).value, interrupt);
}

inline void MoveVertical(MenuCursor& cursor)
{
    cursor.previous = cursor.selected;
    if (MenuPressed(kInputUp)) cursor.Move(-1);
    if (MenuPressed(kInputDown)) cursor.Move(1);
}

inline void InterruptSelection(PauseController& pause, int base)
{
    InterruptAnm(pause.menuAnmId.value, (short)(pause.commandCursor.selected + base));
}

inline void DeletePauseAnimation(AnmId& id)
{
    DeleteAnm(id.value);
    id.value = 0;
}

inline void ClearReplaySlots(PauseController& pause)
{
    for (ReplayManager*& slot : pause.replaySlots) {
        ReplayManager* replay = slot;
        delete replay;
        slot = NULL;
    }
}

inline void LoadPlayerName(PauseController& pause)
{
    strcpy(pause.playerName, g_ScoreData->status.name);
    pause.nameLength = 0;
    if (strcmp(pause.playerName, "        ") != 0) {
        pause.nameCursor.Move(-1);
    }
    int length = 8;
    while (length > 0 && pause.playerName[length - 1] == ' ') {
        --length;
    }
    pause.nameLength = length;
}

inline bool ConfirmPressed()
{
    return (g_HardwareInput.rising & (kInputShot | kInputEnter)) != 0;
}

inline bool CancelPressed()
{
    return (g_HardwareInput.rising & (kInputBomb | kInputMenu)) != 0;
}

const char kNameCharacters[] =
    "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+-=.,!?@:;[]()_/{}|~^#$%&*   ";

} // namespace

// Native pause menu state dispatch, 0x00458E40. The subsidiary menus
// remain separate owners with their own update registrations.
void PauseController::UpdateMenu()
{
    switch (substate) {
    case 0:
        if (stateTime.current < 10) return;
        SetSubstate(6);
        commandCursor.count = 7;
        if (g_GameThread->replayPlayback) {
            commandCursor.Disable(2);
            commandCursor.Disable(4);
        }
        if (g_GameState.run.unknown028 > 0) {
            commandCursor.Disable(2);
            InterruptSelection(*this, 7);
            InterruptMenuChild(menuAnmId, 0x79, 5);
            InterruptMenuChild(menuAnmId, 0x80, 5);
            InterruptMenuChild(menuAnmId, 0x8d, 5);
        }
        commandCursor.wrap = 1;
        commandCursor.Select(0);
        InterruptSelection(*this, 7);
        replayEnded = 0;
        return;

    case 1:
        if (stateTime.current < 10) return;
        SetSubstate(6);
        commandCursor.count = 7;
        commandCursor.Disable(4);
        commandCursor.Disable(2);
        commandCursor.Disable(0);
        commandCursor.Disable(3);
        commandCursor.Disable(5);
        commandCursor.wrap = 1;
        commandCursor.Select(1);
        InterruptSelection(*this, 7);
        replayEnded = 1;
        return;

    case 2:
    case 3:
    case 4:
    case 5: {
        if (stateTime.current < 10) return;
        Gui* gui = g_Gui;
        const unsigned int score = g_GameState.run.unknown020;
        gui->displayedScore = score;
        const unsigned int previousHigh = g_GameState.highScore;
        g_GameState.highScore = previousHigh < score ? score : previousHigh;
        const unsigned int mode = g_GameState.mode;
        if (mode != 2) {
            if (mode == 0) {
                const int stage = g_GameState.run.stage;
                if (stage == 7) g_GameState.run.stage = stageCleared ? 9 : stage;
                const int rank = CurrentCharacterScores().InsertCurrentScore();
                const int recordedStage = g_GameState.run.stage;
                if (recordedStage == 9) g_GameState.run.stage = stageCleared ? 7 : recordedStage;
                if (rank >= 0) {
                    commandCursor.count = 25;
                    commandCursor.wrap = 1;
                    commandCursor.Select(rank);
                    nameCursor.Select(0);
                    nameCursor.count = 91;
                    nameCursor.wrap = 1;
                    LoadPlayerName(*this);
                    scoreRegistered = 0;
                    SetSubstate(15);
                    menuAnmId.DisableHierarchy();
                    return;
                }
            } else {
                const int character = g_GameState.run.character + g_GameState.run.unknown01C;
                const unsigned int stageScore = g_GameState.run.unknown020;
                const int stage = g_GameState.run.difficulty * 9 + g_GameState.run.stage;
                CharacterScores::StageScore& record = g_ScoreData->characters[character].stageScores[stage];
                if (record.score < stageScore) record.score = stageScore;
            }
        }
        scoreRegistered = 1;
        goto OpenResultMenu;
    }

    case 6: {
        if (stateTime.current < 2 && paused == 2 && g_GameState.continuesRemaining < 1)
            commandCursor.Disable(0);
        MoveVertical(commandCursor);
        if (commandCursor.selected != commandCursor.previous) {
            InterruptSelection(*this, 7);
            PlaySound(10, 0);
        }
        unsigned int actions = g_HardwareInput.rising;
        if (actions & (kInputShot | kInputEnter)) {
            PlaySound(7, 0);
            int nextSubstate;
            switch (commandCursor.selected) {
            case 0:
                InterruptAnm(captureAnmId.value, 1);
                InterruptAnm(menuAnmId.value, 1);
                nextSubstate = 18;
                break;
            case 1:
                InterruptMenuChild(menuAnmId, 0x78, 6);
                InterruptMenuChild(menuAnmId, 0x7f, 6);
                InterruptMenuChild(menuAnmId, 0x86, 6);
                InterruptMenuChild(menuAnmId, 0x8a, 6);
                InterruptMenuChild(menuAnmId, 0x8c, 6);
                nextSubstate = !g_GameThread->replayPlayback && paused == 1 ? 7 : 18;
                break;
            case 2:
                InterruptMenuChild(menuAnmId, 0x79, 6);
                InterruptMenuChild(menuAnmId, 0x80, 6);
                InterruptMenuChild(menuAnmId, 0x8d, 6);
                nextSubstate = paused == 1 ? 9 : 10;
                break;
            case 3:
                InterruptMenuChild(menuAnmId, 0x7a, 6);
                InterruptMenuChild(menuAnmId, 0x81, 6);
                nextSubstate = 17;
                break;
            case 4:
                InterruptMenuChild(menuAnmId, 0x7b, 6);
                InterruptMenuChild(menuAnmId, 0x82, 6);
                nextSubstate = 14;
                break;
            case 5:
                InterruptMenuChild(menuAnmId, 0x7c, 6);
                InterruptMenuChild(menuAnmId, 0x83, 6);
                nextSubstate = 16;
                break;
            case 6:
                goto ExitSelected;
            default:
                goto ResetCommandTime;
            }
            SetSubstate(nextSubstate);
        ResetCommandTime:
            stateTime.SetFrame(0);
            actions = g_HardwareInput.rising;
        }
        if (!replayEnded) {
            if (actions & kInputReset) {
                if (!commandCursor.IsDisabled(6)) goto ExitSelected;
                actions = g_HardwareInput.rising;
            }
            if (actions & kInputMenu) goto ResumeSelected;
        }
        if (actions & 0x10000) {
            PlaySound(7, 0);
            InterruptMenuChild(menuAnmId, 0x78, 6);
            commandCursor.Select(1);
            SetSubstate(18);
        }
        return;

    ExitSelected:
        PlaySound(7, 0);
        InterruptMenuChild(menuAnmId, 0x7d, 6);
        commandCursor.Select(6);
        if (!g_GameThread->replayPlayback && paused == 1) {
            SetSubstate(7);
        } else {
            DeletePauseAnimation(captureAnmId);
            SetSubstate(18);
        }
        return;
    }

    case 7:
    case 9:
        if (stateTime.current < 20) return;
        if (stateTime.current == 20) {
            commandCursor.Push();
            commandCursor.count = 2;
            commandCursor.wrap = 1;
            commandCursor.Select(1);
            InterruptAnm(menuAnmId.value, 14);
        }
        if (stateTime.current < 30) return;
        if (stateTime.current == 30) InterruptSelection(*this, 15);
        MoveVertical(commandCursor);
        if (commandCursor.previous != commandCursor.selected) {
            InterruptSelection(*this, 15);
            PlaySound(10, 0);
        }
        if (ConfirmPressed()) {
            switch (commandCursor.selected) {
            case 0:
                InterruptMenuChild(menuAnmId, 0x92, 6);
                SetSubstate(substate == 9 ? 10 : 8);
                PlaySound(7, 0);
                break;
            case 1:
                InterruptMenuChild(menuAnmId, 0x93, 6);
                SetSubstate(8);
                PlaySound(9, 0);
                break;
            }
        }
        if (CancelPressed()) {
            PlaySound(9, 0);
            if (commandCursor.selected == 0) {
                commandCursor.Select(1);
                InterruptSelection(*this, 15);
            } else if (commandCursor.selected == 1) {
                InterruptMenuChild(menuAnmId, 0x93, 6);
                SetSubstate(8);
            }
        }
        if ((g_HardwareInput.rising & kInputMenu) && paused == 1) {
        ResumeSelected:
            InterruptAnm(captureAnmId.value, 1);
            InterruptAnm(menuAnmId.value, 1);
            commandCursor.Select(0);
            SetSubstate(18);
        }
        return;

    case 8:
        if (stateTime.current < 20) return;
        if (commandCursor.selected == 0) {
            InterruptAnm(menuAnmId.value, 1);
            commandCursor.Pop();
            SetSubstate(18);
        } else if (commandCursor.selected == 1) {
            commandCursor.Pop();
            if (g_GameState.run.unknown028 > 0) commandCursor.Disable(2);
            InterruptSelection(*this, 7);
            SetSubstate(6);
        }
        return;

    case 10:
        if (stateTime.current < 20) return;
        menuFlags = (menuFlags & ~2u) | 1;
        SetSubstate(11);
        menuAnmId.DisableHierarchy();
        commandCursor.Push();
        commandCursor.count = 25;
        commandCursor.wrap = 1;
        commandCursor.Select(0);
        {
            char filename[64];
            int slotNumber = 1;
            for (ReplayManager*& slot : replaySlots) {
                FormatText(filename, "th18_%.2d.rpy", slotNumber);
                ReplayManager* replay = CreateReplayInspector(filename);
                ++slotNumber;
                slot = replay;
            }
        }
        return;

    case 11: {
        if (stateTime.current < 10) return;
        MoveVertical(commandCursor);
        if (commandCursor.previous != commandCursor.selected) PlaySound(10, 0);
        const unsigned int actions = g_HardwareInput.rising;
        if (actions & (kInputShot | kInputEnter)) {
            menuFlags = (menuFlags & ~1u) | 2;
            SetSubstate(12);
            nameCursor.Select(0);
            const int cleared = stageCleared;
            nameCursor.count = 91;
            nameCursor.wrap = 1;
            if (!cleared || g_GameState.mode != 0) {
                ReplayManager* replay = g_ReplayManager;
                _time64(&replay->dataHeader->timestamp);
                replay->dataHeader->completionStage = g_GameState.run.stage;
            } else {
                FinishReplayMetadata(1);
            }
            LoadPlayerName(*this);
            PlaySound(7, 0);
            return;
        }
        if (!(actions & (kInputBomb | kInputMenu))) return;
        menuFlags &= ~3u;
        commandCursor.Pop();
        const short interrupt = static_cast<short>(commandCursor.selected + 7);
        commandCursor.count = 7;
        commandCursor.wrap = 1;
        InterruptAnm(menuAnmId.value, interrupt);
        ClearReplaySlots(*this);
        if (paused != 1) {
            SetSubstate(6);
            menuAnmId.EnableHierarchy();
            if (g_GameState.mode != 0) {
                commandCursor.Disable(0);
                commandCursor.Disable(4);
            }
        } else {
            SetSubstate(18);
            commandCursor.Select(1);
        }
        PlaySound(9, 0);
        return;
    }

    case 12:
    case 15: {
        if (stateTime.current < 10) return;
        MenuCursor& cursor = nameCursor;
        cursor.previous = cursor.selected;
        if (MenuPressed(kInputUp)) cursor.Move(-13);
        if (MenuPressed(kInputDown)) cursor.Move(13);
        if (MenuPressed(kInputLeft)) cursor.Move(cursor.selected % 13 == 0 ? 12 : -1);
        if (MenuPressed(kInputRight)) cursor.Move(cursor.selected % 13 == 12 ? -12 : 1);
        if (cursor.previous != cursor.selected) PlaySound(10, 0);
        const unsigned int actions = g_HardwareInput.rising;
        if (!(actions & (kInputShot | kInputEnter))) {
            if (actions & (kInputBomb | kInputMenu)) {
                PlaySound(9, 0);
                const int length = nameLength;
                if (length != 0) {
                    const int last = length - 1;
                    nameLength = last;
                    playerName[last] = ' ';
                } else if (substate == 12) {
                    menuFlags = (menuFlags & ~2u) | 1;
                    SetSubstate(11);
                }
            }
            return;
        }

        const int key = cursor.selected;
        if (key < 88) {
            const int length = nameLength;
            const char ch = kNameCharacters[key];
            if (length >= 8) {
                playerName[length - 1] = ch;
                PlaySound(7, 0);
                return;
            }
            playerName[length] = ch;
            goto AppendNameCharacter;
        }
        if (key == 88) {
            const int length = nameLength;
            if (length >= 8) {
                playerName[length - 1] = ' ';
                PlaySound(7, 0);
                return;
            }
            playerName[length] = ' ';
            goto AppendNameCharacter;
        }
        if (key == 89) {
            const int length = nameLength;
            if (length != 0) {
                const int last = length - 1;
                nameLength = last;
                playerName[last] = ' ';
                PlaySound(9, 0);
            }
            return;
        }
        if (key == 90) {
            if (substate == 12) {
                menuFlags = (menuFlags & ~2u) | 1;
                PlaySound(17, 0);
                char filename[64];
                FormatText(filename, "th18_%.2d.rpy", commandCursor.selected + 1);
                ReplayManager* oldReplay = replaySlots[commandCursor.selected];
                delete oldReplay;
                SaveReplay(filename, playerName, 0, 1);
                ReplayManager* savedReplay = CreateReplayInspector(filename);
                replaySlots[commandCursor.selected] = savedReplay;
                SetSubstate(11);
                strcpy(g_ScoreData->status.name, playerName);
                PlaySound(7, 0);
                return;
            }
            PlaySound(7, 0);
            const int difficulty = g_GameState.run.difficulty;
            const int slot = commandCursor.selected;
            const int character = g_GameState.run.character + g_GameState.run.unknown01C;
            strcpy(g_ScoreData->characters[character].scores[difficulty][slot].name, playerName);
            strcpy(g_ScoreData->status.name, playerName);
            goto OpenResultMenu;
        }
        PlaySound(7, 0);
        return;

    AppendNameCharacter:
        ++nameLength;
        if (nameLength >= 8) cursor.Select(90);
        PlaySound(7, 0);
        return;
    }

    case 14: {
        PauseSubmenuA* submenu;
        if (stateTime.current == 20) {
            menuAnmId.DisableHierarchy();
            OpenPauseSubmenuA();
            submenu = g_PauseSubmenuA;
            submenu->slideOffset = 32.0f;
        } else {
            submenu = g_PauseSubmenuA;
        }
        if (submenu && submenu->finished) {
            submenu->Destroy(0);
            SetSubstate(6);
            menuAnmId.EnableHierarchy();
        }
        return;
    }

    case 16: {
        int frame = stateTime.current;
        PauseSubmenuB* submenu;
        if (frame == 20) {
            menuAnmId.DisableHierarchy();
            Vec3 position = {60.0f, 100.0f, 0.0f};
            OpenPauseSubmenuB(&position);
            submenu = g_PauseSubmenuB;
            submenu->fromPause = 1;
            frame = stateTime.current;
        } else {
            submenu = g_PauseSubmenuB;
        }
        if (frame > 20 && !submenu) goto ReturnFromSubmenu;
        return;
    }

    case 17: {
        int frame;
        frame = stateTime.current;
        if (frame == 20) {
            menuAnmId.DisableHierarchy();
            Vec3 position = {448.0f, 100.0f, 0.0f};
            OpenPauseSubmenuC(&position, 0);
            frame = stateTime.current;
        }
        if (frame <= 20 || g_PauseSubmenuC) return;
    ReturnFromSubmenu:
        SetSubstate(6);
        menuAnmId.EnableHierarchy();
        return;
    }

    case 18: {
        if (stateTime.current < 12) return;
        const int resumeState = paused;
        if (resumeState == 1) {
            GameThread* gameThread = g_GameThread;
            if (!gameThread->replayPlayback) {
                const double soundTime = GetSoundTime();
                gameThread = g_GameThread;
                g_GameState.playTimeStart = soundTime;
            }
            gameThread->anmFreezeFlags &= ~0x10u;
            Gui* gui = g_Gui;
            g_AnmGameSpeed = savedGameSpeed;
            if (GuiDialogue* dialogue = gui->dialogue) {
                dialogue->Show();
                gui = g_Gui;
            }
            AnmVm* overlay = g_AnmManager->FindVm(gui->secondaryOverlay.value);
            if (overlay != NULL) {
                overlay->anchorFlags.hierarchyEnabled = 1;
                for (AnmVmNode* child = overlay->childList.next; child; child = child->next) {
                    child->vm->EnableHierarchy();
                }
            }
            g_DisplayState = savedDisplayValue;
        } else if (resumeState == 2 || resumeState == 3) {
            if (!g_GameThread->replayPlayback) g_GameState.playTimeStart = GetSoundTime();
            InterruptAnm(captureAnmId.value, 1);
            InterruptAnm(menuAnmId.value, 1);
            g_AnmGameSpeed = savedGameSpeed;
        }
        switch (commandCursor.selected) {
        case 0:
            if (paused == 1) {
                ResumeSoundEffects();
                g_SoundManager.QueueCommand(7, 0, "UnPause");
                if (CardShop* shop = g_CardShop) {
                    shop->state = 0;
                    shop->stateTime.Reset();
                }
            } else if (paused == 2) {
                if (stageCleared) {
                    goto FinishNormalRun;
                } else if (g_GameState.run.stage == 7) {
                    g_NextGameMode = 14;
                } else {
                    GameRunState& run = g_GameState.run;
                    run.lives = 2;
                    run.lifeFragments = 0;
                    run.SetBombs(3);
                    run.bombFragments = 0;
                    run.SetPower(0);
                    run.AddPower(run.powerPerLevel * 4);
                    g_Player->options.Rebuild(0);
                    const int lifeCapacity = run.lifeCapacity;
                    Gui* lifeGui = g_Gui;
                    const int lifeFragments = run.lifeFragments;
                    const int lives = run.lives;
                    lifeGui->UpdateLives(lives, lifeFragments, lifeCapacity);
                    const int bombCapacity = run.bombCapacity;
                    Gui* bombGui = g_Gui;
                    const int bombFragments = run.bombFragments;
                    const int bombs = run.bombs;
                    bombGui->UpdateBombs(bombs, bombFragments, bombCapacity);
                    int usedContinues = run.unknown028 + 1;
                    run.unknown020 = 0;
                    if (usedContinues >= 10) usedContinues = 9;
                    --g_GameState.continuesRemaining;
                    run.unknown028 = usedContinues;
                    g_GameThread->anmFreezeFlags &= ~0x10u;
                    ResumeSoundEffects();
                    g_SoundManager.QueueCommand(2, -1, savedBgmName);
                    while (g_SoundManager.Tick() != 0) {}
                    const double resumeTime = savedBgmTime;
                    BgmStream* stream = g_SoundManager.stream;
                    stream->SeekSeconds(resumeTime);
                    Gui* gui = g_Gui;
                    g_AnmGameSpeed = savedGameSpeed;
                    if (GuiDialogue* dialogue = gui->dialogue) dialogue->Show();
                    ShowGuiOverlay();
                    g_DisplayState = savedDisplayValue;
                }
            }
            break;
        case 1:
            InterruptAnm(captureAnmId.value, 1);
            InterruptAnm(menuAnmId.value, 1);
            g_NextGameMode = (g_GameExitFlags & 0x800) ? 2 : 4;
            break;
        case 6: {
            DeletePauseAnimation(captureAnmId);
            DeleteAnm(menuAnmId.value);
            const GameThread* gameThread = g_GameThread;
            menuAnmId.value = 0;
            if (!gameThread->replayPlayback) goto FinishNormalRun;
            g_NextGameMode = 11;
            break;
        }
        }
        goto FinishPause;

    FinishNormalRun:
        g_NextGameMode = 10;
    FinishPause:
        SetState(0);
        return;
    }

    default:
        return;
    }

OpenResultMenu:
    SetSubstate(6);
    commandCursor.count = 7;
    commandCursor.wrap = 1;
    if (!(menuFlags & 4) && g_GameState.mode == 0) {
        menuAnmId = frontAnm->CreateOverlayScript(151, 0);
        if (g_GameState.run.unknown028 > 0) commandCursor.Disable(2);
        int selection = 0;
        if (g_GameState.continuesRemaining < 1) {
            commandCursor.Disable(0);
            selection = 1;
        }
        commandCursor.Select(selection);
    } else {
        menuAnmId = frontAnm->CreateOverlayScript(152, 0);
        commandCursor.Disable(0);
        commandCursor.Disable(4);
        commandCursor.Select(0);
        if (!(menuFlags & 4)) commandCursor.Select(6);
    }
    InterruptAndRunAnm(menuAnmId.value, 3);
    InterruptSelection(*this, 7);
}

} // namespace th18
