#include "PlayerOptions.hpp"
#include "PlayerOptionAngles.hpp"
#include "AbilityCards.hpp"
#include "CriticalSections.hpp"
#include "Replay.hpp"

namespace th18 {

extern const int g_MainOptionScripts[4]; // 0x004B7020
extern const int g_SecondaryOptionScripts[4]; // 0x004B7030
extern int g_OptionFormationStarts[4][8]; // 0x004CDB60

namespace {

AnmId CreateOptionVm(AnmLoaded* anm, int script, bool secondary)
{
    EnterLock(kAnmAllocationLock);
    ++anm->numCreated;
    AnmVm* vm = AllocateAnmVm();
    anm->LoadPrototype(vm, script);
    vm->renderFlags.activeScript = 1;
    if (!secondary) {
        vm->renderFlags.coordinateMode = 1;
        vm->renderMode = 14;
    }
    vm->inheritedPosition = {0.0f, 0.0f, 0.0f};
    vm->rotation.z = 0.0f;
    vm->RunScript();
    AnmId id;
    if (secondary) {
        vm->createMode = 2;
        id = InsertWorldVmFront(vm);
    } else {
        vm->createMode = 0;
        id = InsertWorldVm(vm);
    }
    LeaveLock(kAnmAllocationLock);
    return id;
}

inline OptionPosition ToOptionPosition(const Vec2& offset)
{
    return {(int)(offset.x * 128.0f), (int)(offset.y * 128.0f)};
}

} // namespace

void PlayerOptionController::Rebuild(int)
{
    Player& owner = *reinterpret_cast<Player*>(
        reinterpret_cast<unsigned char*>(this) - offsetof(Player, options));
    GameRunState& run = g_GameState.run;
    const int* formation = g_OptionFormationStarts[run.character + run.unknown01C];
    const int count = run.power / run.powerPerLevel;
    owner.optionCount = count;

    if (run.power < run.unknown060) {
        for (PlayerOption& option : mainOptions) {
            InterruptAnm(option.secondaryAnimation.value, 1);
            option.secondaryAnimation.value = 0;
        }
    } else {
        for (int i = 0; i < count; ++i) {
            PlayerOption& option = mainOptions[i];
            option.secondaryAnimation.Delete();
            option.secondaryAnimation = CreateOptionVm(g_Player->anm, g_SecondaryOptionScripts[run.character], true);
            option.secondaryAnimation.Resolve()->inheritedPosition.y = -999.0f;
        }
    }

    if (g_Player->builtOptionCount != count) {
        int i = 0;
        for (; i < count; ++i) {
            PlayerOption& option = mainOptions[i];
            option.animation.Delete();
            option.index = i;
            const int formationIndex = formation[count - 1] + i;
            const PlayerOptionOffsets& offsets = *g_Player->optionOffsets;
            option.normalOffset = ToOptionPosition(offsets.normal[formationIndex]);
            option.focusedOffset = ToOptionPosition(offsets.focused[formationIndex]);
            const OptionPosition& offset = g_Player->focused ? option.focusedOffset : option.normalOffset;
            const OptionPosition& position = g_Player->options.playerPosition;
            option.targetPosition = {position.x + offset.x, position.y + offset.y};
            option.currentPosition = option.targetPosition;

            option.animation = CreateOptionVm(g_Player->anm, g_MainOptionScripts[run.character], false);
            option.animation.Resolve()->inheritedPosition.y = -999.0f;
            option.flags &= ~2u;
            option.state = 2;
            option.transitionFrame = 0;

            if (run.character == 2) {
                const Vec2& orbit = g_Player->optionOffsets->normal[formationIndex];
                option.orbitAngle = NormalizeOptionAngle(orbit.x);
                option.orbitRadius = orbit.y;
                option.updateCallback = &PlayerOption::UpdateOrbit;
            }
        }
        for (; i < 4; ++i) {
            PlayerOption& option = mainOptions[i];
            option.state = 0;
            option.transitionFrame = 0;
            InterruptAnm(option.animation.value, 1);
        }
        owner.builtOptionCount = count;
        g_Player->RequestOptionRefresh(0);
    }
    for (PlayerOption& option : extraOptions) {
        option.flags &= ~2u;
        option.transitionFrame = 0;
        option.state = 0;
    }
    for (AbilityCardNode* card = g_AbilityCardManager->cards.next; card; card = card->next) {
        card->card->Slot18();
    }
}

} // namespace th18
