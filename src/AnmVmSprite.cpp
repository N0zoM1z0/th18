#include "AnmVm.hpp"
#include "AnmManager.hpp"

namespace th18 {

// 0x00488FA0
void AnmVm::SetSprite(int sprite)
{
    AnmLoaded* loaded = g_AnmManager->loaded[anmSlot];
    if (loaded != NULL) {
        loaded->SetSprite(this, sprite);
    }
}

} // namespace th18
