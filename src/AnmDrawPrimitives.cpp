#include "AnmManager.hpp"
#include "Supervisor.hpp"

namespace th18 {

__declspec(noinline) int AnmManager::DrawTriangleStrip(AnmVm* vm, const SpriteVertex* vertices, int count)
{
    if (!vm->anchorFlags.visible) {
        return -1;
    }
    if (!vm->anchorFlags.hierarchyEnabled) {
        return -1;
    }
    if (!vm->color.alpha) {
        return -1;
    }

    if (pendingSprites != 0) {
        FlushSprites();
    }

    int textureId = g_AnmManager->loaded[vm->spriteAnmSlot]->sprites[vm->spriteId].textureId;
    if (boundTextureId != textureId) {
        boundTextureId = textureId;
        g_Supervisor.device->SetTexture(0, loaded[textureId >> 8]->textures[textureId & 0xff].texture);
    }
    if (vertexMode != 3) {
        g_Supervisor.device->SetFVF(D3DFVF_XYZRHW | D3DFVF_DIFFUSE | D3DFVF_TEX1);
        g_Supervisor.device->SetTextureStageState(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
        g_Supervisor.device->SetTextureStageState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
        vertexMode = 3;
    }
    ApplyRenderState(vm);
    if (g_AnmManager->textureStageMode != 1) {
        g_Supervisor.device->SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
        g_Supervisor.device->SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_MODULATE);
        g_AnmManager->textureStageMode = 1;
    }
    g_Supervisor.device->DrawPrimitiveUP(D3DPT_TRIANGLESTRIP, count - 2, vertices, sizeof(SpriteVertex));
    return 0;
}

__declspec(noinline) int AnmManager::DrawTriangleFan(AnmVm* vm, const SpriteVertex* vertices, int count)
{
    if (pendingSprites != 0) {
        FlushSprites();
    }
    if (vertexMode != 3) {
        g_Supervisor.device->SetFVF(D3DFVF_XYZRHW | D3DFVF_DIFFUSE | D3DFVF_TEX1);
        vertexMode = 3;
    }
    ApplyRenderState(vm);

    int textureId = g_AnmManager->loaded[vm->spriteAnmSlot]->sprites[vm->spriteId].textureId;
    if (boundTextureId != textureId) {
        boundTextureId = textureId;
        IDirect3DDevice9* device = g_Supervisor.device;
        const AnmLoaded* textureFile = loaded[textureId >> 8];
        device->SetTexture(0, textureFile->textures[textureId & 0xff].texture);
    }
    if (g_Supervisor.zWriteEnabled != 0) {
        g_AnmManager->FlushSprites();
        IDirect3DDevice9* device = g_Supervisor.device;
        g_Supervisor.zWriteEnabled = 0;
        device->SetRenderState(D3DRS_ZWRITEENABLE, FALSE);
    }
    if (vertexMode != 1) {
        g_Supervisor.device->SetTextureStageState(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
        g_Supervisor.device->SetTextureStageState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
        vertexMode = 1;
    }
    g_Supervisor.device->DrawPrimitiveUP(D3DPT_TRIANGLEFAN, count - 2, vertices, sizeof(SpriteVertex));
    return 0;
}

} // namespace th18
