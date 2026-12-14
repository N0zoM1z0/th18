#include "GameWindow.hpp"
#include "Screenshot.hpp"

namespace th18 {

struct DisplayModeFlags {
    unsigned int unknown0 : 2;
    unsigned int mode : 5;
    unsigned int unknown7 : 25;
};

extern DisplayModeFlags g_DisplayModeFlags; // 0x0056AC70
extern int g_WindowWidth; // 0x0056AC88
extern int g_WindowHeight; // 0x0056AC8C
extern int g_DesktopWidth; // 0x0056AC90
extern int g_DesktopHeight; // 0x0056AC94
extern int g_SurfaceWidth; // 0x0056AC98
extern float g_ResolutionScale; // 0x0056ACA0
extern unsigned char g_ResolutionPreset; // 0x004CD012

// 0x004734E0
void GameWindow::ConfigureDisplay(int chooseScale)
{
    const unsigned mode = g_DisplayModeFlags.mode;
    if (mode == 9 || mode == 8) {
        g_WindowWidth = g_DesktopWidth;
        g_WindowHeight = g_DesktopHeight;
        if (chooseScale) {
            if (g_DesktopWidth >= 2560 && g_DesktopHeight >= 1920) {
                g_ResolutionScale = 2.0f;
                g_ResolutionPreset = 4;
            } else if (g_DesktopWidth >= 1920 && g_DesktopHeight >= 1440) {
                g_ResolutionScale = 2.0f;
                g_ResolutionPreset = 3;
            } else if (g_DesktopWidth >= 1280 && g_DesktopHeight >= 960) {
                g_ResolutionScale = 2.0f;
                g_ResolutionPreset = 2;
            } else if (g_DesktopWidth >= 960 && g_DesktopHeight >= 720) {
                g_ResolutionScale = 1.5f;
                g_ResolutionPreset = 1;
            } else {
                g_ResolutionPreset = 0;
                g_ResolutionScale = 1.0f;
            }
        }

        int width = (int)(g_ResolutionScale * 640.0f);
        int height = (int)(g_ResolutionScale * 480.0f);
        const float aspect = (float)width / (float)height;
        const float desktopWidth = (float)g_DesktopWidth;
        const float desktopHeight = (float)g_DesktopHeight;
        if (mode == 9) {
            if (desktopWidth / desktopHeight >= aspect) {
                g_ScreenshotSurfaceHeight = height;
                g_SurfaceWidth = (int)((desktopWidth / desktopHeight) * (float)height);
            } else {
                g_SurfaceWidth = width;
                g_ScreenshotSurfaceHeight = (int)((desktopHeight / desktopWidth) * (float)width);
            }
        } else {
            const float originalHeight = (float)height;
            if (desktopWidth / desktopHeight >= aspect) {
                int step = height / 2;
                while (height + step < g_DesktopHeight) {
                    height += step;
                }
                g_ScreenshotSurfaceHeight = (int)((desktopHeight / (float)height) * originalHeight);
                g_SurfaceWidth = (int)((float)g_ScreenshotSurfaceHeight * (desktopWidth / desktopHeight));
            } else {
                int step = width / 2;
                while (width + step < g_DesktopWidth) {
                    width += step;
                }
                g_SurfaceWidth = (int)((desktopWidth / (float)width) * originalHeight);
                g_ScreenshotSurfaceHeight = (int)((float)g_ScreenshotSurfaceHeight * (desktopHeight / desktopWidth));
            }
        }
    } else if (mode == 7) {
        g_ResolutionScale = 2.0f;
        g_WindowWidth = 2560;
        g_WindowHeight = 1920;
    } else if (mode == 6) {
        g_ResolutionScale = 2.0f;
        g_WindowWidth = 1920;
        g_WindowHeight = 1440;
    } else if (mode == 2 || mode == 5) {
        g_ResolutionScale = 2.0f;
        g_WindowWidth = 1280;
        g_WindowHeight = 960;
    } else if (mode == 1 || mode == 4) {
        g_ResolutionScale = 1.5f;
        g_WindowWidth = 960;
        g_WindowHeight = 720;
    } else {
        g_ResolutionScale = 1.0f;
        g_WindowWidth = 640;
        g_WindowHeight = 480;
    }
    g_ScreenshotHeight = (int)(g_ResolutionScale * 480.0f);
    g_ScreenshotWidth = (int)(g_ResolutionScale * 640.0f);
    viewportOffsetX = (int)((float)g_ScreenshotWidth - 384.0f) / 2;
    viewportOffsetY = (int)((float)g_ScreenshotHeight - 448.0f) / 2;
}

} // namespace th18
