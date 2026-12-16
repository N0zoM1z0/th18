#include "AnmEffects.hpp"

namespace th18 {

AnmId AnmEffectManager::ApplyEffect(int effect, void* argument, AnmVm* existing)
{
    AnmId id;
    AnmEffectDefinition* definition = &g_AnmEffectDefinitions[effect];
    const short script = definition->script;
    if (script < 0) {
        return id;
    }
    AnmVm* vm = existing;
    if (!vm) {
        id = loaded[definition->anmSlot]->CreateScript(script, -1, NULL);
        if (id.value != 0) {
            vm = g_AnmManager->FindVm(id.value);
        }
        if (!vm) {
            id.value = 0;
        }
    }
    AnmEffectSetup setup = definition->setup;
    if (setup) {
        setup(vm, argument);
    }
    vm->tickCallback = definition->tickCallback;
    vm->drawCallback = definition->drawCallback;
    vm->releaseCallback = definition->releaseCallback;
    vm->interruptCallback = definition->interruptCallback;
    vm->unknown5E4 = definition->unknown5E4;
    vm->unknown5E8 = definition->unknown5E8;
    return id;
}

} // namespace th18
