#include "AnmManager.hpp"
#include "Supervisor.hpp"

namespace th18 {

int AnmManager::CreateRenderTargetTexture(AnmTexture* texture, int width, int height)
{
    texture->flags |= 1;
    g_Supervisor.device->CreateTexture(width, height, 1, D3DUSAGE_RENDERTARGET,
        D3DFMT_A8R8G8B8, D3DPOOL_DEFAULT, &texture->texture, NULL);
    texture->bytesPerPixel = g_Supervisor.presentParameters.BackBufferFormat == D3DFMT_A8R8G8B8 ? 4 : 2;
    return 0;
}

} // namespace th18
