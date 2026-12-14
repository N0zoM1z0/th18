#pragma once
#include <stdarg.h>

namespace th18 {

int FormatText(char* buffer, const char* format, ...); // 0x0041B310
int FormatTextV(char* buffer, const char* format, void* unusedLocale, va_list args); // 0x00404E40

} // namespace th18
