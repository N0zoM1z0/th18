#include "Gui.hpp"

namespace th18 {

extern int g_LifeFragmentInterrupts[]; // 0x004B660C

static inline void InterruptVm(AnmVm* vm, int interrupt)
{
    if (vm->interruptCallback != 0) {
        g_AnmInterruptCallbacks[vm->interruptCallback](vm, interrupt);
    }
    vm->interrupt = interrupt;
}

// 0x00441F10
void Gui::UpdateLives(int lives, int fragments, unsigned int capacity)
{
    if (lifeIcons[0] == NULL) {
        return;
    }
    Vec3 offset = {(float)(int)(7 - capacity) * 28.0f, 0.0f, 0.0f};
    for (int i = 0; i < 7; ++i) {
        lifeIcons[i]->SetInheritedPosition(&offset);
    }
    int i = 0;
    for (; i < lives; ++i) {
        InterruptVm(lifeIcons[i], 2);
    }
    if (i < (int)capacity) {
        InterruptVm(lifeIcons[i], g_LifeFragmentInterrupts[fragments] + 7);
        ++i;
        for (; i < (int)capacity; ++i) {
            InterruptVm(lifeIcons[i], 3);
        }
    }
    for (; (unsigned int)i < 7; ++i) {
        InterruptVm(lifeIcons[i], 5);
    }
}

} // namespace th18
