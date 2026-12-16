#include "AnmManager.hpp"
#include "Supervisor.hpp"

namespace th18 {

extern int g_AlternateOriginX; // 0x0056ACBC

__declspec(noinline) int AnmManager::DrawWorldStrip(AnmVm* vm, const void* vertices, int count)
{
    unsigned int flags = vm->anchorFlagsRaw;
    if (!(flags & 1)) {
        return -1;
    }
    if (!(flags & 2)) {
        return -1;
    }
    if (pendingSprites != 0) {
        FlushSprites();
        flags = vm->anchorFlagsRaw;
    }

    if (!(flags & 0x2000)) {
        g_Supervisor.EnableZWrite();
    } else {
        g_Supervisor.DisableZWrite();
    }

    D3DXMATRIX& base = vm->spriteMatrix;
    D3DXMatrixIdentity(&base);
    vm->worldMatrix = base;
    vm->worldMatrix._11 *= vm->secondaryScale.x * vm->scale.x;
    vm->worldMatrix._22 *= vm->secondaryScale.y * vm->scale.y;
    vm->anchorFlags.scaleDirty = 0;

    D3DXMATRIX rotation;
    if (vm->rotation.x != 0.0f) {
        D3DXMatrixRotationX(&rotation, vm->rotation.x);
        D3DXMatrixMultiply(&vm->worldMatrix, &vm->worldMatrix, &rotation);
    }
    if (vm->rotation.y != 0.0f) {
        D3DXMatrixRotationY(&rotation, vm->rotation.y);
        D3DXMatrixMultiply(&vm->worldMatrix, &vm->worldMatrix, &rotation);
    }
    if (vm->rotation.z != 0.0f) {
        D3DXMatrixRotationZ(&rotation, vm->rotation.z);
        D3DXMatrixMultiply(&vm->worldMatrix, &vm->worldMatrix, &rotation);
    }
    vm->anchorFlags.rotationDirty = 0;

    D3DXMATRIX world = vm->worldMatrix;
    world._41 = vm->inheritedPosition.x + vm->position.x + vm->positionOffset.x;
    if (vm->renderFlags.coordinateMode && !vm->parent) {
        world._41 = (float)g_AlternateOriginX + world._41;
    }
    const float baseY = vm->inheritedPosition.y + vm->position.y;
    IDirect3DDevice9* device = g_Supervisor.device;
    world._42 = baseY + vm->positionOffset.y;
    world._43 = vm->inheritedPosition.z + vm->position.z + vm->positionOffset.z;
    device->SetTransform(D3DTS_WORLD, &world);

    ApplyRenderState(vm);
    AnmLoadedSprite* sprite = &g_AnmManager->loaded[vm->spriteAnmSlot]->sprites[vm->spriteId];
    const int textureId = sprite->textureId;
    if (boundTextureId != textureId) {
        boundTextureId = textureId;
        IDirect3DDevice9* textureDevice = g_Supervisor.device;
        textureDevice->SetTexture(0, loaded[textureId >> 8]->textures[textureId & 0xff].texture);
    }
    if (boundSprite != sprite || vm->uvScroll.x != 0.0f ||
        vm->uvScale.x != 1.0f || vm->uvScale.y != 1.0f) {
        boundSprite = sprite;
        D3DXMATRIX texture = vm->textureMatrix;
        texture._31 = vm->spriteUvs[0].x + vm->uvScroll.x;
        texture._32 = vm->spriteUvs[0].y + vm->uvScroll.y;
        texture._11 = vm->uvScale.x * texture._11;
        texture._22 = vm->uvScale.y * texture._22;
        g_Supervisor.device->SetTransform(D3DTS_TEXTURE0, &texture);
    }
    if (vertexMode != 5) {
        g_Supervisor.device->SetFVF(D3DFVF_XYZ | D3DFVF_DIFFUSE | D3DFVF_TEX1);
        g_Supervisor.device->SetTextureStageState(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
        g_Supervisor.device->SetTextureStageState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
        vertexMode = 5;
    }
    if (g_AnmManager->textureStageMode != 1) {
        g_Supervisor.device->SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
        g_Supervisor.device->SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_MODULATE);
        g_AnmManager->textureStageMode = 1;
    }
    g_Supervisor.device->DrawPrimitiveUP(D3DPT_TRIANGLESTRIP, count - 2, vertices, 24);
    return 0;
}

} // namespace th18
