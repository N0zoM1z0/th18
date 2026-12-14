#include "AnmRenderContext.hpp"
#include "Supervisor.hpp"
#include "UpdateRegistry.hpp"
#include <string.h>

namespace th18 {

struct UncoloredScreenVertex {
    float x, y, z, rhw, u, v;
};
static_assert(sizeof(UncoloredScreenVertex) == 24, "Uncolored screen vertex stride");

template<int Layer>
int __fastcall DrawAnmLayer(void* argument)
{
    return static_cast<AnmManager*>(argument)->DrawLayer(Layer);
}

namespace {

inline UpdateFunction* MakeAnmCallback(AnmManager* manager, UpdateCallback callback)
{
    UpdateFunction* update = new UpdateFunction;
    update->flags |= kHeapAllocated | kActive;
    update->function = callback;
    update->onRegistration = NULL;
    update->onCleanup = NULL;
    update->argument = manager;
    return update;
}

__forceinline void RegisterAnmTick(AnmManager* manager, UpdateCallback callback, int priority)
{
    RegisterTick(MakeAnmCallback(manager, callback), priority);
}

__forceinline void RegisterAnmDraw(AnmManager* manager, UpdateCallback callback, int priority)
{
    RegisterDraw(MakeAnmCallback(manager, callback), priority);
}

} // namespace

extern UncoloredScreenVertex g_AnmUncoloredQuad[4]; // 0x005704C0

AnmManager::AnmManager()
{
    // The shipped constructor clears the complete manager after its
    // embedded worker, VM and pool objects have been constructed.
    lastDiscriminator = 0;
    memset(this, 0, sizeof(*this));

    g_AnmUncoloredQuad[0].rhw = g_AnmUncoloredQuad[1].rhw =
        g_AnmUncoloredQuad[2].rhw = g_AnmUncoloredQuad[3].rhw = 1.0f;
    g_AnmUncoloredQuad[0].u = 0.0f;
    g_AnmUncoloredQuad[0].v = 0.0f;
    g_AnmUncoloredQuad[1].u = 1.0f;
    g_AnmUncoloredQuad[1].v = 0.0f;
    g_AnmUncoloredQuad[2].u = 0.0f;
    g_AnmUncoloredQuad[2].v = 1.0f;
    g_AnmUncoloredQuad[3].u = 1.0f;
    g_AnmUncoloredQuad[3].v = 1.0f;

    g_AnmQuad[0].rhw = g_AnmQuad[1].rhw =
        g_AnmQuad[2].rhw = g_AnmQuad[3].rhw = 1.0f;
    g_AnmQuad[0].u = 0.0f;
    g_AnmQuad[0].v = 0.0f;
    g_AnmQuad[1].u = 1.0f;
    g_AnmQuad[1].v = 0.0f;
    g_AnmQuad[2].u = 0.0f;
    g_AnmQuad[2].v = 1.0f;
    g_AnmQuad[3].u = 1.0f;
    g_AnmQuad[3].v = 1.0f;

    worldQuadBuffer = NULL;
    boundTextureId = -1;
    blendCacheWord = 0;
    textureFactor = 1;
    unknown3120E0C = 0xff;
    for (int i = 0; i < 4; ++i) {
        surfaceCopies[i].anmSlot = -1;
    }

    AnmFreeNode* head = &freeListHead;
    head->entry = reinterpret_cast<AnmPoolEntry*>(head);
    head->next = NULL;
    head->previous = NULL;
    head->alternate = NULL;
    for (int i = 0; i < 0x7fff; ++i) {
        AnmPoolEntry* entry = &pool[i];
        entry->vm.Reset();
        entry->vm.poolIndex = i;
        entry->alive = false;
        entry->poolIndex = i;
        AnmFreeNode* node = &entry->freeNode;
        node->entry = entry;
        node->next = NULL;
        node->previous = NULL;
        node->alternate = NULL;
        if (head->next) {
            node->next = head->next;
            head->next->previous = node;
        }
        if (head->alternate) head->alternate = node;
        head->next = node;
        node->previous = head;
    }
    loadState = 0;

    RegisterAnmTick(this, TickAnmWorld, 34); // 0x00488220
    RegisterAnmTick(this, TickAnmOverlay, 11); // 0x00488250
    RegisterAnmDraw(this, DrawAnmLayer<0>, 5); // 0x00487670
    { // 0x00487680
        UpdateFunction* update = new UpdateFunction;
        update->function = DrawAnmLayer<1>;
        update->onRegistration = NULL;
        update->onCleanup = NULL;
        update->flags |= kHeapAllocated | kActive;
        update->argument = this;
        RegisterDraw(update, 7);
    }
    RegisterAnmDraw(this, DrawAnmLayer<2>, 9); // 0x00487690
    RegisterAnmDraw(this, DrawAnmLayer<4>, 11); // 0x004876A0
    RegisterAnmDraw(this, DrawCenteredCamera, 10); // 0x004876B0
    RegisterAnmDraw(this, DrawAnmLayer<5>, 13); // 0x00487770
    RegisterAnmDraw(this, DrawAnmLayer<6>, 16); // 0x00487780
    RegisterAnmDraw(this, DrawAnmLayer<7>, 18); // 0x00487790
    RegisterAnmDraw(this, DrawAnmLayer<8>, 20); // 0x004877A0
    RegisterAnmDraw(this, DrawAnmLayer<9>, 21); // 0x004877B0
    RegisterAnmDraw(this, DrawAnmLayer<10>, 22); // 0x004877C0
    RegisterAnmDraw(this, DrawAnmLayer<11>, 24); // 0x004877D0
    RegisterAnmDraw(this, DrawAnmLayer<12>, 27); // 0x00487840
    RegisterAnmDraw(this, DrawAnmLayer<13>, 28); // 0x004877E0
    RegisterAnmDraw(this, DrawAnmLayer<14>, 31); // 0x004877F0
    RegisterAnmDraw(this, DrawAnmLayer<15>, 32); // 0x00487800
    RegisterAnmDraw(this, DrawAnmLayer<16>, 35); // 0x00487810
    RegisterAnmDraw(this, DrawAnmLayer<17>, 37); // 0x00487820
    RegisterAnmDraw(this, DrawAnmLayer<18>, 40); // 0x00487830
    RegisterAnmDraw(this, DrawAnmLayer<19>, 43); // 0x00487850
    RegisterAnmDraw(this, DrawShiftedLayer20, 46); // 0x00487940
    RegisterAnmDraw(this, DrawAnmLayer<21>, 47); // 0x00487860
    RegisterAnmDraw(this, DrawAnmLayer<22>, 54); // 0x00487870
    RegisterAnmDraw(this, DrawShiftedLayer23, 56); // 0x00487A10
    RegisterAnmDraw(this, DrawAnmLayer<26>, 64); // 0x004878B0
    RegisterAnmDraw(this, DrawAnmLayer<27>, 66); // 0x004878C0
    RegisterAnmDraw(this, DrawAnmLayer<30>, 84); // 0x004878A0
    RegisterAnmDraw(this, DrawAnmLayer<31>, 86); // 0x00487880
    { // 0x00487890
        UpdateFunction* update = new UpdateFunction;
        update->function = DrawAnmLayer<32>;
        update->onRegistration = NULL;
        update->onCleanup = NULL;
        update->flags |= kHeapAllocated | kActive;
        update->argument = this;
        RegisterDraw(update, 89);
    }
    RegisterAnmDraw(this, DrawAnmLayer<25>, 61); // 0x004878D0
    RegisterAnmDraw(this, DrawFullScreenLayer24, 60); // 0x00487AE0
    RegisterAnmDraw(this, DrawGameAreaLayer28, 69); // 0x00487BC0
    RegisterAnmDraw(this, DrawGameAreaLayer29, 71); // 0x00487C50
    RegisterAnmDraw(this, DrawFullScreenLayer37, 57); // 0x00487CE0
    RegisterAnmDraw(this, DrawAnmLayer<38>, 62); // 0x004878E0
    RegisterAnmDraw(this, DrawAnmLayer<39>, 65); // 0x004878F0
    RegisterAnmDraw(this, DrawAnmLayer<40>, 67); // 0x00487900
    RegisterAnmDraw(this, DrawGameAreaLayer41, 68); // 0x00487DB0
    RegisterAnmDraw(this, DrawGameAreaLayer41Again, 70); // 0x00487E40
    RegisterAnmDraw(this, DrawAnmLayer<43>, 85); // 0x00487910
    RegisterAnmDraw(this, DrawAnmLayer<44>, 87); // 0x00487920
    RegisterAnmDraw(this, DrawAnmLayer<45>, 90); // 0x00487930

    g_Supervisor.device->SetVertexShader(NULL);
    unknown3120704 = 0;
}

AnmManager::~AnmManager() noexcept(false)
{
    for (AnmVmNode* node = dynamicList; node;) {
        AnmVmNode* next = node->next;
        ReleaseVm(node->vm);
        node = next;
    }
    for (AnmVmNode* node = secondaryDynamicList; node;) {
        AnmVmNode* next = node->next;
        ReleaseVm(node->vm);
        node = next;
    }
    // The embedded scratch VMs, auxiliary VM, pool and fallback VM
    // are destroyed in reverse construction order by C++.
}

} // namespace th18
