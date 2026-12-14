// ANM (sprite/animation) manager. Only the members used by maintained source
// are declared; padding names carry their offsets. Layout is provisional.
#pragma once

#include <d3d9.h>
#include "AnmVm.hpp"
#include "WorkerThread.hpp"

namespace th18 {

struct AnmTexture {
    IDirect3DTexture9* texture; // +0x00
    void* fileData; // +0x04
    unsigned int fileSize; // +0x08
    int bytesPerPixel; // +0x0C
    struct AnmFileEntry* entry; // +0x10
    unsigned int flags; // +0x14
    void Clear(); // 0x00489030
};

struct AnmPoolEntry;
struct AnmFreeNode {
    AnmPoolEntry* entry;
    AnmFreeNode* next;
    AnmFreeNode* previous;
    AnmFreeNode* alternate;
};

struct AnmPoolEntry {
    AnmVm vm;
    AnmFreeNode freeNode; // +0x60C
    bool alive;
    unsigned char unknown61D[3];
    int poolIndex;
};
static_assert(sizeof(AnmPoolEntry) == 0x624, "ANM pool stride");
static_assert(offsetof(AnmPoolEntry, alive) == 0x61C, "ANM pool alive offset");

struct AnmId {
    unsigned int value;
    AnmId() : value(0) {}
    explicit AnmId(unsigned int id) : value(id) {}
    AnmId FindChildId(int script, int unused); // 0x00489140
    void Interrupt(int interrupt); // 0x00488E50
    void ReplaceScript(int script); // 0x00488FD0
    void SetColor(D3DCOLOR color); // 0x004892F0
    AnmVm* FindChild(int script, int occurrence); // 0x00489230
    AnmVm* Resolve(); // 0x00488E30
    void EnableHierarchy(); // 0x00488E70
    void DisableHierarchy(); // 0x00488EB0
    void Delete(); // 0x00488F50
    void SetInheritedPosition(const Vec3* position); // 0x00488F70
};

typedef void (__fastcall *AnmInterruptCallback)(AnmVm*, int);

struct AnmLoadedSprite {
    int anmSlot, textureIndex;
    int textureId; // +0x08; ANM slot in the upper bits, entry in the low byte
    float pixelRect[4]; // +0x0C; left, top, right, bottom
    float bitmapHeight, bitmapWidth;
    float uStart, vStart, uEnd, vEnd;
    float spriteHeight, spriteWidth;
    float pixelScaleX, pixelScaleY;
};

struct AnmInstruction;

struct AnmLoaded {
    int slot;
    char filename[256]; // +0x004
    unsigned char unknown104[4];
    struct AnmFileEntry* anmFile; // +0x108
    AnmVm* prototypes; // +0x10C
    int numEntries, numScripts, numSprites; // +0x110
    AnmLoadedSprite* sprites; // +0x11C
    AnmInstruction** scripts; // +0x120
    AnmTexture* textures; // +0x124

    int scriptLoadBlocked; // +0x128
    unsigned char unknown12C[4];
    unsigned int textureBytes; // +0x130
    int numCreated; // +0x134
    void* unknown138; // +0x138
    int Preload(const char* path); // 0x004865B0

