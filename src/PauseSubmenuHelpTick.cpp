#include "PauseSubmenus.hpp"
#include "Input.hpp"
#include "Sound.hpp"
#include "TextFormat.hpp"
#include <stdlib.h>

namespace th18 {

namespace {

enum HelpState {
    kEnterList,
    kChoosePage,
    kReadPage,
    kUploadPage,
    kViewPage,
    kTurnPage
};

const int kPageCount = 7;
const int kInputDelay = 20;

inline void InterruptHelpList(PauseSubmenuA& menu)
{
    for (int i = 0; i < kPageCount; ++i) {
        InterruptAnm(menu.pageListVms[i].value, 1);
    }
}

inline void BuildHelpList(PauseSubmenuA& menu, const Vec3& position)
{
    for (int i = 0; i < kPageCount; ++i) {
        menu.pageListVms[i] = menu.anm->CreateOverlayAt(i, &position, 0);
        InterruptAndRunAnm(menu.pageListVms[i].value, i == menu.cursor.selected ? 2 : 3);
    }
}

inline void StartHelpPageLoad(PauseSubmenuA& menu)
{
    menu.helpState = kReadPage;
    menu.stateTime.Reset();
    FormatText(menu.pagePath, "help_%.2d.png", menu.cursor.selected + 1);
    StartMenuLoadingThread(LoadPauseHelpPage, nullptr);
    InterruptHelpList(menu);
}

} // namespace

int PauseSubmenuA::Tick()
{
    Vec3 position = {slideOffset, 0.0f, 0.0f};
    switch (state) {
    case 0:
        state = 1;
        break;
    case 1:
        switch (helpState) {
        case kEnterList:
            cursor.count = kPageCount;
            cursor.Select(0);
            cursor.wrap = 1;
            BuildHelpList(*this, position);
            anm->textures[1].Clear();
            helpState = kChoosePage;
            // Native entry immediately checks the timer and input.
            [[fallthrough]];
        case kChoosePage:
            if (stateTime.current < kInputDelay) break;
            cursor.previous = cursor.selected;
            if ((g_HardwareInput.rising | g_HardwareInput.repeat) & kInputUp) cursor.Move(-1);
            if ((g_HardwareInput.rising | g_HardwareInput.repeat) & kInputDown) cursor.Move(1);
            if (cursor.selected != cursor.previous) {
                PlaySound(10, 0);
                for (int i = 0; i < kPageCount; ++i) {
                    InterruptAndRunAnm(pageListVms[i].value, i == cursor.selected ? 2 : 3);
                }
            }
            if (g_HardwareInput.rising & (kInputShot | kInputEnter)) {
                PlaySound(7, 0);
                StartHelpPageLoad(*this);
            } else if (g_HardwareInput.rising & (kInputBomb | kInputMenu)) {
                PlaySound(9, 0);
                InterruptHelpList(*this);
                state = 2;
                helpState = kEnterList;
                if (!(stateTime.flags & 1)) {
                    stateTime.speedIndex = 0;
                    stateTime.flags |= 1;
                }
                stateTime.current = 0;
                stateTime.fraction = 0.0f;
            }
            break;

        case kUploadPage:
            UpdateTextureImage(&anm->textures[1], pageData, pageDataSize, 0, 0, 0);
            if (pageData) free(pageData);
            pageData = nullptr;
            anm->textures[1].texture->PreLoad();
            pageVm = anm->CreateOverlayAt(9, &position, 0);
            helpState = kViewPage;
            stateTime.SetFrame(0);
            [[fallthrough]];
        case kViewPage:
            if (stateTime.current < kInputDelay) break;
            if ((g_HardwareInput.rising & kInputDown) && cursor.selected < kPageCount - 1) {
                helpState = kTurnPage;
                stateTime.SetFrame(0);
                PlaySound(7, 0);
                cursor.Move(1);
                InterruptAndRunAnm(pageVm.value, 7);
                if (stateTime.current >= kInputDelay) StartHelpPageLoad(*this);
            } else if ((g_HardwareInput.rising & kInputUp) && cursor.selected > 0) {
                helpState = kTurnPage;
                stateTime.SetFrame(0);
                PlaySound(7, 0);
                cursor.Move(-1);
                InterruptAndRunAnm(pageVm.value, 8);
                if (stateTime.current >= kInputDelay) StartHelpPageLoad(*this);
            } else if (g_HardwareInput.rising & (kInputShot | kInputBomb | kInputMenu | kInputEnter)) {
                PlaySound(9, 0);
                helpState = kChoosePage;
                stateTime.SetFrame(0);
                InterruptAnm(pageVm.value, 1);
                BuildHelpList(*this, position);
            }
            break;
        case kTurnPage:
            if (stateTime.current >= kInputDelay) StartHelpPageLoad(*this);
            break;
        }
        break;
    case 2:
        if (stateTime.current >= 30) finished = 1;
        break;
    }
    stateTime.TickInline();
    return kContinue;
}

} // namespace th18
