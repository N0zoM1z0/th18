#include "AnmManager.hpp"
#include "Supervisor.hpp"

namespace th18 {

// 0x0047E6E0
void ResetSpriteBatches()
{
    AnmManager* anm = g_AnmManager;
    anm->pendingSprites = 0;
    anm->spriteVertices = anm->spriteBuffer;
    anm->batchVertices = anm->spriteBuffer;
    anm->pendingOtherPrimitives = 0;
    anm->otherVertices = anm->otherVertexBuffer;
    anm->otherBatchVertices = anm->otherVertexBuffer;
}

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

// 0x0047E800
// SubmitQuad calls the batch expansion after applying the render state.
__declspec(noinline) int AnmManager::QueueSprite(const SpriteVertex* vertices)
{
    if (spriteVertices + 6 >= spriteBuffer + 0x40000) {
        return 1;
    }
    spriteVertices[0] = vertices[0];
    spriteVertices[1] = vertices[1];
    spriteVertices[2] = vertices[2];
    spriteVertices[3] = vertices[1];
    spriteVertices[4] = vertices[2];
    spriteVertices[5] = vertices[3];
    spriteVertices += 6;
    pendingSprites++;
    return 0;
}

} // namespace th18
