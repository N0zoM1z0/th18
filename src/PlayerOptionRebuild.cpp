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

__forceinline AnmId CreateOptionVm(AnmLoaded* anm, int script, bool secondary)
{
    EnterLock(kAnmAllocationLock);
    ++anm->numCreated;
    AnmVm* vm = AllocateAnmVm();
    anm->LoadPrototype(vm, script);
    if (secondary) {
        vm->renderFlags.activeScript = 1;
    } else {
        // Publish the active bit and the screen coordinate mode together.
        vm->renderFlagsRaw = (vm->renderFlagsRaw & ~0x00200000u) | 0x00101000u;
    }
    vm->inheritedPosition.x = 0.0f;
    vm->inheritedPosition.y = 0.0f;
    if (!secondary) {
        vm->renderMode = 14;
    }
    vm->inheritedPosition.z = 0.0f;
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
    const unsigned int value = id.value;
    LeaveLock(kAnmAllocationLock);
    return AnmId(value);
}

__forceinline void DeleteOptionVm(AnmManager* manager, AnmId& id)
{
    AnmVm* vm = manager->FindVm(id.value);
    if (vm) {
        const unsigned int flags = vm->renderFlagsRaw;
        if (!(flags & 0x10000000u)) {
            vm->renderFlagsRaw = (flags & ~0x100u) | 0x80u;
            for (AnmVmNode* child = vm->childList.next; child; child = child->next) {
                manager->DeleteVm(child->vm);
            }
        }
    }
    id.value = 0;
}

__forceinline AnmVm* ResolveOptionVm(AnmManager* manager, AnmId& id)
{
    AnmVm* vm = manager->FindVm(id.value);
    if (vm == NULL) id.value = 0;
    return vm;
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

    AnmManager* manager;
    if (run.power < run.unknown060) {
        for (PlayerOption& option : mainOptions) {
            InterruptAnm(option.secondaryAnimation.value, 1);
            option.secondaryAnimation.value = 0;
        }
        manager = g_AnmManager;
    } else {
        manager = g_AnmManager;
        for (int i = 0; i < count; ++i) {
            PlayerOption& option = mainOptions[i];
            DeleteOptionVm(manager, option.secondaryAnimation);
            const int script = g_SecondaryOptionScripts[run.character];
            const AnmId animation = CreateOptionVm(g_Player->anm, script, true);
            manager = g_AnmManager;
            option.secondaryAnimation = animation;
            ResolveOptionVm(manager, option.secondaryAnimation)->inheritedPosition.y = -999.0f;
        }
    }

    Player* player = g_Player;
    if (player->builtOptionCount != count) {
        int i = 0;
        for (; i < count; ++i) {
            PlayerOption& option = mainOptions[i];
            DeleteOptionVm(manager, option.animation);
            option.index = i;
            const int normalIndex = formation[count - 1] + i;
            option.normalOffset = ToOptionPosition(player->optionOffsets->normal[normalIndex]);
            const int focusedIndex = formation[count - 1] + i;
            option.focusedOffset = ToOptionPosition(player->optionOffsets->focused[focusedIndex]);
            const OptionPosition& offset = player->focused ? option.focusedOffset : option.normalOffset;
            const OptionPosition& position = player->options.playerPosition;
            const int targetX = position.x + offset.x;
            const int targetY = position.y + offset.y;
            option.targetPosition.y = targetY;
            option.targetPosition.x = targetX;
            option.currentPosition = option.targetPosition;

            AnmLoaded* anm = player->anm;
            const int script = g_MainOptionScripts[run.character];
            const AnmId animation = CreateOptionVm(anm, script, false);
            manager = g_AnmManager;
            option.animation = animation;
            ResolveOptionVm(manager, option.animation)->inheritedPosition.y = -999.0f;
            option.flags &= ~2u;
            option.state = 2;
            player = g_Player;
            option.transitionFrame = 0;

            if (run.character == 2) {
                const int angleIndex = formation[count - 1] + i;
                option.orbitAngle = NormalizeOptionAngle(player->optionOffsets->normal[angleIndex].x);
                const int radiusIndex = formation[count - 1] + i;
                option.orbitRadius = player->optionOffsets->normal[radiusIndex].y;
                option.updateCallback = &PlayerOption::UpdateOrbit;
            }
        }
        if (i < 4) {
            for (; i < 4; ++i) {
                PlayerOption& option = mainOptions[i];
                const unsigned int animation = option.animation.value;
                option.state = 0;
                option.transitionFrame = 0;
                InterruptAnm(animation, 1);
            }
            player = g_Player;
        }
        owner.builtOptionCount = count;
        player->RequestOptionRefresh(this);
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
