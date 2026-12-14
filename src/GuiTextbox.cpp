#include "GuiDialogue.hpp"
#include "Gui.hpp"
#include "CriticalSections.hpp"

namespace th18 {

int __fastcall UpdateTextboxCallout(AnmVm* vm); // 0x00441130

// 0x00441130
int __fastcall UpdateTextboxCallout(AnmVm* vm)
{
    GuiDialogue* dialogue = g_Gui->dialogue;
    AnmVm* bubble = dialogue->textbox.FindChild(dialogue->textboxKind + 0xaa, 0);
    if (bubble != NULL) {
        Vec3 pos = {
            bubble->position.x + bubble->inheritedPosition.x + bubble->positionOffset.x,
            bubble->position.y + bubble->inheritedPosition.y + bubble->positionOffset.y,
            bubble->position.z + bubble->inheritedPosition.z + bubble->positionOffset.z
        };
        bubble->TransformPosition(&pos);
        pos.x *= 2.0f / g_ResolutionScale;
        pos.y *= 2.0f / g_ResolutionScale;
        if (dialogue->activeSide == 1) {
            if (bubble->scale.x < 1.0f) {
                pos.x += (bubble->scale.x + 0.125f) * 32.0f - 8.0f;
            } else {
                pos.x += 24.0f;
            }
        } else if (dialogue->activeSide == 0) {
            pos.x -= 36.0f;
        } else if (dialogue->activeSide == 2) {
            pos.x += (bubble->scale.x + 0.125f) * 16.0f - 8.0f;
        }
        vm->inheritedPosition = pos;
    }
    return 0;
}

// 0x004416D0
void GuiDialogue::SetTextbox(float x, float y, float width, int kind)
{
    DeleteAnm(textbox.value);
    textbox.value = 0;
    AnmLoaded* anm = g_Gui->frontAnm;
    Vec3 pos = {x, y, 0.0f};
    EnterLock(kAnmAllocationLock);
    ++anm->numCreated;
    AnmVm* vm = AllocateAnmVm();
    anm->LoadPrototype(vm, kind + 0x112);
    vm->renderFlags.activeScript = 1;
    vm->inheritedPosition = pos;
    vm->rotation.z = 0.0f;
    vm->RunScript();
    vm->createMode = 0;
    AnmId id = InsertWorldVm(vm);
    LeaveLock(kAnmAllocationLock);
    textbox = id;

    AnmManager* manager = g_AnmManager;
    for (int i = 0; ; ++i) {
        if (manager->FindVm(textbox.value) == NULL) {
            textbox.value = 0;
            break;
        }
        AnmVm* root = manager->FindVm(textbox.value);
        if (root == NULL) {
            textbox.value = 0;
        }
        AnmVm* child = root->FindChild(-1, i);
        if (child == NULL) {
            break;
        }
        child->floatVariables[0] = width;
    }
    textboxKind = kind;
}

// 0x00441900
void GuiDialogue::SetTextboxWidth(float width, int)
{
    AnmManager* manager = g_AnmManager;
    for (int i = 0; ; ++i) {
        if (manager->FindVm(textbox.value) == NULL) {
            textbox.value = 0;
            return;
        }
        AnmVm* root = manager->FindVm(textbox.value);
        if (root == NULL) {
            textbox.value = 0;
        }
        AnmVm* child = root->FindChild(-1, i);
        if (child == NULL) {
            return;
        }
        child->floatVariables[0] = width + 16.0f;
    }
}

} // namespace th18
