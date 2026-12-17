#include "AnmColorVertex.hpp"
#include "Supervisor.hpp"
#include <math.h>

namespace th18 {

namespace {

inline void AnchorEdges(float extent, int anchor, float fallback, float& low, float& high)
{
    switch (anchor) {
    case 0: low = -extent * 0.5f; high = extent * 0.5f; break;
    case 1: low = 0.0f; high = extent; break;
    case 2: low = -extent; high = 0.0f; break;
    default: low = high = fallback; break;
    }
}

__forceinline void RotateVertex(AnmColorVertex& vertex, float x, float y,
                               float localX, float localY, float cosine, float sine)
{
    vertex.position.x = localX * cosine - localY * sine + x;
    vertex.position.y = localX * sine + localY * cosine + y;
}

__forceinline void DrawUntextured(AnmManager* manager, D3DPRIMITIVETYPE type, int primitives, int vertices)
{
    if (g_Supervisor.zWriteEnabled != 0) {
        g_AnmManager->FlushSprites();
        IDirect3DDevice9* device = g_Supervisor.device;
        g_Supervisor.zWriteEnabled = 0;
        device->SetRenderState(D3DRS_ZWRITEENABLE, FALSE);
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
    g_Supervisor.device->DrawPrimitiveUP(type, primitives, manager->otherVertices, sizeof(AnmColorVertex));
    manager->otherVertices = static_cast<AnmColorVertex*>(manager->otherVertices) + vertices;
    ++manager->spriteDrawCalls;
}

inline bool Fits(AnmManager* manager, AnmColorVertex* vertices, int count)
{
    return reinterpret_cast<unsigned char*>(vertices + count) <
        reinterpret_cast<unsigned char*>(&manager->otherVertices);
}

} // namespace

int AnmManager::DrawColoredQuad(float x, float y, float width, float height, float angle,
                                D3DCOLOR first, D3DCOLOR second, int anchorX, int anchorY)
{
    AnmColorVertex* vertices = static_cast<AnmColorVertex*>(otherVertices);
    if (!Fits(this, vertices, 4)) return 0;
    FlushSprites();
    float cosine = cosf(angle), sine = sinf(angle);
    float left, right, top, bottom;
    AnchorEdges(width, anchorX, height, left, right);
    AnchorEdges(height, anchorY, height, top, bottom);
    RotateVertex(vertices[0], x, y, left, top, cosine, sine);
    RotateVertex(vertices[1], x, y, right, top, cosine, sine);
    RotateVertex(vertices[2], x, y, left, bottom, cosine, sine);
    vertices[3].position.x = right * cosine - bottom * sine + x;
    for (int i = 3; i >= 0; --i) vertices[i].z = 0.0f;
    vertices[3].position.y = bottom * cosine + right * sine + y;

    vertices[0].position.x += viewportOffset.x;
    vertices[0].position.y += viewportOffset.y;
    vertices[1].position.x += viewportOffset.x;
    vertices[1].position.y = viewportOffset.y + vertices[1].position.y;
    vertices[2].position.x += viewportOffset.x;
    vertices[2].position.y = viewportOffset.y + vertices[2].position.y;
    vertices[3].position.x += viewportOffset.x;
    const float lastY = vertices[3].position.y + viewportOffset.y;
    for (int i = 3; i >= 0; --i) vertices[i].rhw = 1.0f;
    vertices[3].position.y = lastY;
    vertices[2].color = first;
    vertices[0].color = first;
    vertices[3].color = second;
    vertices[1].color = second;
    DrawUntextured(this, D3DPT_TRIANGLESTRIP, 2, 4);
    return 0;
}

int AnmManager::DrawColoredOutline(float x, float y, float width, float height, float angle,
                                   D3DCOLOR first, D3DCOLOR second, int anchorX, int anchorY)
{
    AnmColorVertex* vertices = static_cast<AnmColorVertex*>(otherVertices);
    if (!Fits(this, vertices, 5)) return 0;
    FlushSprites();
    float cosine = cosf(angle), sine = sinf(angle);
    float left, right, top, bottom;
    AnchorEdges(width, anchorX, height, left, right);
    AnchorEdges(height, anchorY, height, top, bottom);
    RotateVertex(vertices[0], x, y, left, top, cosine, sine);
    RotateVertex(vertices[1], x, y, right, top, cosine, sine);
    RotateVertex(vertices[3], x, y, left, bottom, cosine, sine);
    RotateVertex(vertices[2], x, y, right, bottom, cosine, sine);
    vertices[4].position = vertices[0].position;

    for (int i = 4; i >= 0; --i) vertices[i].z = 0.0f;
    vertices[0].position.x += viewportOffset.x;
    vertices[0].position.y += viewportOffset.y;
    vertices[1].position.x += viewportOffset.x;
    vertices[1].position.y = viewportOffset.y + vertices[1].position.y;
    vertices[2].position.x += viewportOffset.x;
    vertices[2].position.y += viewportOffset.y;
    vertices[3].position.x += viewportOffset.x;
    vertices[3].position.y += viewportOffset.y;
    vertices[4].position.x += viewportOffset.x;
    const float closingY = viewportOffset.y + vertices[4].position.y;
    vertices[4].color = first;
    vertices[3].color = first;
    vertices[0].color = first;
    vertices[4].position.y = closingY;
    for (int i = 4; i >= 0; --i) vertices[i].rhw = 1.0f;
    vertices[2].color = second;
    vertices[1].color = second;
    DrawUntextured(this, D3DPT_LINESTRIP, 4, 5);
    return 0;
}

int AnmManager::DrawColoredTriangle(float x, float y, float width, float height, float angle,
                                    D3DCOLOR first, D3DCOLOR second, int anchorX, int anchorY)
{
    AnmColorVertex* vertices = static_cast<AnmColorVertex*>(otherVertices);
    if (!Fits(this, vertices, 3)) return 0;
    FlushSprites();
    float cosine = cosf(angle), sine = sinf(angle);
    float left, right, top, bottom;
    AnchorEdges(width, anchorX, height, left, right);
    AnchorEdges(height, anchorY, height, top, bottom);
    float middle = height;
    if (anchorY == 0) middle = 0.0f;
    else if (anchorY == 1) middle = height * 0.5f;
    else if (anchorY == 2) middle = top * 0.5f;
    vertices[0].position.x = left * cosine - top * sine + x;
    vertices[0].position.y = top * cosine + left * sine + y;
    RotateVertex(vertices[1], x, y, right, middle, cosine, sine);
    vertices[2].position.x = left * cosine - bottom * sine + x;
    vertices[2].z = 0.0f;
    vertices[1].z = 0.0f;
    vertices[0].z = 0.0f;
    vertices[2].position.y = left * sine + bottom * cosine + y;

    vertices[0].position.x += viewportOffset.x;
    vertices[0].position.y += viewportOffset.y;
    vertices[1].position.x += viewportOffset.x;
    vertices[1].position.y = viewportOffset.y + vertices[1].position.y;
    vertices[2].position.x += viewportOffset.x;
    const float lastY = viewportOffset.y + vertices[2].position.y;
    vertices[2].color = first;
    vertices[0].color = first;
    vertices[2].rhw = 1.0f;
    vertices[1].rhw = 1.0f;
    vertices[2].position.y = lastY;
    vertices[0].rhw = 1.0f;
    vertices[1].color = second;
    DrawUntextured(this, D3DPT_TRIANGLESTRIP, 1, 3);
    return 0;
}

int AnmManager::DrawColoredLine(float x, float y, float width, float angle, D3DCOLOR first,
                                D3DCOLOR second, int anchorX, D3DCOLOR)
{
    AnmColorVertex* vertices = static_cast<AnmColorVertex*>(otherVertices);
    if (!Fits(this, vertices, 2)) return 0;
    FlushSprites();
    float cosine = cosf(angle), sine = sinf(angle);
    float left, right;
    AnchorEdges(width, anchorX, angle, left, right);
    const float firstX = left * cosine - 0.0f * sine + x;
    vertices[0].position.x = firstX;
    const float firstY = left * sine + 0.0f * cosine + y;
    vertices[0].position.y = firstY;
    const float secondX = right * cosine - 0.0f * sine + x;
    vertices[1].position.x = secondX;
    vertices[1].z = 0.0f;
    vertices[0].z = 0.0f;
    const float secondY = right * sine + 0.0f * cosine + y;
    vertices[1].position.y = secondY;

    vertices[0].position.x = viewportOffset.x + firstX;
    vertices[0].position.y = firstY + viewportOffset.y;
    vertices[1].position.x = viewportOffset.x + secondX;
    const float screenY = viewportOffset.y + secondY;
    vertices[0].color = first;
    // The original writes three additional RHW members of the shared
    // scratch buffer, even though the line draw consumes only two vertices.
    for (int i = 4; i >= 2; --i) vertices[i].rhw = 1.0f;
    vertices[1].position.y = screenY;
    vertices[1].rhw = 1.0f;
    vertices[0].rhw = 1.0f;
    vertices[1].color = second;
    DrawUntextured(this, D3DPT_LINESTRIP, 1, 2);
    return 0;
}

} // namespace th18
