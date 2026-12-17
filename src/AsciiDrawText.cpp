#include "Gui.hpp"
#include "TextFormat.hpp"

namespace th18 {

void AsciiManager::DrawText(const Vec3* position, const char* format, ...)
{
    char buffer[256];
    va_list arguments;
    va_start(arguments, format);
    FormatTextV(buffer, format, nullptr, arguments);
    va_end(arguments);

    D3DCOLOR foreground;
    switch (font) {
    case 6:
        foreground = color;
        color = shadow;
        font = 8;
        QueueText(position, buffer);
        font = 6;
        color = foreground;
        break;
    case 7:
        foreground = color;
        color = shadow;
        font = 9;
        QueueText(position, buffer);
        font = 7;
        color = foreground;
        break;
    case 10:
        foreground = color;
        color = shadow;
        font = 11;
        QueueText(position, buffer);
        font = 10;
        color = foreground;
        break;
    }
    QueueText(position, buffer);
}

} // namespace th18
