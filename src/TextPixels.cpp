#include "TextHelper.hpp"

namespace th18 {

union Argb4444 {
    unsigned short value;
    struct {
        unsigned short blue : 4;
        unsigned short green : 4;
        unsigned short red : 4;
        unsigned short alpha : 4;
    };
};

static_assert(sizeof(Argb4444) == 2, "16-bit pixel layout");

// 0x00470010
bool __stdcall BleedTextColor(unsigned int rows)
{
    switch (g_TextHelper.format) {
    case D3DFMT_A4R4G4B4: {
        Argb4444* pixel = static_cast<Argb4444*>(g_TextHelper.buffer);
        for (unsigned int y = 0; y < rows; ++y) {
            for (unsigned int x = 0; x < (unsigned int)g_TextHelper.width; ++x, ++pixel) {
                if (pixel->value >= 0x1000) {
                    continue;
                }
                unsigned int r = 0, g = 0, b = 0, count = 0;
                if (x != 0 && pixel[-1].value >= 0x1000) {
                    r = pixel[-1].red;
                    g = pixel[-1].green;
                    b = pixel[-1].blue;
                    count = 1;
                }
                if (x < (unsigned int)g_TextHelper.width - 1 && pixel[1].value >= 0x1000) {
                    r += pixel[1].red;
                    g += pixel[1].green;
                    b += pixel[1].blue;
                    ++count;
                }
                if (y != 0) {
                    Argb4444* above = pixel - g_TextHelper.pitch / 2;
                    if (above->value >= 0x1000) {
                        r += above->red;
                        g += above->green;
                        b += above->blue;
                        ++count;
                    }
                }
                if (y < (unsigned int)g_TextHelper.height - 1) {
                    Argb4444* below = pixel + g_TextHelper.pitch / 2;
                    if (below->value >= 0x1000) {
                        r += below->red;
                        g += below->green;
                        b += below->blue;
                        ++count;
                    }
                }
                if (count > 1) {
                    r /= count;
                    g /= count;
                    b /= count;
                }
                pixel->red = r / 2;
                pixel->green = g / 2;
                pixel->blue = b / 2;
            }
        }
        break;
    }
    case D3DFMT_A8R8G8B8: {
        unsigned char* pixel = static_cast<unsigned char*>(g_TextHelper.buffer);
        for (unsigned int y = 0; y < rows; ++y) {
            for (unsigned int x = 0; x < (unsigned int)g_TextHelper.width; ++x, pixel += 4) {
                if (pixel[3] != 0) {
                    continue;
                }
                unsigned int r = 0, g = 0, b = 0, count = 0;
                if (x != 0 && pixel[-1] != 0) {
                    r = pixel[-2];
                    g = pixel[-3];
                    b = pixel[-4];
                    count = 1;
                }
                if (x < (unsigned int)g_TextHelper.width - 1 && pixel[7] != 0) {
                    r += pixel[6];
                    g += pixel[5];
                    b += pixel[4];
                    ++count;
                }
                if (y != 0) {
                    unsigned char* above = pixel - g_TextHelper.pitch / 4 * 4;
                    if (above[3] != 0) {
                        r += above[2];
                        g += above[1];
                        b += above[0];
                        ++count;
                    }
                }
                if (y < (unsigned int)g_TextHelper.height - 1) {
                    unsigned char* below = pixel + g_TextHelper.pitch / 4 * 4;
                    if (below[3] != 0) {
                        r += below[2];
                        g += below[1];
                        b += below[0];
                        ++count;
                    }
                }
                if (count > 1) {
                    r /= count;
                    g /= count;
                    b /= count;
                }
                pixel[1] = (unsigned char)g;
                pixel[2] = (unsigned char)r;
                pixel[0] = (unsigned char)b;
            }
        }
        break;
    }
    }
    return true;
}

struct Argb1555 {
    unsigned short blue : 5;
    unsigned short green : 5;
    unsigned short red : 5;
    unsigned short alpha : 1;
};

// 0x004703A0. Every observed call operates from the first row;
// the second stack slot is unused in the linked original.
bool __stdcall InvertTextAlpha(int rows, int)
{
    const D3DFORMAT format = g_TextHelper.format;
    unsigned char* pixels = static_cast<unsigned char*>(g_TextHelper.buffer);
    int end = g_TextHelper.pitch * rows;
    switch (format) {
    case D3DFMT_A8R8G8B8:
        for (int i = 3; i < end; i += 4) {
            pixels[i] = ~pixels[i];
        }
        break;
    case D3DFMT_A1R5G5B5:
        {
            Argb1555* pixel = reinterpret_cast<Argb1555*>(pixels);
            for (int i = 0; i < end; i += 2, ++pixel) {
                pixel->alpha ^= 1;
                if (!pixel->alpha) {
                    pixel->red = 0;
                    pixel->green = 0;
                    pixel->blue = 0;
                }
            }
        }
        break;
    case D3DFMT_A4R4G4B4:
        for (int i = 1; i < end; i += 2) {
            pixels[i] ^= 0xf0;
            unsigned char alpha = pixels[i] & 0xf0;
            if (alpha != 0 && alpha != 0xf0) {
                pixels[i] |= 0xf0;
            }
        }
        break;
    default:
        return false;
    }
    return true;
}

} // namespace th18
