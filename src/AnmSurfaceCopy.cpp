#include "AnmManager.hpp"

namespace th18 {

// 0x00487580: unlike the deferred capture path, this copy forces
// the destination's alpha bytes opaque after loading the rectangle.
void __stdcall CopyAnmSurface(int slot, int textureIndex, IDirect3DSurface9* source,
                             const RECT* destination, const RECT* sourceRect, int)
{
    AnmManager* manager = g_AnmManager;
    AnmLoaded** file = &manager->loaded[slot];
    if ((*file)->textures[textureIndex].texture) {
        manager->FlushSprites();
        IDirect3DSurface9* surface;
        if ((*file)->textures[textureIndex].texture->GetSurfaceLevel(0, &surface) == D3D_OK) {
            if (D3DXLoadSurfaceFromSurface(surface, NULL, destination, source, NULL,
                                          sourceRect, D3DX_FILTER_POINT, 0) == D3D_OK) {
                D3DLOCKED_RECT locked;
                surface->LockRect(&locked, destination, 0);
                D3DCOLOR* row = static_cast<D3DCOLOR*>(locked.pBits);
                for (int y = 0; y < destination->right - destination->left; ++y) {
                    for (int x = 0; x < destination->bottom - destination->top; ++x) {
                        reinterpret_cast<unsigned char*>(&row[x])[3] = 255;
                    }
                    row += (unsigned int)locked.Pitch / sizeof(D3DCOLOR);
                }
                surface->UnlockRect();
            }
            surface->Release();
        }
    }
}

} // namespace th18
