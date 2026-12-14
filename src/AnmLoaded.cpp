#include "AnmManager.hpp"
#include "AnmVm.hpp"

namespace th18 {

// 0x00477B00
int AnmLoaded::SetSprite(AnmVm* vm, int sprite)
{
    if (anmFile == NULL) {
        return -1;
    }

    vm->spriteId = sprite;
    AnmLoadedSprite* source = &sprites[sprite];
    vm->spriteUvs[0].x = vm->spriteUvs[2].x = source->uStart;
    vm->spriteUvs[1].x = vm->spriteUvs[3].x = source->uEnd;
    vm->spriteUvs[0].y = vm->spriteUvs[1].y = source->vStart;
    vm->spriteUvs[2].y = vm->spriteUvs[3].y = source->vEnd;

    vm->spriteSize.x = source->spriteWidth;
    vm->spriteSize.y = source->spriteHeight;
    D3DXMatrixIdentity(&vm->spriteMatrix);
    D3DXMATRIX* texture = D3DXMatrixIdentity(&vm->textureMatrix);
    vm->spriteMatrix._11 = vm->spriteSize.x / 256.0f;
    vm->spriteMatrix._22 = vm->spriteSize.y / 256.0f;
    texture->_11 = vm->spriteSize.x / source->bitmapWidth * source->pixelScaleX;
    texture->_22 = vm->spriteSize.y / source->bitmapHeight * source->pixelScaleY;
    vm->worldMatrix = vm->spriteMatrix;
    return 0;
}

} // namespace th18
