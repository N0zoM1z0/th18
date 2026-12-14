#include "AnmRenderContext.hpp"
#include "Supervisor.hpp"

namespace th18 {

// 0x0041B3B0: select the game-area viewport of the full-screen camera.
void __stdcall SetGameAreaCamera(void*)
{
    g_Supervisor.activeCamera = &g_Supervisor.cameras[2];
    SetAnmCameraTransforms(&g_Supervisor.cameras[2]);
    g_Supervisor.device->SetViewport(&g_Supervisor.activeCamera->gameViewport);
    AnmManager* manager = g_AnmManager;
    manager->viewportOffset.x = (float)g_Supervisor.activeCamera->clipOffset.x;
    manager->viewportOffset.y = (float)g_Supervisor.activeCamera->clipOffset.y;
    g_Supervisor.activeCameraMode = 2;
}

} // namespace th18
