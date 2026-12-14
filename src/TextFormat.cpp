#include "TextFormat.hpp"

namespace th18 {

int FormatText(char* buffer, const char* format, ...)
{
    va_list args;
    va_start(args, format);
    int result = FormatTextV(buffer, format, 0, args);
    va_end(args);
    return result;
}

} // namespace th18
