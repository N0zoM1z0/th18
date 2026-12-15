#include "AnmRenderContext.hpp"
#include <math.h>

namespace th18 {

__declspec(noinline) int __stdcall CalculateProjectedQuad(AnmVm* vm)
{
    float angle = vm->GetRotation()->z;
    float cosine = cosf(angle);
    float sine = sinf(angle);

    const D3DXVECTOR3 origin(0.0f, 0.0f, 0.0f);
    D3DXMATRIX world;
    D3DXMatrixIdentity(&world);
    world._41 = vm->inheritedPosition.x + vm->position.x + vm->positionOffset.x;
    world._42 = vm->inheritedPosition.y + vm->position.y + vm->positionOffset.y;
    world._43 = vm->inheritedPosition.z + vm->position.z + vm->positionOffset.z;
    D3DXVECTOR3 projected, reference;
    const AnmRenderContext* camera = g_AnmRenderContext;
    D3DXVec3Project(&projected, &origin, &camera->projectionViewport,
                    &camera->projection, &camera->view, &world);
    if (projected.z < 0.0f || projected.z > 1.0f) {
        return -1;
    }
    camera = g_AnmRenderContext;
    D3DXVec3Project(&reference, &camera->projectionReference, &camera->projectionViewport,
                    &camera->projection, &camera->view, &world);
    float dx = reference.x - projected.x;
    float dy = reference.y - projected.y;
    float dz = reference.z - projected.z;
    float factor = (float)sqrt((double)(dy * dy + dx * dx + dz * dz)) * 0.5f;
    float width = vm->spriteSize.x * factor * vm->scale.x * vm->secondaryScale.x;
    float height = vm->spriteSize.y * factor * vm->scale.y * vm->secondaryScale.y;
    g_AnmQuad[0].z = g_AnmQuad[1].z = g_AnmQuad[2].z = g_AnmQuad[3].z = projected.z;

    cosine = cosf(angle);
    sine = sinf(angle);
    float left, right, top, bottom;
    switch (vm->anchorFlags.anchorX) {
    case 0: left = -width * 0.5f; right = width * 0.5f; break;
    case 1: left = 0.0f; right = width; break;
    case 2: left = -width; right = 0.0f; break;
    default: left = right = sine; break;
    }
    switch (vm->anchorFlags.anchorY) {
    case 0: top = -height * 0.5f; bottom = height * 0.5f; break;
    case 1: top = 0.0f; bottom = height; break;
    case 2: top = -height; bottom = 0.0f; break;
    default: top = bottom = sine; break;
    }
    g_AnmQuad[0].x = left * cosine - top * sine + projected.x;
    g_AnmQuad[0].y = left * sine + top * cosine + projected.y;
    g_AnmQuad[1].x = right * cosine - top * sine + projected.x;
    g_AnmQuad[1].y = right * sine + top * cosine + projected.y;
    g_AnmQuad[2].x = left * cosine - bottom * sine + projected.x;
    g_AnmQuad[2].y = left * sine + bottom * cosine + projected.y;
    g_AnmQuad[3].x = right * cosine - bottom * sine + projected.x;
    g_AnmQuad[3].y = right * sine + bottom * cosine + projected.y;
    return 0;
}

} // namespace th18
