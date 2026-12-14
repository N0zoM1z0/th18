// The object driven by WinMain's frame loop (0x00472B50, 0x00472DD0 and
// 0x00472FD0 end the scene and then call ProcessCaptures). Provisional.
#pragma once

namespace th18 {

struct GameWindow {
    unsigned char unknown00[0x31];
    char directoryPrefix[1]; // +0x31, prefix of the snapshot directory
    unsigned char unknown032[0x2074 - 0x32];
    int viewportOffsetX; // +0x2074
    int viewportOffsetY; // +0x2078

    void ConfigureDisplay(int chooseScale); // 0x004734E0
    void ProcessCaptures(); // 0x004731B0
};

// Bit 0x40000 requests a screenshot for this frame.
extern unsigned int g_Flags004CA21C; // 0x004CA21C
extern char g_SaveDirectory[0x1000]; // 0x00568C61
extern char g_GameDirectory[0x1000]; // 0x00569C61

int __stdcall SaveScreenshot(const char* path); // 0x00453F40

} // namespace th18
