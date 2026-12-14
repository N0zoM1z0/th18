#include "AnmManager.hpp"
#include "AnmFileFormat.hpp"
#include <string.h>

namespace th18 {

AnmLoaded* AnmManager::AdvanceFileLoad(AnmLoaded* file)
{
    int step = 0;
    AnmFileEntry* entry = file->anmFile;
    int scriptBase = 0;
    int spriteBase = 0;
    int entryIndex = 0;
    int loadedEntry = 0;
    for (;;) {
        if (step == file->scriptLoadBlocked - 1) {
            if (LoadFileEntry(file, entryIndex, spriteBase, scriptBase, entry) < 0) {
                file->scriptLoadBlocked = 0;
                return NULL;
            }
            loadedEntry = 1;
        }
        spriteBase += entry->spriteCount;
        unsigned int scriptCount = entry->scriptCount;
        ++entryIndex;
        scriptBase += scriptCount;
        if (!entry->nextOffset) break;
        ++step;
        entry = entry->Next();
        if (step == file->scriptLoadBlocked || loadedEntry) {
            ++file->scriptLoadBlocked;
            return file;
        }
    }

    for (int i = 0; i < file->numScripts; ++i) {
        file->prototypes[i].Reset();
        AnmVm* vm = &file->prototypes[i];
        if (!file->scripts[i]) {
            memset(vm, 0, sizeof(*vm));
        } else {
            vm->Reset();
            vm->scriptId = i;
            vm->anmSlot = file->slot;
            vm->spriteAnmSlot = file->slot;
            vm->anchorFlags.unknown11 = 0;
            vm->renderFlags.freezesWithWorld = 0;
            vm->scriptIndex = i;
            vm->renderFlags.freezesAfterFirstRun = 1;
            vm->instructionOffset = 0;
            vm->elapsedTime.Reset();
            vm->scriptTime.Reset();
            vm->anchorFlags.visible = 0;
        }
        file->prototypes[i].scriptTime.SetFrame(-1);
        file->prototypes[i].elapsedTime.SetFrame(-1);
        file->prototypes[i].RunScript();
    }
    file->scriptLoadBlocked = 0;
    return file;
}

} // namespace th18