    AnmId CreateVm(int script, const Vec3* position, float angle, int layer, int mode, AnmVm** result); // 0x00488770
    AnmId CreateChild(int script, AnmVm* parent, int mode); // 0x004888F0
    AnmId CreateFromVm(int script, AnmVm* source, int unused); // 0x00488A40
    AnmInstruction* GetScript(int script); // 0x0047D8F0
    void InitializeScript(AnmVm* vm, int script); // 0x00477D60
    void RestartPrototype(AnmVm* vm, int unused); // 0x004894E0
    void LoadPrototype(AnmVm* vm, int script); // 0x00407420
    AnmId CreateOverlayAt(int script, const Vec3* position, int unused); // 0x00409670
    AnmId CreateOverlayFrontAt(int script, const Vec3* position, int unused); // 0x00409590
    AnmId CreateOverlayScript(int script, int unused); // 0x00416A10
    AnmId CreateWorldAt(int script, const Vec3* position, float angle, int layer, AnmVm** result); // 0x00413180
    AnmId CreateScript(int script, int layer, AnmVm** result); // 0x00405BF0
    int SetSprite(AnmVm* vm, int sprite); // 0x00477B00
};

// A pending copy of a back-buffer rectangle into an ANM texture.
struct AnmSurfaceCopy {
    int anmSlot;      // +0x00, negative when unused
    int textureIndex; // +0x04
    int srcX, srcY, srcWidth, srcHeight; // +0x08
    int dstX, dstY, dstWidth, dstHeight; // +0x18
};

// Transformed, colored sprite vertex consumed by DrawPrimitiveUP.
struct SpriteVertex {
    float x, y, z, rhw;
    D3DCOLOR diffuse;
    float u, v;
};

// Untransformed world vertices with diffuse color, used by the
// scratch projected quad and 3D strip paths.
struct AnmWorldColorVertex {
    D3DXVECTOR3 position;
    D3DCOLOR color;
    float u, v;
};
static_assert(sizeof(AnmWorldColorVertex) == 24, "World color vertex stride");

struct AnmWorldQuadVertex {
    D3DXVECTOR3 position;
    float u, v;
};
static_assert(sizeof(AnmWorldQuadVertex) == 20, "World quad stride");

struct AnmWorldQuad {
    AnmWorldQuadVertex vertices[4];
    AnmWorldQuadVertex& operator[](int i) { return vertices[i]; }
    const AnmWorldQuadVertex& operator[](int i) const { return vertices[i]; }
};
static_assert(sizeof(AnmWorldQuad) == 80, "World quad extent");

struct AnmManager {
    WorkerThread workerThread; // +0x00
    unsigned char unknown01C[4];
    AnmSurfaceCopy surfaceCopies[4]; // +0x20
    int scriptsInitialized; // +0xC0
    unsigned char unknown00000C4[4];
    int renderStateCalls; // +0xC8
    int spriteDrawCalls; // +0xCC
    Vec2 drawOffset; // +0xD0
    Vec2 viewportOffset; // +0xD8
    int drawnVmCount; // +0xE0
    AnmVm fallbackVm; // +0xE4, used when an animation handle cannot be resolved
    AnmVmNode* dynamicList; // +0x6F0
    AnmVmNode* dynamicListTail; // +0x6F4
    AnmVmNode* secondaryDynamicList; // +0x6F8
    AnmVmNode* secondaryDynamicListTail; // +0x6FC
    AnmPoolEntry pool[0x8000]; // +0x700, slot 0x7FFF denotes dynamic allocation
    int loadState; // +0x3120700
    int unknown3120704;
    unsigned char unknown3120708[0x10];
    AnmFreeNode freeListHead; // +0x3120718
    unsigned char unknown3120728[4];
    AnmLoaded* loaded[33]; // +0x312072C, at least slots 0..32 are used
    D3DXMATRIX preparedWorld; // +0x31207B0
    AnmVm auxiliaryVm; // +0x31207F0
    unsigned char unknown3120DFC[4];
    D3DCOLOR textureFactor; // +0x3120E00
    int boundTextureId; // +0x3120E04
    union {
        unsigned int blendCacheWord;
        struct {
            unsigned char blendMode; // +0x3120E08
            unsigned char unknown3120E09;
            unsigned char vertexMode; // +0x3120E0A
            unsigned char unknown3120E0B;
        };
    };
    unsigned char unknown3120E0C;
    unsigned char unknown3120E0D;
    unsigned char pointFilter; // +0x3120E0E
    unsigned char textureStageMode; // +0x3120E0F
    unsigned char addressU; // +0x3120E10
    unsigned char addressV; // +0x3120E11
    unsigned char unknown3120E12[2];
    AnmLoadedSprite* boundSprite; // +0x3120E14
    IDirect3DVertexBuffer9* worldQuadBuffer; // +0x3120E18
    AnmWorldQuad worldQuad; // +0x3120E1C
    int pendingSprites; // +0x3120E6C
    SpriteVertex spriteBuffer[0x40000]; // +0x3120E70
    SpriteVertex* spriteVertices; // +0x3820E70
    SpriteVertex* batchVertices;  // +0x3820E74
    int pendingOtherPrimitives; // +0x3820E78
    unsigned char otherVertexBuffer[0x140000]; // +0x3820E7C, stride not yet established
    void* otherVertices; // +0x3960E7C
    void* otherBatchVertices; // +0x3960E80
    AnmVm scratchVms[46]; // +0x3960E84; world 0..36, overlay 37..45
    unsigned int lastDiscriminator; // +0x39724AC
    AnmVm::Color tint; // +0x39724B0
    int tintEnabled; // +0x39724B4

