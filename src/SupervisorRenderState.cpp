#include "Supervisor.hpp"
#include "AnmManager.hpp"

namespace th18 {

HRESULT Supervisor::EnableFog()
{
    if (fogEnabled != 1) {
        g_AnmManager->FlushSprites();
        fogEnabled = 1;
        return device->SetRenderState(D3DRS_FOGENABLE, TRUE);
    }
    return S_OK;
}

HRESULT Supervisor::DisableFog()
{
    if (fogEnabled != 0) {
        g_AnmManager->FlushSprites();
        fogEnabled = 0;
        return device->SetRenderState(D3DRS_FOGENABLE, FALSE);
    }
    return S_OK;
}

// World strip rendering makes these depth transitions through direct calls.
__declspec(noinline) HRESULT Supervisor::EnableZWrite()
{
    if (zWriteEnabled != 1) {
        g_AnmManager->FlushSprites();
        zWriteEnabled = 1;
        return device->SetRenderState(D3DRS_ZWRITEENABLE, TRUE);
    }
    return S_OK;
}

__declspec(noinline) HRESULT Supervisor::DisableZWrite()
{
    if (zWriteEnabled != 0) {
        g_AnmManager->FlushSprites();
        zWriteEnabled = 0;
        return device->SetRenderState(D3DRS_ZWRITEENABLE, FALSE);
    }
    return S_OK;
}

} // namespace th18
