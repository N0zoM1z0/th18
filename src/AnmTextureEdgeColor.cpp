#include "AnmManager.hpp"

namespace th18 {

namespace {

struct Pixel32 {
    unsigned char blue, green, red, alpha;
};

inline void AddColor(const Pixel32& pixel, unsigned int& red, unsigned int& green,
                     unsigned int& blue, unsigned int& count)
{
    if (pixel.alpha) {
        red += pixel.red;
        green += pixel.green;
        blue += pixel.blue;
        ++count;
    }
}

template<unsigned int alphaMask, int redShift, int greenShift,
         unsigned int redMask, unsigned int greenMask, unsigned int blueMask>
inline void AddColor16(unsigned short pixel, unsigned int& red, unsigned int& green,
                       unsigned int& blue, unsigned int& count)
{
    if (pixel & alphaMask) {
        red += (pixel >> redShift) & redMask;
        green += (pixel >> greenShift) & greenMask;
        blue += pixel & blueMask;
        ++count;
    }
}

template<unsigned int alphaMask, int redShift, int greenShift,
         unsigned int redMask, unsigned int greenMask, unsigned int blueMask>
__forceinline void Fill16(const D3DSURFACE_DESC& desc, const D3DLOCKED_RECT& locked)
{
    for (unsigned int y = 0; y < desc.Height; ++y) {
        unsigned short* pixel = reinterpret_cast<unsigned short*>(
            static_cast<char*>(locked.pBits) + locked.Pitch * y);
        for (unsigned int x = 0; x < desc.Width; ++x, ++pixel) {
            unsigned short original = *pixel;
            if (!(original & alphaMask)) {
                unsigned int red = 0, green = 0, blue = 0, count = 0;
                if (x) AddColor16<alphaMask,redShift,greenShift,redMask,greenMask,blueMask>(pixel[-1], red, green, blue, count);
                if (x < desc.Width - 1) AddColor16<alphaMask,redShift,greenShift,redMask,greenMask,blueMask>(pixel[1], red, green, blue, count);
                if (y) AddColor16<alphaMask,redShift,greenShift,redMask,greenMask,blueMask>(pixel[-locked.Pitch / 2], red, green, blue, count);
                if (y < desc.Height - 1) AddColor16<alphaMask,redShift,greenShift,redMask,greenMask,blueMask>(pixel[locked.Pitch / 2], red, green, blue, count);
                if (count > 1) {
                    red /= count;
                    green /= count;
                    blue /= count;
                }
                *pixel = (unsigned short)((original & alphaMask) |
                    ((red & redMask) << redShift) | ((green & greenMask) << greenShift) |
                    (blue & blueMask));
            }
        }
    }
}

} // namespace

// Transparent texels receive the average RGB of their opaque orthogonal
// neighbors, retaining their zero alpha. This avoids colored filtering seams.
void AnmManager::FillTransparentTexturePixels(IDirect3DTexture9* texture)
{
    IDirect3DSurface9* surface = NULL;
    D3DSURFACE_DESC desc;
    D3DLOCKED_RECT locked;
    texture->GetSurfaceLevel(0, &surface);
    surface->GetDesc(&desc);
    surface->LockRect(&locked, NULL, 0);

    switch (desc.Format) {
    case D3DFMT_UNKNOWN:
    case D3DFMT_A8R8G8B8:
        for (unsigned int y = 0; y < desc.Height; ++y) {
            Pixel32* pixel = reinterpret_cast<Pixel32*>(static_cast<char*>(locked.pBits) + locked.Pitch * y);
            for (unsigned int x = 0; x < desc.Width; ++x, ++pixel) {
                if (pixel->alpha == 0) {
                    unsigned int red = 0, green = 0, blue = 0, count = 0;
                    if (x) AddColor(pixel[-1], red, green, blue, count);
                    if (x < desc.Width - 1) AddColor(pixel[1], red, green, blue, count);
                    if (y) AddColor(pixel[-locked.Pitch / 4], red, green, blue, count);
                    if (y < desc.Height - 1) AddColor(pixel[locked.Pitch / 4], red, green, blue, count);
                    if (count > 1) {
                        red /= count;
                        green /= count;
                        blue /= count;
                    }
                    pixel->red = (unsigned char)red;
                    pixel->green = (unsigned char)green;
                    pixel->blue = (unsigned char)blue;
                }
            }
        }
        break;
    case D3DFMT_A1R5G5B5:
        Fill16<0x8000,10,5,31,31,31>(desc, locked);
        break;
    case D3DFMT_A4R4G4B4:
        Fill16<0xf000,8,4,15,15,15>(desc, locked);
        break;
    case D3DFMT_A8R3G3B2:
        Fill16<0xff00,5,2,7,7,3>(desc, locked);
        break;
    }
    surface->UnlockRect();
    surface->Release();
}

} // namespace th18
