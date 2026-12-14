#include "AnmManager.hpp"
#include "Supervisor.hpp"

namespace th18 {

// 0x0047E730
void AnmManager::FlushSprites()
{
    if (pendingSprites != 0) {
        if (g_AnmManager->textureStageMode != 1) {
            g_Supervisor.device->SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
            g_Supervisor.device->SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_MODULATE);
            g_AnmManager->textureStageMode = 1;
        }
        g_Supervisor.device->SetTextureStageState(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
        g_Supervisor.device->SetTextureStageState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
        g_Supervisor.device->SetFVF(D3DFVF_XYZRHW | D3DFVF_DIFFUSE | D3DFVF_TEX1);
        IDirect3DDevice9* device = g_Supervisor.device;
        device->DrawPrimitiveUP(D3DPT_TRIANGLELIST, pendingSprites * 2,
                                batchVertices, sizeof(SpriteVertex));
        spriteDrawCalls++;
        batchVertices = spriteVertices;
        pendingSprites = 0;
    }
}

} // namespace th18
