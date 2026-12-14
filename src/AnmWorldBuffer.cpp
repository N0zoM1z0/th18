#include "AnmManager.hpp"
#include "Supervisor.hpp"

namespace th18 {

extern AnmWorldColorVertex g_AnmWorldColorQuad[4]; // 0x00570590

namespace {

inline void ShiftQuadX(AnmWorldQuad& quad, float amount)
{
    quad[0].position.x += amount;
    quad[1].position.x += amount;
    quad[2].position.x += amount;
    quad[3].position.x += amount;
}

inline void ShiftQuadY(AnmWorldQuad& quad, float amount)
{
    quad[0].position.y += amount;
    quad[1].position.y += amount;
    quad[2].position.y += amount;
    quad[3].position.y += amount;
}

inline void SubtractQuadX(AnmWorldQuad& quad, float amount)
{
    quad[0].position.x -= amount;
    quad[1].position.x -= amount;
    quad[2].position.x -= amount;
    quad[3].position.x -= amount;
}
inline void SubtractQuadY(AnmWorldQuad& quad, float amount)
{
    quad[0].position.y -= amount;
    quad[1].position.y -= amount;
    quad[2].position.y -= amount;
    quad[3].position.y -= amount;
}

} // namespace

void InitializeWorldQuadBuffer()
{
    AnmManager* manager = g_AnmManager;
    AnmWorldQuad& quad = manager->worldQuad;
    quad[0].position.x = -128.0f;
    quad[0].position.y = -128.0f;
    quad[0].position.z = 0.0f;
    quad[2].position.x = -128.0f;
    quad[3].position.x = 128.0f;
    quad[1].position.x = 128.0f;
    quad[1].position.y = -128.0f;
    quad[3].position.y = 128.0f;
    quad[2].position.y = 128.0f;
    quad[3].position.z = 0.0f;
    quad[2].position.z = 0.0f;
    quad[1].position.z = 0.0f;
    quad[2].u = 0.0f;
    quad[0].u = 0.0f;
    quad[3].u = 1.0f;
    quad[1].u = 1.0f;
    quad[1].v = 0.0f;
    quad[0].v = 0.0f;
    quad[3].v = 1.0f;
    quad[2].v = 1.0f;
    g_AnmWorldColorQuad[0].position = quad[0].position;
    g_AnmWorldColorQuad[1].position = quad[1].position;
    g_AnmWorldColorQuad[2].position = quad[2].position;
    g_AnmWorldColorQuad[3].position = quad[3].position;
    g_AnmWorldColorQuad[0].u = quad[0].u;
    g_AnmWorldColorQuad[0].v = quad[0].v;
    g_AnmWorldColorQuad[1].u = quad[1].u;
    g_AnmWorldColorQuad[1].v = quad[1].v;
    g_AnmWorldColorQuad[2].u = quad[2].u;
    g_AnmWorldColorQuad[2].v = quad[2].v;
    g_AnmWorldColorQuad[3].u = quad[3].u;
    g_AnmWorldColorQuad[3].v = quad[3].v;

    IDirect3DVertexBuffer9** buffer = &manager->worldQuadBuffer;
    g_Supervisor.device->CreateVertexBuffer(9 * sizeof(manager->worldQuad), 0,
        D3DFVF_XYZ | D3DFVF_TEX1, D3DPOOL_MANAGED, buffer, NULL);
    AnmWorldAnmWorldQuad* vertices;
    (*buffer)->Lock(0, 0, reinterpret_cast<void**>(&vertices), 0);
    // The nine entries use row-major anchor IDs. The native construction
    // walks the columns, shifting from centered to top and bottom anchors.
    vertices[0] = quad;
    ShiftQuadY(quad, 128.0f);
    vertices[3] = quad;
    SubtractQuadY(quad, 256.0f);
    vertices[6] = quad;
    ShiftQuadX(quad, 128.0f);
    ShiftQuadY(quad, 128.0f);
    vertices[1] = quad;
    ShiftQuadY(quad, 128.0f);
    vertices[4] = quad;
    SubtractQuadY(quad, 256.0f);
    vertices[7] = quad;
    SubtractQuadX(quad, 256.0f);
    ShiftQuadY(quad, 128.0f);
    vertices[2] = quad;
    ShiftQuadY(quad, 128.0f);
    vertices[5] = quad;
    SubtractQuadY(quad, 256.0f);
    vertices[8] = quad;
    (*buffer)->Unlock();
    g_Supervisor.device->SetStreamSource(0, *buffer, 0, sizeof(AnmWorldQuadVertex));
}

} // namespace th18
