#pragma once

#include <windows.h>
#include <stddef.h>

namespace th18 {

// Contiguous screenshot state starting at 0x004CD760.
struct ScreenshotJob {
    BITMAPFILEHEADER fileHeader;
    BITMAPINFO* bitmapInfo;
    unsigned char* bitmapPixels;
    unsigned char* surfacePixels;
    int surfacePitch;
    char path[MAX_PATH];
};

static_assert(offsetof(ScreenshotJob, bitmapInfo) == 0x10, "Screenshot bitmap info offset");
static_assert(offsetof(ScreenshotJob, surfacePitch) == 0x1C, "Screenshot surface pitch offset");
static_assert(offsetof(ScreenshotJob, path) == 0x20, "Screenshot path offset");

extern ScreenshotJob g_Screenshot;
extern int g_ScreenshotWidth;  // 0x0056AC80
extern int g_ScreenshotHeight; // 0x0056AC84
extern int g_ScreenshotSourceX; // 0x004CD418
extern int g_ScreenshotSurfaceHeight; // 0x0056AC9C
extern int g_ScreenshotSourceY; // 0x004CD41C

int __stdcall SaveScreenshot(const char* path); // 0x00453F40
int WriteScreenshot(); // 0x00454190

} // namespace th18
