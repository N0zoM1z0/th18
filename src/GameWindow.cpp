#include "GameWindow.hpp"

#include <d3dx9.h>
#include <direct.h>
#include <stdio.h>

#include "AnmManager.hpp"
#include "FileStream.hpp"
#include "Supervisor.hpp"

namespace th18 {

// 0x004731B0
void GameWindow::ProcessCaptures()
{
    AnmManager* anm = g_AnmManager;
    for (int i = 0; i < 4; i++) {
        AnmSurfaceCopy* copy = &anm->surfaceCopies[i];
        if (copy->anmSlot < 0) {
            continue;
        }
        if (anm->loaded[copy->anmSlot]->textures[copy->textureIndex].texture != NULL) {
            anm->FlushSprites();
            IDirect3DSurface9* surface;
            if (anm->loaded[copy->anmSlot]->textures[copy->textureIndex].texture->GetSurfaceLevel(0, &surface) == D3D_OK) {
                RECT src;
                RECT dst;
                src.left = copy->srcX;
                src.top = copy->srcY;
                src.right = copy->srcX + copy->srcWidth;
                src.bottom = copy->srcY + copy->srcHeight;
                dst.left = copy->dstX;
                dst.top = copy->dstY;
                dst.right = copy->dstX + copy->dstWidth;
                dst.bottom = copy->dstY + copy->dstHeight;
                if (D3DXLoadSurfaceFromSurface(surface, NULL, &dst, g_Supervisor.backBuffer, NULL, &src,
                                               D3DX_FILTER_POINT, 0) == D3D_OK) {
                    anm->loaded[copy->anmSlot]->textures[copy->textureIndex].texture->AddDirtyRect(NULL);
                }
                surface->Release();
            }
        }
        copy->anmSlot = -1;
    }

    if ((g_Flags004CA21C & 0x40000) && _chdir(g_SaveDirectory) == 0) {
        _mkdir("snapshot");
        char path[MAX_PATH];
        for (int i = 0; i < 10000; i++) {
            sprintf(path, "%ssnapshot\\th18_%.3d.bmp", directoryPrefix, i);
            if (!FileExists(path)) {
                SaveScreenshot(path);
                break;
            }
        }
        _chdir(g_GameDirectory);
    }
}

} // namespace th18
