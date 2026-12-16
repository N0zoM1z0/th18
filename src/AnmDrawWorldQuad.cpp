#include "AnmManager.hpp"
#include "Supervisor.hpp"

namespace th18 {

namespace {
inline unsigned char Modulate(unsigned char value, unsigned char multiplier)
{
    unsigned int product = (unsigned int)value * multiplier >> 7;
    return (unsigned char)(product > 255 ? 255 : product);
}

inline void RotateX(D3DXMATRIX& world, D3DXMATRIX& rotation, float angle)
{
    if (angle != 0.0f) {
        D3DXMatrixRotationX(&rotation, angle);
        D3DXMatrixMultiply(&world, &world, &rotation);
    }
}
inline void RotateY(D3DXMATRIX& world, D3DXMATRIX& rotation, float angle)
{
    if (angle != 0.0f) {
        D3DXMatrixRotationY(&rotation, angle);
        D3DXMatrixMultiply(&world, &world, &rotation);
    }
}
inline void RotateZ(D3DXMATRIX& world, D3DXMATRIX& rotation, float angle)
{
    if (angle != 0.0f) {
        D3DXMatrixRotationZ(&rotation, angle);
        D3DXMatrixMultiply(&world, &world, &rotation);
    }
}
}

__declspec(noinline) int AnmManager::DrawWorldQuad(AnmVm* vm)
{
    unsigned int flags = vm->anchorFlagsRaw;
    if (!(flags & 1)) return -1;
    if (!(flags & 2)) return -1;
    if (!vm->color.alpha) return -1;
    if (pendingSprites) {
        FlushSprites();
        flags = vm->anchorFlagsRaw;
    }
    if (flags & 0x2000) {
        g_Supervisor.DisableZWrite();
    } else {
        g_Supervisor.EnableZWrite();
    }

    if (!(vm->anchorFlagsRaw & 0x10000)) {
        D3DXMATRIX& matrix = vm->worldMatrix;
        matrix = vm->spriteMatrix;
        matrix._11 = vm->secondaryScale.x * vm->scale.x * matrix._11;
        matrix._22 = vm->secondaryScale.y * vm->scale.y * matrix._22;
        vm->anchorFlags.scaleDirty = 0;
        if (vm->renderFlags.resolutionMode == 1) {
            matrix._11 *= g_ResolutionScale;
            matrix._22 *= g_ResolutionScale;
        } else if (vm->renderFlags.resolutionMode == 2) {
            matrix._11 = g_ResolutionScale * 0.5f * matrix._11;
            matrix._22 = g_ResolutionScale * 0.5f * matrix._22;
        }
        Vec3 angles = *vm->GetRotation();
        D3DXMATRIX rotation;
        switch ((vm->renderFlagsRaw >> 4) & 7) {
        case 0:
            RotateX(matrix, rotation, angles.x);
            RotateY(matrix, rotation, angles.y);
            RotateZ(matrix, rotation, angles.z);
            break;
        case 1:
            RotateX(matrix, rotation, angles.x);
            RotateZ(matrix, rotation, angles.z);
            RotateY(matrix, rotation, angles.y);
            break;
        case 2:
            RotateY(matrix, rotation, angles.y);
            RotateX(matrix, rotation, angles.x);
            RotateZ(matrix, rotation, angles.z);
            break;
        case 3:
            RotateY(matrix, rotation, angles.y);
            RotateZ(matrix, rotation, angles.z);
            RotateX(matrix, rotation, angles.x);
            break;
        case 4:
            RotateZ(matrix, rotation, angles.z);
            RotateX(matrix, rotation, angles.x);
            RotateY(matrix, rotation, angles.y);
            break;
        case 5:
            RotateZ(matrix, rotation, angles.z);
            RotateY(matrix, rotation, angles.y);
            RotateX(matrix, rotation, angles.x);
            break;
        }
        vm->anchorFlags.rotationDirty = 0;
    }
    D3DXMATRIX world = vm->worldMatrix;
    world._41 = vm->inheritedPosition.x + vm->position.x + vm->positionOffset.x
        - vm->anchorOffset.x * vm->scale.x * vm->secondaryScale.x;
    world._42 = vm->inheritedPosition.y + vm->position.y + vm->positionOffset.y
        - vm->anchorOffset.y * vm->scale.y * vm->secondaryScale.y;
    Vec3 translation = {world._41, world._42, world._43};
    vm->TransformPosition(&translation);
    world._41 = translation.x;
    world._42 = translation.y;
    ApplyRenderState(vm);
    AnmVm::Color color = (vm->anchorFlagsRaw & 0xe0000) ? vm->secondaryColor : vm->color;
    if (tintEnabled) {
        color.red = Modulate(color.red, tint.red);
        color.green = Modulate(color.green, tint.green);
        color.blue = Modulate(color.blue, tint.blue);
        color.alpha = Modulate(color.alpha, tint.alpha);
    }
    if (textureFactor != color.packed) {
        FlushSprites();
        textureFactor = color.packed;
        g_Supervisor.device->SetRenderState(D3DRS_TEXTUREFACTOR, color.packed);
    }
    const float baseZ = vm->inheritedPosition.z + vm->position.z;
    IDirect3DDevice9* worldDevice = g_Supervisor.device;
    world._43 = baseZ + vm->positionOffset.z;
    worldDevice->SetTransform(D3DTS_WORLD, &world);

    AnmLoadedSprite* sprite = &g_AnmManager->loaded[vm->spriteAnmSlot]->sprites[vm->spriteId];
    if (boundTextureId != sprite->textureId) {
        boundTextureId = sprite->textureId;
        FlushSprites();
        IDirect3DDevice9* textureDevice = g_Supervisor.device;
        const int textureId = boundTextureId;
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
    if (vertexMode != 2) {
        g_Supervisor.device->SetStreamSource(0, worldQuadBuffer, 0, sizeof(AnmWorldQuadVertex));
        g_Supervisor.device->SetFVF(D3DFVF_XYZ | D3DFVF_TEX1);
        g_Supervisor.device->SetTextureStageState(0, D3DTSS_ALPHAARG2, D3DTA_TFACTOR);
        g_Supervisor.device->SetTextureStageState(0, D3DTSS_COLORARG2, D3DTA_TFACTOR);
        vertexMode = 2;
    }
    if (g_AnmManager->textureStageMode != 1) {
        g_Supervisor.device->SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
        g_Supervisor.device->SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_MODULATE);
        g_AnmManager->textureStageMode = 1;
    }
    g_Supervisor.device->DrawPrimitive(D3DPT_TRIANGLESTRIP,
        (vm->anchorFlags.anchorY * 3 + vm->anchorFlags.anchorX) * 4, 2);
    return 0;
}

} // namespace th18
