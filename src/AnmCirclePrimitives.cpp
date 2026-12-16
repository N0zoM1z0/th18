#include "AnmColorVertex.hpp"
#include "Supervisor.hpp"

namespace th18 {

namespace {

__forceinline float WrapCircleAngle(float angle)
{
    int attempts = 0;
    while (angle > 3.1415927f) {
        angle -= 6.2831855f;
        if (attempts++ > 32) break;
    }
    while (angle < -3.1415927f) {
        angle += 6.2831855f;
        if (attempts++ > 32) break;
    }
    return angle;
}

__forceinline void SetCircleVertex(AnmColorVertex& vertex, float x, float y, float radius,
                            float angle, D3DCOLOR color, const Vec2& offset)
{
    vertex.SetPolar(angle, radius);
    vertex.position.x += x;
    vertex.position.y += y;
    vertex.z = 0.0f;
    vertex.rhw = 1.0f;
    vertex.color = color;
    vertex.position.x += offset.x;
    vertex.position.y += offset.y;
}

__forceinline void SubmitUntextured(AnmManager* manager, D3DPRIMITIVETYPE type, int primitives)
{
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
    g_Supervisor.device->DrawPrimitiveUP(type, primitives, manager->otherVertices,
                                        sizeof(AnmColorVertex));
}

} // namespace

int AnmManager::DrawCircleFan(float x, float y, float radius, float angle,
                              int segments, D3DCOLOR center, D3DCOLOR edge)
{
    AnmColorVertex* vertices = static_cast<AnmColorVertex*>(otherVertices);
    int bytes = (segments + 2) * sizeof(AnmColorVertex);
    if (reinterpret_cast<unsigned char*>(vertices) + bytes >=
        reinterpret_cast<unsigned char*>(&otherVertices)) {
        return 0;
    }
    FlushSprites();
    vertices->color = center;
    vertices->position.x = x;
    vertices->position.y = y;
    vertices->z = 0.0f;
    vertices->rhw = 1.0f;
    ++vertices;
    float step = 6.2831855f / (float)segments;
    for (int i = 0; i <= segments; ++i) {
        SetCircleVertex(*vertices, x, y, radius, angle, edge, viewportOffset);
        ++vertices;
        angle = WrapCircleAngle(angle + step);
    }
    if (g_Supervisor.zWriteEnabled != 0) {
        g_AnmManager->FlushSprites();
        IDirect3DDevice9* device = g_Supervisor.device;
        g_Supervisor.zWriteEnabled = 0;
        device->SetRenderState(D3DRS_ZWRITEENABLE, FALSE);
    }
    g_AnmManager->FlushSprites();
    g_Supervisor.device->SetRenderState(D3DRS_ZFUNC, D3DCMP_ALWAYS);
    SubmitUntextured(this, D3DPT_TRIANGLEFAN, segments);
    otherVertices = static_cast<unsigned char*>(otherVertices) + bytes;
    ++spriteDrawCalls;
    return 0;
}

int AnmManager::DrawCircleOutline(float x, float y, float radius, float angle,
                                  int segments, D3DCOLOR color)
{
    int bytes = segments * sizeof(AnmColorVertex);
    if (static_cast<unsigned char*>(otherVertices) + bytes + sizeof(AnmColorVertex) >=
        reinterpret_cast<unsigned char*>(&otherVertices)) {
        return 0;
    }
    FlushSprites();
    AnmColorVertex* vertices = static_cast<AnmColorVertex*>(otherVertices);
    float step = 6.2831855f / (float)segments;
    for (int i = 0; i <= segments; ++i) {
        SetCircleVertex(*vertices, x, y, radius, angle, color, viewportOffset);
        ++vertices;
        angle = WrapCircleAngle(angle + step);
    }
    SubmitUntextured(this, D3DPT_LINESTRIP, segments);
    otherVertices = static_cast<unsigned char*>(otherVertices) + bytes + sizeof(AnmColorVertex);
    ++spriteDrawCalls;
    return 0;
}

int AnmManager::DrawCircleBand(float x, float y, float radius, float width,
                               float angle, int segments, D3DCOLOR color)
{
    int bytes = segments * 2 * sizeof(AnmColorVertex);
    if (static_cast<unsigned char*>(otherVertices) + bytes + 2 * sizeof(AnmColorVertex) >=
        reinterpret_cast<unsigned char*>(&otherVertices)) {
        return 0;
    }
    FlushSprites();
    float inner = radius - width * 0.5f;
    float outer = width * 0.5f + radius;
    float step = 6.2831855f / (float)segments;
    AnmColorVertex* vertices = static_cast<AnmColorVertex*>(otherVertices);
    for (int i = 0; i <= segments; ++i) {
        SetCircleVertex(vertices[0], x, y, inner, angle, color, viewportOffset);
        SetCircleVertex(vertices[1], x, y, outer, angle, color, viewportOffset);
        vertices += 2;
        angle = WrapCircleAngle(angle + step);
    }
    SubmitUntextured(this, D3DPT_TRIANGLESTRIP, segments * 2);
    otherVertices = static_cast<unsigned char*>(otherVertices) + bytes + 2 * sizeof(AnmColorVertex);
    ++spriteDrawCalls;
    return 0;
}

} // namespace th18
