#include "AnmManager.hpp"
#include "AnmFileFormat.hpp"
#include "Supervisor.hpp"

namespace th18 {

extern int g_AnmFormatBytes[]; // 0x004B4920
extern D3DFORMAT g_AnmTextureFormats[]; // 0x004B4944

int __stdcall UpdateTextureImage(AnmTexture* texture, const void* data, unsigned int size,
                                 int, int, int)
{
    AnmManager* manager = g_AnmManager;
    texture->flags &= ~1u;
    texture->fileSize = size;
    IDirect3DSurface9* surface = NULL;
    texture->texture->GetSurfaceLevel(0, &surface);
    D3DXLoadSurfaceFromFileInMemory(surface, NULL, NULL, data, size, NULL, D3DX_FILTER_NONE, 0, NULL);
    surface->Release();
    manager->FillTransparentTexturePixels(texture->texture);
    texture->bytesPerPixel = 4;
    return 0;
}

int AnmManager::CreateTextureFromPixels(AnmTexture* texture, const AnmTextureData* data,
                                        int format, int width, int height)
{
    texture->flags &= ~1u;
    IDirect3DSurface9* surface = NULL;
    RECT source = {0, 0, data->width, data->height};
    RECT destination = source;
    if (texture->entry->lowResolution && g_ResolutionScale < 2.0f) {
        destination.right = (int)(source.right * g_ResolutionScale * 0.5f);
        destination.bottom = (int)(source.bottom * g_ResolutionScale * 0.5f);
        width = (int)(width * g_ResolutionScale * 0.5f);
        height = (int)(height * g_ResolutionScale * 0.5f);
    }

    if (D3DXCreateTexture(g_Supervisor.device, width, height, 1, 0,
        g_AnmTextureFormats[format], D3DPOOL_MANAGED, &texture->texture) != S_OK) {
        if (surface) surface->Release();
        return -1;
    }
    texture->texture->GetSurfaceLevel(0, &surface);
    DWORD filter = D3DX_FILTER_NONE;
    if (texture->entry->lowResolution && g_ResolutionScale < 2.0f) {
        filter = 0x30004;
    }
    D3DXLoadSurfaceFromMemory(surface, NULL, &destination, data->pixels,
        g_AnmTextureFormats[data->format], data->width * g_AnmFormatBytes[data->format],
        NULL, &source, filter, 0);
    texture->bytesPerPixel = g_AnmFormatBytes[format];
    if (surface) surface->Release();
    return g_AnmFormatBytes[format] * width * height;
}

int AnmManager::CreateTextureFromImage(AnmTexture* texture, int format, int,
                                       unsigned int width, unsigned int height, int x, int y)
{
    texture->flags &= ~1u;
    IDirect3DTexture9* image;
    if (D3DXCreateTextureFromFileInMemoryEx(g_Supervisor.device, texture->fileData,
        texture->fileSize, 0, 0, 0, 0, g_AnmTextureFormats[format],
        D3DPOOL_MANAGED, D3DX_FILTER_NONE, D3DX_DEFAULT, 0, NULL, NULL, &image) != S_OK) {
        return -1;
    }

    IDirect3DSurface9* sourceSurface;
    D3DSURFACE_DESC desc;
    image->GetSurfaceLevel(0, &sourceSurface);
    sourceSurface->GetDesc(&desc);
    FillTransparentTexturePixels(image);
    if (desc.Width == width && desc.Height == height &&
        (!texture->entry->lowResolution || g_ResolutionScale >= 2.0f)) {
        texture->texture = image;
        if (sourceSurface) {
            sourceSurface->Release();
            sourceSurface = NULL;
        }
    } else {
        int copyWidth = width;
        int copyHeight = height;
        if (x + (int)width > (int)desc.Width) copyWidth = desc.Width - x;
        if (y + (int)height > (int)desc.Height) copyHeight = desc.Height - y;
        if (texture->entry->lowResolution && g_ResolutionScale < 2.0f) {
            width = (unsigned int)((float)(int)width * g_ResolutionScale * 0.5f);
            height = (unsigned int)((float)(int)height * g_ResolutionScale * 0.5f);
        }
        D3DXCreateTexture(g_Supervisor.device, width, height, 0, 0,
            g_AnmTextureFormats[format], D3DPOOL_MANAGED, &texture->texture);
        IDirect3DSurface9* destinationSurface;
        texture->texture->GetSurfaceLevel(0, &destinationSurface);
        RECT sourceRect = {x, y, x + copyWidth, y + copyHeight};
        DWORD filter = texture->entry->lowResolution && g_ResolutionScale < 2.0f ? 0x30004 : D3DX_FILTER_NONE;
        D3DXLoadSurfaceFromSurface(destinationSurface, NULL, NULL,
            sourceSurface, NULL, &sourceRect, filter, 0);
        if (sourceSurface) {
            sourceSurface->Release();
            sourceSurface = NULL;
        }
        if (destinationSurface) {
            destinationSurface->Release();
            destinationSurface = NULL;
        }
        if (image) {
            image->Release();
            image = NULL;
        }
    }
    FillTransparentTexturePixels(texture->texture);
    texture->bytesPerPixel = g_AnmFormatBytes[format];
    return g_AnmFormatBytes[format] * width * height;
}

} // namespace th18
