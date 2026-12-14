#include "Supervisor.hpp"

namespace th18 {

extern int g_RenderOriginX;
extern int g_RenderOriginY;
extern int g_DisplayOriginX;
extern int g_DisplayOriginY;

void Supervisor::InitializeCameras()
{
    AnmRenderContext& full = cameras[2];
    full.cameraPosition = D3DXVECTOR3(0.0f, 0.0f, 0.0f);
    full.targetPosition = D3DXVECTOR3(0.0f, 0.0f, 0.0f);
    full.up = D3DXVECTOR3(0.0f, 1.0f, 0.0f);
    full.unknown03C = D3DXVECTOR3(0.0f, 0.0f, 0.0f);
    full.unknown048 = D3DXVECTOR3(0.0f, 0.0f, 0.0f);
    full.fieldOfView = 3.1415927f / 6.0f;
    full.screenWidth = g_RenderOriginX;
    full.screenHeight = g_RenderOriginY;
    full.projectionViewport.X = 0;
    full.projectionViewport.Y = 0;
    full.projectionViewport.Width = g_RenderOriginX;
    full.projectionViewport.Height = g_RenderOriginY;
    full.projectionViewport.MinZ = 0.0f;
    full.projectionViewport.MaxZ = 1.0f;
    full.viewportMode = 2;
    full.viewport = full.projectionViewport;
    full.clipOffset.x = full.clipOffset.y = 0;
    full.viewport.X = 0;
    full.viewport.Y = 0;
    full.viewport.Width = g_RenderOriginX;
    full.viewport.Height = g_RenderOriginY;
    full.gameViewport.X = (int)(g_ResolutionScale * 32.0f);
    full.gameViewport.Y = (int)(g_ResolutionScale * 16.0f);
    full.gameViewport.Width = (int)(g_ResolutionScale * 384.0f);
    full.gameViewport.Height = (int)(g_ResolutionScale * 448.0f);
    BuildAnmCameraMatrices(&full);

    AnmRenderContext& playfield = cameras[0];
    playfield = full;
    playfield.viewportMode = 0;
    playfield.projectionViewport.X = (int)(g_ResolutionScale * 32.0f);
    playfield.projectionViewport.Y = (int)(g_ResolutionScale * 16.0f);
    playfield.projectionViewport.Width = (int)(g_ResolutionScale * 384.0f);
    playfield.projectionViewport.Height = (int)(g_ResolutionScale * 448.0f);
    playfield.clipOffset.x = playfield.clipOffset.y = 0;
    playfield.viewport = playfield.projectionViewport;
    BuildAnmCameraMatrices(&playfield);

    AnmRenderContext& shifted = cameras[1];
    shifted = playfield;
    shifted.viewportMode = 1;
    shifted.projectionViewport.X = (int)(g_ResolutionScale * 128.0f);
    shifted.projectionViewport.Y = (int)(g_ResolutionScale * 16.0f);
    shifted.projectionViewport.Width = (int)(g_ResolutionScale * 384.0f);
    shifted.projectionViewport.Height = (int)(g_ResolutionScale * 448.0f);
    shifted.clipOffset.x = shifted.clipOffset.y = 0;
    shifted.viewport = shifted.projectionViewport;
    BuildAnmCameraMatrices(&shifted);

    AnmRenderContext& centered = cameras[3];
    centered = playfield;
    centered.viewportMode = 3;
    centered.projectionViewport.X = (int)(((float)g_RenderOriginX - 408.0f) * 0.5f);
    centered.projectionViewport.Y = (int)(((float)g_RenderOriginY - 472.0f) * 0.5f);
    centered.projectionViewport.Width = 408;
    centered.projectionViewport.Height = 472;
    centered.clipOffset.x = centered.clipOffset.y = 0;
    centered.viewport = centered.projectionViewport;
    BuildAnmCameraMatrices(&centered);
    g_DisplayOriginX = g_RenderOriginX / 2;
    g_DisplayOriginY = (int)(g_ResolutionScale * 16.0f);
}

} // namespace th18
