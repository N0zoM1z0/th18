#include "TextHelper.hpp"

#include <string.h>

namespace th18 {

TextFormatInfo g_TextFormatInfo[7] = {
    {D3DFMT_X8R8G8B8, 32, 0, 0x00ff0000, 0x0000ff00, 0x000000ff},
    {D3DFMT_A8R8G8B8, 32, 0xff000000, 0x00ff0000, 0x0000ff00, 0x000000ff},
    {D3DFMT_X1R5G5B5, 16, 0, 0x7c00, 0x03e0, 0x001f},
    {D3DFMT_R5G6B5, 16, 0, 0xf800, 0x07e0, 0x001f},
    {D3DFMT_A1R5G5B5, 16, 0x8000, 0x7c00, 0x03e0, 0x001f},
    {D3DFMT_A4R4G4B4, 16, 0xf000, 0x0f00, 0x00f0, 0x000f},
    {(D3DFORMAT)-1, 0, 0, 0, 0, 0}
};

// 0x0046FE00
bool TextHelper::ReleaseBuffer()
{
    if (dc != NULL) {
        SelectObject(dc, oldBitmap);
        DeleteDC(dc);
        DeleteObject(bitmap);
        format = (D3DFORMAT)-1;
        width = 0;
        height = 0;
        dc = NULL;
        bitmap = NULL;
        oldBitmap = NULL;
        buffer = NULL;
        return true;
    }
    return false;
}

// 0x0046FE80. The observed caller supplies a 1024 by 128 buffer.
bool __stdcall AllocateTextBuffer(int width, int height, D3DFORMAT format)
{
    g_TextHelper.ReleaseBuffer();
    BITMAPV4HEADER header;
    memset(&header, 0, sizeof(header));

    int index = 0;
    while (g_TextFormatInfo[index].format != (D3DFORMAT)-1 &&
           g_TextFormatInfo[index].format != format) {
        ++index;
    }
    if (format == (D3DFORMAT)-1) {
        return false;
    }
    TextFormatInfo* info = &g_TextFormatInfo[index];
    if (info == NULL) {
        return false;
    }

    int pitch = ((width / 8 * info->bitCount + 3) / 4) * 4;
    header.bV4Size = sizeof(header);
    header.bV4Width = width;
    header.bV4Height = -(height + 1);
    header.bV4BitCount = (WORD)info->bitCount;
    header.bV4Planes = 1;
    header.bV4SizeImage = height * pitch;
    if (format != D3DFMT_X1R5G5B5 && format != D3DFMT_X8R8G8B8) {
        header.bV4RedMask = info->redMask;
        header.bV4GreenMask = info->greenMask;
        header.bV4BlueMask = info->blueMask;
        header.bV4AlphaMask = info->alphaMask;
        header.bV4V4Compression = BI_BITFIELDS;
    }
    void* bits;
    HBITMAP bitmap = CreateDIBSection(NULL, reinterpret_cast<BITMAPINFO*>(&header),
                                      DIB_RGB_COLORS, &bits, NULL, 0);
    if (bitmap == NULL) {
        return false;
    }
    memset(bits, 0, header.bV4SizeImage);
    HDC dc = CreateCompatibleDC(NULL);
    g_TextHelper.oldBitmap = SelectObject(dc, bitmap);
    g_TextHelper.bitmap = bitmap;
    g_TextHelper.format = format;
    g_TextHelper.buffer = bits;
    g_TextHelper.imageSize = header.bV4SizeImage;
    g_TextHelper.width = width;
    g_TextHelper.height = height;
    g_TextHelper.pitch = pitch;
    g_TextHelper.dc = dc;
    return true;
}

// 0x00470470
int CALLBACK FindMeiryo(const LOGFONTA* font, const TEXTMETRICA*, DWORD, LPARAM)
{
    // The original enumerates the Shift-JIS full font name.
    if (strcmp(reinterpret_cast<const char*>(
                   reinterpret_cast<const ENUMLOGFONTEXA*>(font)->elfFullName),
               "\x83\x81\x83" "C\x83\x8a\x83I") == 0) {
        g_MeiryoAvailable = 1;
        return 0;
    }
    return 1;
}

} // namespace th18
