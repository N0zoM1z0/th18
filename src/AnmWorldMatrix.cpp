#include "AnmManager.hpp"

namespace th18 {

extern int g_RenderOriginX; // 0x0056AC80
extern int g_RenderOriginY; // 0x0056AC84

__declspec(noinline) int AnmManager::PrepareWorldMatrix(AnmVm* vm)
{
    const unsigned int flags = vm->anchorFlagsRaw;
    if (!(flags & 0x10000)) {
        vm->worldMatrix = vm->spriteMatrix;
        vm->worldMatrix._11 = (vm->secondaryScale.x * vm->scale.x) * vm->worldMatrix._11;
        vm->worldMatrix._22 = (vm->secondaryScale.y * vm->scale.y) * vm->worldMatrix._22;
        vm->anchorFlagsRaw = flags & ~8u;

        Vec3 rotation = *vm->GetRotation();
        D3DXMATRIX matrix;
        if (rotation.x != 0.0f) {
            D3DXMatrixRotationX(&matrix, rotation.x);
            D3DXMatrixMultiply(&vm->worldMatrix, &vm->worldMatrix, &matrix);
        }
        if (rotation.y != 0.0f) {
            D3DXMatrixRotationY(&matrix, rotation.y);
            D3DXMatrixMultiply(&vm->worldMatrix, &vm->worldMatrix, &matrix);
        }
        if (rotation.z != 0.0f) {
            D3DXMatrixRotationZ(&matrix, rotation.z);
            D3DXMatrixMultiply(&vm->worldMatrix, &vm->worldMatrix, &matrix);
        }
        vm->anchorFlags.rotationDirty = 0;
    }

    D3DXMATRIX matrix = vm->worldMatrix;
    const unsigned int renderFlags = vm->renderFlagsRaw;
    matrix._41 = (vm->inheritedPosition.x + vm->position.x + vm->positionOffset.x) + matrix._41;
    float baseY = matrix._42;
    if ((renderFlags & 0x00300000u) && !vm->parent) {
        matrix._41 += (float)g_RenderOriginX * 0.5f;
        baseY = ((float)g_RenderOriginY - 448.0f) * 0.5f + baseY;
    }
    matrix._42 = (vm->inheritedPosition.y + vm->position.y + vm->positionOffset.y) + baseY;
    matrix._43 = vm->inheritedPosition.z + vm->position.z + vm->positionOffset.z;
    AnmVm* parent = vm->parent;
    if (parent && !(renderFlags & 0x00040000u)) {
        matrix._41 = (parent->inheritedPosition.x + parent->position.x + parent->positionOffset.x) + matrix._41;
        matrix._42 = (parent->inheritedPosition.y + parent->position.y + parent->positionOffset.y) + matrix._42;
        matrix._43 = (parent->inheritedPosition.z + parent->position.z + parent->positionOffset.z) + matrix._43;
    }
    preparedWorld = matrix;
    return 0;
}

} // namespace th18
