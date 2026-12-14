#pragma once

namespace th18 {

// The original text resource readers consume CR, LF and form-feed.
char* __fastcall SkipTextLine(char* text, int* remaining); // 0x00413580
char* __fastcall ReadTextLine(char* destination, char* text, int* remaining); // 0x004135D0

} // namespace th18
