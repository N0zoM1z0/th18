// Text log buffers filled with printf-style messages. Names are provisional.
#pragma once

namespace th18 {

struct LogBuffer {
    char text[0x2000]; // +0x0000
    char* cursor;      // +0x2000, end of the text
    bool hasError;     // +0x2004

    const char* Print(const char* format, ...);      // 0x00402530
    const char* PrintError(const char* format, ...); // 0x00402600
};

extern LogBuffer g_LogBuffer; // 0x004CABE8

} // namespace th18