    AnmManager(); // 0x00483820
    ~AnmManager() noexcept(false); // 0x00484EB0

    AnmVm* FindVm(unsigned int id); // 0x00488B40
    void QueueVmRelease(AnmVm* vm, AnmVmNode* releaseList); // 0x00488110
    int TickWorld(); // 0x00487ED0
    int TickOverlay(); // 0x00487FE0
    int DrawLayer(int layer); // 0x00488260
    int ReleaseVm(AnmVm* vm); // 0x004885D0
    void DeleteFileVms(AnmLoaded* file); // 0x00488DA0
    void DeleteVm(AnmVm* vm); // 0x00488D50
    void DrawFormattedText(AnmVm* vm, D3DCOLOR color, D3DCOLOR shadow, int fontId,
                  int x, int spacing, const char* format, ...); // 0x00487140
    void DrawTextRight(AnmVm* vm, D3DCOLOR color, D3DCOLOR shadow, int fontId,
                       int spacing, const char* format, ...); // 0x00487270
    void DrawTextCentered(AnmVm* vm, D3DCOLOR color, D3DCOLOR shadow, int fontId,
                          int spacing, const char* format, ...); // 0x004873F0

    AnmLoaded* PreloadFile(int slot, const char* path); // 0x004867E0
    AnmLoaded* LoadFile(int slot, const char* path); // 0x00486880
    AnmLoaded* AdvanceFileLoad(AnmLoaded* file); // 0x00486920
    int LoadFileEntry(AnmLoaded* file, int entryIndex, int spriteBase, int scriptBase, AnmFileEntry* entry); // 0x00486BC0
    void UnloadFile(int slot); // 0x00486FC0
    void FillTransparentTexturePixels(IDirect3DTexture9* texture); // 0x004858E0
    int CreateTextureFromPixels(AnmTexture* texture, const struct AnmTextureData* data,
                                int format, int width, int height); // 0x00486390
    int CreateTextureFromImage(AnmTexture* texture, int format, int unused,
                               unsigned int width, unsigned int height, int x, int y); // 0x00486140
    int CreateRenderTargetTexture(AnmTexture* texture, int width, int height); // 0x00486560
    int DrawVm(AnmVm* vm); // 0x00481210
    // Native draw owners; private LTCG floating argument conventions
    // are still under investigation.
    int DrawProjectedFogQuad(AnmVm* vm); // 0x0047F530
    int DrawWorldQuad(AnmVm* vm); // 0x00480160
    int DrawColoredQuad(float x, float y, float width, float height, float angle,
                         D3DCOLOR first, D3DCOLOR second, int anchorX, int anchorY); // 0x00481D90
    int DrawColoredOutline(float x, float y, float width, float height, float angle,
                            D3DCOLOR first, D3DCOLOR second, int anchorX, int anchorY); // 0x00482170
    int DrawColoredTriangle(float x, float y, float width, float height, float angle,
                             D3DCOLOR first, D3DCOLOR second, int anchorX, int anchorY); // 0x00482810
    int DrawColoredLine(float x, float y, float width, float angle, D3DCOLOR first,
                         D3DCOLOR second, int anchorX, D3DCOLOR unused); // 0x00482590
    int DrawShadowedQuad(float x, float y, float width, float height, float angle,
                          D3DCOLOR first, D3DCOLOR second, int anchorX, int anchorY); // 0x00482B40
    // Native LTCG places center/radius in XMM registers. These are the
    // natural source signatures; isolated probes use the public C++ ABI.
    int DrawCircleFan(float x, float y, float radius, float angle, int segments,
                      D3DCOLOR center, D3DCOLOR edge); // 0x00482C10
    int DrawCircleOutline(float x, float y, float radius, float angle, int segments,
                          D3DCOLOR color); // 0x00482E70
    int DrawCircleBand(float x, float y, float radius, float width, float angle,
                       int segments, D3DCOLOR color); // 0x00483060
    int PrepareWorldMatrix(AnmVm* vm); // 0x0047FEB0
    int DrawWorldStrip(AnmVm* vm, const void* vertices, int count); // 0x00480A50
    int DrawTriangleStrip(AnmVm* vm, const SpriteVertex* vertices, int count); // 0x00480F70
    int DrawTriangleFan(AnmVm* vm, const SpriteVertex* vertices, int count); // 0x004810D0
    int SubmitQuad(AnmVm* vm, unsigned int flags); // 0x0047DCE0
    int QueueSprite(const SpriteVertex* vertices); // 0x0047E800
    void ApplyRenderState(AnmVm* vm); // 0x0047D910
    void FlushSprites(); // 0x0047E730
};

static_assert(offsetof(AnmManager, scratchVms) == 0x3960E84, "World scratch VMs");
static_assert(offsetof(AnmManager, scratchVms) + 37 * sizeof(AnmVm) == 0x396EE40, "Overlay scratch VMs");
static_assert(sizeof(AnmManager) == 0x39724B8, "ANM manager extent");
static_assert(offsetof(AnmManager, auxiliaryVm) == 0x31207F0, "Auxiliary VM");
static_assert(offsetof(AnmManager, worldQuad) == 0x3120E1C, "World quad vertices");
static_assert(offsetof(AnmManager, preparedWorld) == 0x31207B0, "Prepared world matrix");
static_assert(offsetof(AnmManager, boundSprite) == 0x3120E14, "Cached sprite");
static_assert(offsetof(AnmManager, tint) == 0x39724B0, "Render tint");
static_assert(offsetof(AnmManager, boundTextureId) == 0x3120E04, "Cached texture ID");
static_assert(offsetof(AnmManager, blendMode) == 0x3120E08, "Cached blend mode");
static_assert(offsetof(AnmManager, addressV) == 0x3120E11, "Cached V addressing mode");
static_assert(offsetof(AnmManager, fallbackVm) == 0xE4, "ANM fallback VM");
static_assert(offsetof(AnmManager, pool) == 0x700, "ANM pool offset");
static_assert(offsetof(AnmManager, freeListHead) + offsetof(AnmFreeNode, next) == 0x312071C, "ANM free list");
static_assert(offsetof(AnmManager, lastDiscriminator) == 0x39724AC, "ANM generation counter");
static_assert(sizeof(AnmLoaded) == 0x13C, "Loaded ANM file extent");
static_assert(sizeof(AnmTexture) == 0x18, "ANM texture record");
static_assert(offsetof(AnmLoaded, prototypes) == 0x10C, "ANM prototype table");
static_assert(offsetof(AnmLoaded, numCreated) == 0x134, "ANM creation count");
static_assert(offsetof(AnmManager, loaded) == 0x312072C, "ANM loaded files offset");

int __stdcall UpdateTextureImage(AnmTexture* texture, const void* data, unsigned int size, int unused1, int unused2, int unused3); // 0x004860C0

AnmVm* AllocateAnmVm(); // 0x00489320
AnmId __stdcall InsertOverlayVmFront(AnmVm* vm); // 0x00488540
AnmId __stdcall InsertOverlayVm(AnmVm* vm); // 0x00488490
AnmId __stdcall InsertWorldVmFront(AnmVm* vm); // 0x00488400
AnmId __stdcall InsertWorldVm(AnmVm* vm); // 0x00488350
void __stdcall DeleteAnm(unsigned int id); // 0x00488CF0
void __stdcall InterruptAndRunAnm(unsigned int id, int interrupt); // 0x00488C60
void __stdcall InterruptAnm(unsigned int id, int interrupt); // 0x00488BE0
extern AnmInterruptCallback g_AnmInterruptCallbacks[]; // 0x004B4308
void __stdcall CopyAnmSurface(int slot, int textureIndex, IDirect3DSurface9* source,
                             const RECT* destination, const RECT* sourceRect, int unused); // 0x00487580
void InitializeWorldQuadBuffer(); // 0x00485110
int __fastcall TickAnmWorld(void* argument); // 0x00488220
int __fastcall TickAnmOverlay(void* argument); // 0x00488250
void ResetSpriteBatches(); // 0x0047E6E0

extern AnmManager* g_AnmManager; // 0x0051F65C

} // namespace th18
