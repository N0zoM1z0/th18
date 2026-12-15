#include "AnmManager.hpp"
#include "AnmInstruction.hpp"

namespace th18 {

// The native interrupt scan calls both script accessors out of line.
__declspec(noinline) AnmLoaded* AnmVm::GetLoadedFile()
{
    return g_AnmManager->loaded[anmSlot];
}

__declspec(noinline) AnmInstruction* AnmLoaded::GetScript(int script)
{
    return scripts[script];
}

} // namespace th18
