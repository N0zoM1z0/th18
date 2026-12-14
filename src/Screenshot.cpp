#include "Screenshot.hpp"

#include <stdlib.h>
#include <string.h>

#include "CriticalSections.hpp"
#include "FileStream.hpp"
#include "DebugLog.hpp"
#include "Supervisor.hpp"
#include "WorkerThread.hpp"

namespace th18 {

extern WorkerThread g_ScreenshotThread; // 0x004CD8A0
void ScreenshotDiagnostic(const char* format, ...); // 0x004562A0

static inline void WriteStreamBytes(const void* data, DWORD size)
{
    if (g_FileStreamHandle != INVALID_HANDLE_VALUE) {
        DWORD written;
        WriteFile(g_FileStreamHandle, data, size, &written, NULL);
        if (written != size) {
            CloseHandle(g_FileStreamHandle);
            LeaveLock(kFileStreamLock);
        }
    }
}

// 0x00454190
int WriteScreenshot()
{
    unsigned char* firstPixel = g_Screenshot.surfacePixels
                                + g_ScreenshotSourceY * g_Screenshot.surfacePitch
                                + g_ScreenshotSourceX * 4;
    unsigned char* dst = g_Screenshot.bitmapPixels;

    // BMP stores its scanlines bottom-to-top. Copy BGR from each 32-bit pixel.
    // The target uses overlapping dword stores, advancing the output by three bytes.
    for (int row = g_ScreenshotHeight - 1; row >= 0; --row) {
        const int* src = reinterpret_cast<const int*>(firstPixel + row * g_Screenshot.surfacePitch);
        for (int x = 0; x < g_ScreenshotWidth; ++x) {
            *reinterpret_cast<int*>(dst) = *src++;
            dst += 3;
        }
    }

    OpenFileStream(g_Screenshot.path);
    WriteStreamBytes(&g_Screenshot.fileHeader, sizeof(BITMAPFILEHEADER));
    WriteStreamBytes(g_Screenshot.bitmapInfo, sizeof(BITMAPINFOHEADER));
    int remainder = (g_ScreenshotWidth * 3) % 4;
    DWORD pixelBytes = g_ScreenshotWidth * g_ScreenshotHeight * 3
                       + (remainder ? 4 - remainder : 0);
    WriteStreamBytes(g_Screenshot.bitmapPixels, pixelBytes);
    if (g_FileStreamHandle != INVALID_HANDLE_VALUE) {
        CloseHandle(g_FileStreamHandle);
        LeaveLock(kFileStreamLock);
    }
    if (g_Screenshot.bitmapInfo != NULL) {
        free(g_Screenshot.bitmapInfo);
        g_Screenshot.bitmapInfo = NULL;
    }
    if (g_Screenshot.bitmapPixels != NULL) {
        free(g_Screenshot.bitmapPixels);
        g_Screenshot.bitmapPixels = NULL;
    }
    if (g_Screenshot.surfacePixels != NULL) {
        free(g_Screenshot.surfacePixels);
        g_Screenshot.surfacePixels = NULL;
    }
    return 0;
}

// 0x00453F40
int __stdcall SaveScreenshot(const char* path)
{
    g_ScreenshotThread.Wait();
    IDirect3DSurface9* surface = NULL;
    ScreenshotDiagnostic("SnapShot! %s\n", path);
    g_Supervisor.device->GetBackBuffer(0, 0, D3DBACKBUFFER_TYPE_MONO, &surface);

    memset(&g_Screenshot.fileHeader, 0, sizeof(BITMAPFILEHEADER));
    g_Screenshot.fileHeader.bfType = 0x4D42; // BM
    g_Screenshot.fileHeader.bfOffBits = sizeof(BITMAPFILEHEADER) + sizeof(BITMAPINFOHEADER);
    g_Screenshot.fileHeader.bfSize = sizeof(BITMAPFILEHEADER) + sizeof(BITMAPINFOHEADER);
    strcpy(g_Screenshot.path, path);

    switch (g_Supervisor.presentParameters.BackBufferFormat) {
    case D3DFMT_A8R8G8B8:
    case D3DFMT_X8R8G8B8:
        g_Screenshot.bitmapInfo = static_cast<BITMAPINFO*>(malloc(sizeof(BITMAPINFO)));
        if (g_Screenshot.bitmapInfo != NULL) {
            memset(g_Screenshot.bitmapInfo, 0, sizeof(BITMAPINFO));
            const int remainder = (g_ScreenshotWidth * 3) % 4;
            const int rowBytes = g_ScreenshotWidth * 3 + 1 + (remainder ? 4 - remainder : 0);
            g_Screenshot.bitmapPixels =
                static_cast<unsigned char*>(malloc(g_ScreenshotHeight * rowBytes));
            if (g_Screenshot.bitmapPixels != NULL) {
                g_Screenshot.fileHeader.bfSize += g_ScreenshotHeight * rowBytes;
                g_Screenshot.bitmapInfo->bmiHeader.biBitCount = 24;
                g_Screenshot.bitmapInfo->bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
                g_Screenshot.bitmapInfo->bmiHeader.biWidth = g_ScreenshotWidth;
                g_Screenshot.bitmapInfo->bmiHeader.biHeight = g_ScreenshotHeight;
                g_Screenshot.bitmapInfo->bmiHeader.biPlanes = 1;
                g_Screenshot.bitmapInfo->bmiHeader.biCompression = BI_RGB;
                D3DLOCKED_RECT locked;
                surface->LockRect(&locked, NULL, 0);
                g_Screenshot.surfacePixels =
                    static_cast<unsigned char*>(malloc(g_ScreenshotSurfaceHeight * locked.Pitch));
                memcpy(g_Screenshot.surfacePixels, locked.pBits, g_ScreenshotSurfaceHeight * locked.Pitch);
                g_Screenshot.surfacePitch = locked.Pitch;
                surface->UnlockRect();
                EnterCriticalSectionById(kScreenshotLock);
                // The original no-argument cdecl worker is passed directly to _beginthreadex.
                g_ScreenshotThread.Start(reinterpret_cast<WorkerThread::Callback>(WriteScreenshot), NULL);
                LeaveCriticalSectionById(kScreenshotLock);
                break;
            }
        }
        // Original Shift-JIS diagnostic: "snapShotScreen : 確保しくり".
        g_LogBuffer.Print("snapShotScreen : \x8a\x6d\x95\xdb\x82\xb5\x82\xad\x82\xe8\r\n");
        break;
    case D3DFMT_R5G6B5:
        // Original Shift-JIS diagnostic: "16bit は取り込めない".
        g_LogBuffer.Print("16bit \x82\xcd\x8e\xe6\x82\xe8\x8d\x9e\x82\xdf\x82\xc8\x82\xa2\r\n");
        break;
    default:
        g_LogBuffer.Print("error : snapShotScreen\n");
        return 1;
    }
    if (surface != NULL) {
        surface->Release();
    }
    return 0;
}

} // namespace th18
