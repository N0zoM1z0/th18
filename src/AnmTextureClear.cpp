#include "AnmManager.hpp"
#include <string.h>

namespace th18 {

void AnmTexture::Clear()
{
    IDirect3DSurface9* surface;
    D3DSURFACE_DESC desc;
    D3DLOCKED_RECT locked;
    texture->GetSurfaceLevel(0, &surface);
    surface->GetDesc(&desc);
    surface->LockRect(&locked, NULL, 0);
    memset(locked.pBits, 0, locked.Pitch * desc.Height);
    surface->UnlockRect();
    if (surface) surface->Release();
}

} // namespace th18
