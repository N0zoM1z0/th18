#include "Gui.hpp"
#include <string.h>

namespace th18 {

void AsciiManager::QueueText(const Vec3* position, const char* text)
{
    if (textCount >= 320) {
        return;
    }
    AsciiTextEntry& entry = textQueue[textCount++];
    strcpy(entry.text, text);
    entry.position = *position;
    const float scale = g_ResolutionScale;
    entry.position.x *= scale;
    entry.position.y *= scale;
    entry.position.z *= scale;
    entry.style19248 = style19248;
    entry.color = color;
    entry.style19230 = style19230;
    entry.style19234 = style19234;
    entry.style19238 = style19238;
    entry.font = font;
    entry.style19240 = style19240;
    entry.style1924C = style1924C;
    entry.horizontalAlignment = horizontalAlignment;
    entry.verticalAlignment = verticalAlignment;
}

} // namespace th18
