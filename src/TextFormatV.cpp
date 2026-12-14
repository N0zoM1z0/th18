#include "TextFormat.hpp"
#include <stdio.h>

namespace th18 {

int FormatTextV(char* buffer, const char* format, void*, va_list args)
{
    return vsprintf(buffer, format, args);
}

} // namespace th18
