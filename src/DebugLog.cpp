#include "DebugLog.hpp"

#include <stdarg.h>
#include <stdio.h>
#include <string.h>

#include "CriticalSections.hpp"

namespace th18 {

// 0x00402530
const char* LogBuffer::Print(const char* format, ...)
{
    char message[0x2000];
    EnterLock(kLogLock);
    va_list args;
    va_start(args, format);
    vsprintf(message, format, args);
    va_end(args);
    size_t length = strlen(message);
    if (cursor + length < text + sizeof(text) - 1) {
        strcpy(cursor, message);
        cursor += length;
        *cursor = '\0';
    }
    LeaveLock(kLogLock);
    return format;
}

// 0x00402600
const char* LogBuffer::PrintError(const char* format, ...)
{
    char message[0x200];
    EnterLock(kLogLock);
    va_list args;
    va_start(args, format);
    vsprintf(message, format, args);
    va_end(args);
    size_t length = strlen(message);
    if (cursor + length < text + sizeof(text) - 1) {
        strcpy(cursor, message);
        cursor += length;
        *cursor = '\0';
    }
    hasError = true;
    LeaveLock(kLogLock);
    return format;
}

} // namespace th18
