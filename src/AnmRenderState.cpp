#include "AnmManager.hpp"
#include "Supervisor.hpp"

namespace th18 {

void AnmManager::ApplyRenderState(AnmVm* vm)
{
    if (blendMode != vm->anchorFlags.blendMode) {
        FlushSprites();
        blendMode = vm->anchorFlags.blendMode;
        g_Supervisor.device->SetRenderState(D3DRS_ALPHATESTENABLE, TRUE);
        g_Supervisor.device->SetRenderState(D3DRS_SEPARATEALPHABLENDENABLE, TRUE);
        g_Supervisor.device->SetRenderState(D3DRS_SRCBLENDALPHA, D3DBLEND_ONE);
        g_Supervisor.device->SetRenderState(D3DRS_DESTBLENDALPHA, D3DBLEND_ZERO);
        g_Supervisor.device->SetRenderState(D3DRS_BLENDOPALPHA, D3DBLENDOP_ADD);

        switch (blendMode) {
        case 0:
            g_Supervisor.device->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA);
            g_Supervisor.device->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA);
            g_Supervisor.device->SetRenderState(D3DRS_BLENDOP, D3DBLENDOP_ADD);
            break;
        case 1:
            g_Supervisor.device->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA);
            g_Supervisor.device->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_ONE);
            g_Supervisor.device->SetRenderState(D3DRS_BLENDOP, D3DBLENDOP_ADD);
            break;
        case 2:
            g_Supervisor.device->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA);
            g_Supervisor.device->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_ONE);
            g_Supervisor.device->SetRenderState(D3DRS_BLENDOP, D3DBLENDOP_REVSUBTRACT);
            break;
        case 3:
            g_Supervisor.device->SetRenderState(D3DRS_ALPHATESTENABLE, FALSE);
            g_Supervisor.device->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_ONE);
            g_Supervisor.device->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_ZERO);
            g_Supervisor.device->SetRenderState(D3DRS_BLENDOP, D3DBLENDOP_ADD);
            break;
        case 4:
            g_Supervisor.device->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_INVDESTCOLOR);
            g_Supervisor.device->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_INVSRCCOLOR);
            g_Supervisor.device->SetRenderState(D3DRS_BLENDOP, D3DBLENDOP_ADD);
            break;
        case 6:
            g_Supervisor.device->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_INVSRCCOLOR);
            g_Supervisor.device->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA);
            g_Supervisor.device->SetRenderState(D3DRS_BLENDOP, D3DBLENDOP_ADD);
            break;
        case 5:
            g_Supervisor.device->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_DESTCOLOR);
            g_Supervisor.device->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_ZERO);
            g_Supervisor.device->SetRenderState(D3DRS_BLENDOP, D3DBLENDOP_ADD);
            break;
        case 7:
            g_Supervisor.device->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_DESTALPHA);
            g_Supervisor.device->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_INVDESTALPHA);
            g_Supervisor.device->SetRenderState(D3DRS_BLENDOP, D3DBLENDOP_ADD);
            break;
        case 8:
            g_Supervisor.device->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA);
            g_Supervisor.device->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_ONE);
            g_Supervisor.device->SetRenderState(D3DRS_BLENDOP, D3DBLENDOP_MIN);
            break;
        case 9:
            g_Supervisor.device->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA);
            g_Supervisor.device->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_ONE);
            g_Supervisor.device->SetRenderState(D3DRS_BLENDOP, D3DBLENDOP_MAX);
            break;
        }
    }

    if (pointFilter != ((vm->renderFlagsRaw >> 13) & 1)) {
        FlushSprites();
        pointFilter = (vm->renderFlagsRaw >> 13) & 1;
        if (pointFilter == 0) {
            g_Supervisor.device->SetSamplerState(0, D3DSAMP_MAGFILTER, D3DTEXF_LINEAR);
            g_Supervisor.device->SetSamplerState(0, D3DSAMP_MINFILTER, D3DTEXF_LINEAR);
        } else {
            g_Supervisor.device->SetSamplerState(0, D3DSAMP_MAGFILTER, D3DTEXF_POINT);
            g_Supervisor.device->SetSamplerState(0, D3DSAMP_MINFILTER, D3DTEXF_POINT);
        }
    }

    if (addressU != ((vm->renderFlagsRaw >> 2) & 3)) {
        FlushSprites();
        addressU = (vm->renderFlagsRaw >> 2) & 3;
        switch (addressU) {
        case 0: g_Supervisor.device->SetSamplerState(0, D3DSAMP_ADDRESSU, D3DTADDRESS_WRAP); break;
        case 1: g_Supervisor.device->SetSamplerState(0, D3DSAMP_ADDRESSU, D3DTADDRESS_CLAMP); break;
        case 2: g_Supervisor.device->SetSamplerState(0, D3DSAMP_ADDRESSU, D3DTADDRESS_MIRROR); break;
        }
    }

    if (addressV != (vm->renderFlagsRaw & 3)) {
        FlushSprites();
        addressV = vm->renderFlagsRaw & 3;
        switch (addressV) {
        case 0: g_Supervisor.device->SetSamplerState(0, D3DSAMP_ADDRESSV, D3DTADDRESS_WRAP); break;
        case 1: g_Supervisor.device->SetSamplerState(0, D3DSAMP_ADDRESSV, D3DTADDRESS_CLAMP); break;
        case 2: g_Supervisor.device->SetSamplerState(0, D3DSAMP_ADDRESSV, D3DTADDRESS_MIRROR); break;
        }
    }
    ++renderStateCalls;
}

} // namespace th18
