#include "AnmRenderContext.hpp"
#include "Supervisor.hpp"

namespace th18 {

void __stdcall SetAnmCameraTransforms(const AnmRenderContext* context)
{
    if (g_AnmManager) {
        g_AnmManager->FlushSprites();
    }
    g_Supervisor.device->SetTransform(D3DTS_VIEW, &context->view);
    g_Supervisor.device->SetTransform(D3DTS_PROJECTION, &context->projection);
    if (g_AnmManager) {
        g_AnmManager->drawOffset.x = context->drawOffset.x;
        g_AnmManager->drawOffset.y = context->drawOffset.y;
    }
}

} // namespace th18
