#include "AnmManager.hpp"
#include "AnmInstruction.hpp"

namespace th18 {

AnmLoaded* AnmVm::GetLoadedFile()
{
    return g_AnmManager->loaded[anmSlot];
}

AnmInstruction* AnmLoaded::GetScript(int script)
{
    return scripts[script];
}

} // namespace th18
