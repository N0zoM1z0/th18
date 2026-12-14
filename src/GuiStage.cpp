#include "Gui.hpp"

namespace th18 {

extern int g_NextGameMode; // 0x004CD5E8
extern unsigned int g_GameModeFlags; // 0x004CCCC8
extern int g_Chapter; // 0x004CCCE4

struct BossMarkerData {
    unsigned char unknown000[0x58];
    int markerScript0; // +0x58
    unsigned char unknown05C[0x80 - 0x5C];
    int markerScript1; // +0x80
};
extern BossMarkerData* g_StageData; // 0x004CF428

// 0x00441ED0
void ShowStageLogo()
{
    if (g_NextGameMode != 8 && !(g_GameModeFlags & 0x40)) {
        g_Gui->stageLogoAnm->CreateScript(0, -1, NULL);
    }
}

// 0x004422C0
void Gui::ShowBossMarker()
{
    if (g_AnmManager->FindVm(bossMarker.value) == NULL) {
        bossMarker.value = 0;
        int script;
        if (g_Chapter >= 0x29) {
            script = g_StageData->markerScript0;
        } else {
            script = g_StageData->markerScript1;
        }
        if (script >= 0 && script + 0x9a >= 0) {
            bossMarker = frontAnm->CreateScript(script + 0x9a, -1, NULL);
        }
    }
}

} // namespace th18
