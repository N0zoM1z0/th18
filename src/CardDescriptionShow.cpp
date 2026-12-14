#include "CardDescriptions.hpp"

namespace th18 {

// 0x00416C10
void __stdcall ShowCardDescription(int id)
{
    AnmManager* manager = g_AnmManager;
    CardDescriptions* descriptions = g_CardDescriptions;
    for (int i = 0; i < 7; ++i) {
        AnmVm* vm = manager->FindVm(descriptions->textHandles[i].value);
        if (vm != NULL) {
            vm->EnableHierarchy();
        }
    }
    g_CardDescriptions->UpdateCategoryVisibility(id, 0);
}

} // namespace th18
