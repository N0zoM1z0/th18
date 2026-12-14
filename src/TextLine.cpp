#include "TextLine.hpp"
#include <string.h>

namespace th18 {

// 0x00413580
char* __fastcall SkipTextLine(char* text, int* remaining)
{
    char c = *text;
    if (c != '\n') {
        int count = *remaining;
        do {
            if (c == '\r' || c == '\f' || count == 0) {
                break;
            }
            c = *++text;
            *remaining = --count;
        } while (c != '\n');
    }
    int count = *remaining;
    if (count != 0) {
        while ((*text == '\n' || *text == '\r' || *text == '\f') && count != 0) {
            ++text;
            *remaining = --count;
        }
    }
    return text;
}

// 0x004135D0
char* __fastcall ReadTextLine(char* destination, char* text, int* remaining)
{
    char* end = text;
    *destination = 0;
    char c = *end;
    if (c != '\n') {
        int count = *remaining;
        do {
            if (c == '\r' || c == '\f' || count == 0) {
                break;
            }
            c = *++end;
            *remaining = --count;
        } while (c != '\n');
    }
    int left = *remaining;
    if (left != 0) {
        *end = 0;
        strcpy(destination, text);
        ++end;
        int count = left - 1;
        char c = *end;
        *remaining = count;
        while (c == '\n' || c == '\r' || c == '\f') {
            if (count == 0) {
                break;
            }
            ++end;
            --count;
            c = *end;
            *remaining = count;
        }
    }
    return end;
}

} // namespace th18
