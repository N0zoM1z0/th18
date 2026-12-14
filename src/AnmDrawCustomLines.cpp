#include "AnmManager.hpp"
#include "Supervisor.hpp"
#include "Rng.hpp"
#include <stdlib.h>
#include <string.h>

namespace th18 {

namespace {

struct LineVertex {
    float x, y, z, rhw;
    D3DCOLOR color;
};

struct CustomLineData {
    Vec2 points[64];
    D3DCOLOR colors[64];
    float angle;
    FrameTimer timer;
};

static_assert(sizeof(LineVertex) == 20, "Untextured screen vertex");
static_assert(offsetof(CustomLineData, colors) == 0x200, "Line color table");
static_assert(offsetof(CustomLineData, timer) == 0x304, "Line timer");
static_assert(sizeof(CustomLineData) == 0x318, "Line custom-data extent");

} // namespace

int AnmVm::DrawCustomLines()
{
    CustomLineData* data = static_cast<CustomLineData*>(customData);
    g_AnmManager->ApplyRenderState(this);

    Vec3 center = {
        position.x + inheritedPosition.x + positionOffset.x,
        position.y + inheritedPosition.y + positionOffset.y,
        position.z + inheritedPosition.z + positionOffset.z,
    };
    TransformPosition(&center);
    int count = data->timer.current;
    AnmManager* manager = g_AnmManager;
    LineVertex* vertices = static_cast<LineVertex*>(manager->otherVertices);
    if (vertices + count + 1 >= reinterpret_cast<LineVertex*>(&manager->otherVertices)) {
        return 0;
    }

    manager->FlushSprites();
    for (int i = 0; i < count; ++i) {
        vertices[i].x = center.x + data->points[i].x;
        vertices[i].y = center.y + data->points[i].y;
        vertices[i].z = 0.0f;
        vertices[i].rhw = 1.0f;
        vertices[i].color = data->colors[i];
        vertices[i].x += manager->viewportOffset.x;
        vertices[i].y += manager->viewportOffset.y;
    }

    if (g_AnmManager->textureStageMode != 0) {
        g_Supervisor.device->SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_SELECTARG2);
        g_Supervisor.device->SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_SELECTARG2);
        g_AnmManager->textureStageMode = 0;
    }
    if (manager->vertexMode != 1) {
        g_Supervisor.device->SetTextureStageState(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
        g_Supervisor.device->SetTextureStageState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
        manager->vertexMode = 1;
    }
    g_Supervisor.device->SetFVF(D3DFVF_XYZRHW | D3DFVF_DIFFUSE);
    g_Supervisor.device->DrawPrimitiveUP(D3DPT_LINESTRIP, count - 1,
        manager->otherVertices, sizeof(LineVertex));
    manager->otherVertices = static_cast<LineVertex*>(manager->otherVertices) + count;
    ++manager->spriteDrawCalls;
    return 0;
}

// 0x004062B0. The effect setup callback receives its position in EDX.
int __fastcall InitializeCustomLines(AnmVm* vm, const Vec3* position)
{
    vm->customDataSize = sizeof(CustomLineData);
    CustomLineData* data = static_cast<CustomLineData*>(malloc(sizeof(CustomLineData)));
    vm->customData = data;
    memset(&data->points[1], 0, sizeof(CustomLineData) - sizeof(Vec2));
    data->points[0].x = 0.0f;
    data->points[0].y = 0.0f;
    data->angle = g_EffectsRng.NextSignedFloat() * 3.1415927f;
    data->timer.Set(1);
    int fade = 0;
    for (int i = 0; i < 64; ++i) {
        AnmVm::Color color;
        color.packed = 0xff505050;
        if (i < 8) {
            color.blue = (unsigned char)~(i << 5);
        } else if (i >= 32) {
            color.alpha = (unsigned char)~(fade++ << 4);
        }
        data->colors[i] = color.packed;
    }
    vm->inheritedPosition = *position;
    vm->anchorFlags.blendMode = 0;
    vm->renderMode = 19;
    vm->renderFlags.coordinateMode = 1;
    return 0;
}

} // namespace th18
