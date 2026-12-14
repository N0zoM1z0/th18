#include "AnmManager.hpp"

namespace th18 {

extern int g_RenderOriginX; // 0x0056AC80
extern int g_RenderOriginY; // 0x0056AC84

int AnmManager::PrepareWorldMatrix(AnmVm* vm)
{
    if (!(vm->anchorFlagsRaw & 0x10000)) {
        vm->worldMatrix = vm->spriteMatrix;
        vm->worldMatrix._11 *= vm->secondaryScale.x * vm->scale.x;
        vm->worldMatrix._22 *= vm->secondaryScale.y * vm->scale.y;
        vm->anchorFlags.scaleDirty = 0;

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
    matrix._41 += vm->inheritedPosition.x + vm->position.x + vm->positionOffset.x;
    if (vm->renderFlags.coordinateMode && !vm->parent) {
        matrix._41 += (float)g_RenderOriginX * 0.5f;
        matrix._42 += ((float)g_RenderOriginY - 448.0f) * 0.5f;
    }
    matrix._42 += vm->inheritedPosition.y + vm->position.y + vm->positionOffset.y;
    matrix._43 = vm->inheritedPosition.z + vm->position.z + vm->positionOffset.z;
    if (vm->parent && !vm->renderFlags.ignoreParentScale) {
        AnmVm* parent = vm->parent;
        matrix._41 += parent->inheritedPosition.x + parent->position.x + parent->positionOffset.x;
        matrix._42 += parent->inheritedPosition.y + parent->position.y + parent->positionOffset.y;
        matrix._43 += parent->inheritedPosition.z + parent->position.z + parent->positionOffset.z;
    }
    preparedWorld = matrix;
    return 0;
}

} // namespace th18
