#include "AnmRenderContext.hpp"
#include "Supervisor.hpp"

namespace th18 {


namespace {
inline void SetCurrentCamera(int index)
{
    g_Supervisor.activeCamera = &g_Supervisor.cameras[index];
    SetAnmCameraTransforms(&g_Supervisor.cameras[index]);
    g_Supervisor.device->SetViewport(&g_Supervisor.activeCamera->viewport);
    AnmManager* manager = g_AnmManager;
    manager->viewportOffset.x = (float)g_Supervisor.activeCamera->clipOffset.x;
    manager->viewportOffset.y = (float)g_Supervisor.activeCamera->clipOffset.y;
}

inline void PrepareDepthTest(int index)
{
    AnmManager* manager = g_AnmManager;
    g_Supervisor.activeCameraMode = index;
    if (g_Supervisor.zWriteEnabled != 0) {
        manager->FlushSprites();
        g_Supervisor.zWriteEnabled = 0;
        g_Supervisor.device->SetRenderState(D3DRS_ZWRITEENABLE, FALSE);
        manager = g_AnmManager;
    }
    manager->FlushSprites();
    g_Supervisor.device->SetRenderState(D3DRS_ZFUNC, D3DCMP_ALWAYS);
}
}

int __fastcall DrawCenteredCamera(void* argument)
{
    AnmManager* manager = static_cast<AnmManager*>(argument);
    BuildAnmCameraMatrices(&g_Supervisor.cameras[3]);
    SetCurrentCamera(3);
    g_Supervisor.activeCameraMode = 3;
    if (g_Supervisor.fogEnabled != 0) {
        g_AnmManager->FlushSprites();
        g_Supervisor.fogEnabled = 0;
        g_Supervisor.device->SetRenderState(D3DRS_FOGENABLE, FALSE);
    }
    return manager->DrawLayer(3);
}

int __fastcall DrawShiftedLayer20(void* argument)
{
    AnmManager* manager = static_cast<AnmManager*>(argument);
    SetCurrentCamera(1);
    PrepareDepthTest(1);
    return manager->DrawLayer(20);
}

int __fastcall DrawShiftedLayer23(void* argument)
{
    AnmManager* manager = static_cast<AnmManager*>(argument);
    SetCurrentCamera(1);
    PrepareDepthTest(1);
    return manager->DrawLayer(23);
}

int __fastcall DrawFullScreenLayer24(void* argument)
{
    AnmManager* manager = static_cast<AnmManager*>(argument);
    SetCurrentCamera(2);
    PrepareDepthTest(2);
    g_AnmManager->drawOffset.x = 0.0f;
    g_AnmManager->drawOffset.y = 0.0f;
    return manager->DrawLayer(24);
}

int __fastcall DrawFullScreenLayer37(void* argument)
{
    AnmManager* manager = static_cast<AnmManager*>(argument);
    SetCurrentCamera(2);
    PrepareDepthTest(2);
    return manager->DrawLayer(37);
}

int __fastcall DrawGameAreaLayer28(void* argument)
{
    AnmManager* manager = static_cast<AnmManager*>(argument);
    SetGameAreaCamera(manager);
    int result = manager->DrawLayer(28);
    SetCurrentCamera(2);
    g_Supervisor.activeCameraMode = 2;
    return result;
}

int __fastcall DrawGameAreaLayer29(void* argument)
{
    AnmManager* manager = static_cast<AnmManager*>(argument);
    SetGameAreaCamera(manager);
    int result = manager->DrawLayer(29);
    SetCurrentCamera(2);
    g_Supervisor.activeCameraMode = 2;
    return result;
}

int __fastcall DrawGameAreaLayer41(void* argument)
{
    AnmManager* manager = static_cast<AnmManager*>(argument);
    SetGameAreaCamera(manager);
    int result = manager->DrawLayer(41);
    SetCurrentCamera(2);
    g_Supervisor.activeCameraMode = 2;
    return result;
}

int __fastcall DrawGameAreaLayer41Again(void* argument)
{
    AnmManager* manager = static_cast<AnmManager*>(argument);
    SetGameAreaCamera(manager);
    int result = manager->DrawLayer(41);
    SetCurrentCamera(2);
    g_Supervisor.activeCameraMode = 2;
    return result;
}

} // namespace th18
