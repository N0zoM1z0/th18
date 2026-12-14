#include "TextHelper.hpp"
#include "Rng.hpp"

namespace th18 {

#define GOTHIC_FACE "\x82l\x82r \x83S\x83V\x83" "b\x83N"
#define MINCHO_FACE "\x82l\x82r \x96\xbe\x92\xa9"
#define MEIRYO_FACE "\x83\x81\x83" "C\x83\x8a\x83I"

static inline HFONT MakeFont(int height, int weight, DWORD family, const char* face)
{
    return CreateFontA(height, 0, 0, 0, weight, FALSE, FALSE, FALSE,
                       SHIFTJIS_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                       PROOF_QUALITY, family | FIXED_PITCH, face);
}

// 0x004704C0
void InitializeTextFonts()
{
    HDC dc = GetDC(NULL);
    LOGFONTA font = {0, 0, 0, 0, 0, 0, 0, 0, DEFAULT_CHARSET, 0, 0, 0, 0, MEIRYO_FACE};
    EnumFontFamiliesExA(dc, &font, FindMeiryo, 0, 0);
    ReleaseDC(NULL, dc);

    if (!AllocateTextBuffer(1024, 128, D3DFMT_A4R4G4B4)) {
        AllocateTextBuffer(1024, 128, D3DFMT_A8R8G8B8);
    }
    for (unsigned int i = 0; i < 256; ++i) {
        g_TextHelper.randomBytes[i] = (unsigned char)(g_EffectsRng.Next16() >> 9);
    }

    if (!g_MeiryoAvailable) {
        g_TextFontDefault = MakeFont(24, FW_NORMAL, FF_ROMAN, GOTHIC_FACE);
        g_TextFont8 = MakeFont(28, FW_NORMAL, FF_ROMAN, GOTHIC_FACE);
        g_TextFont0 = MakeFont(32, FW_NORMAL, FF_ROMAN, GOTHIC_FACE);
        g_TextFont4 = MakeFont(40, FW_NORMAL, FF_ROMAN, GOTHIC_FACE);
        g_TextFont10 = MakeFont(64, FW_NORMAL, FF_ROMAN, GOTHIC_FACE);
        g_TextFont11 = MakeFont(64, FW_SEMIBOLD, FF_ROMAN, MINCHO_FACE);
        g_TextFont1 = MakeFont(32, FW_SEMIBOLD, FF_ROMAN, MINCHO_FACE);
        g_TextFont5 = MakeFont(40, FW_SEMIBOLD, FF_ROMAN, MINCHO_FACE);
        g_TextFont2 = MakeFont(15, FW_BOLD, FF_ROMAN, GOTHIC_FACE);
        g_TextFont3 = MakeFont(15, FW_BOLD, FF_ROMAN, MINCHO_FACE);
        g_TextFont6 = MakeFont(15, FW_BOLD, FF_ROMAN, GOTHIC_FACE);
        g_TextFont7 = MakeFont(15, FW_BOLD, FF_ROMAN, MINCHO_FACE);
    } else {
        g_TextFontDefault = MakeFont(36, FW_NORMAL, FF_DONTCARE, MEIRYO_FACE);
        g_TextFont8 = MakeFont(42, FW_NORMAL, FF_DONTCARE, MEIRYO_FACE);
        g_TextFont0 = MakeFont(48, FW_NORMAL, FF_DONTCARE, MEIRYO_FACE);
        g_TextFont4 = MakeFont(60, FW_NORMAL, FF_DONTCARE, MEIRYO_FACE);
        g_TextFont1 = MakeFont(32, FW_SEMIBOLD, FF_ROMAN, MINCHO_FACE);
        g_TextFont5 = MakeFont(40, FW_SEMIBOLD, FF_ROMAN, MINCHO_FACE);
        g_TextFont2 = MakeFont(16, FW_NORMAL, FF_DONTCARE, MEIRYO_FACE);
        g_TextFont3 = MakeFont(15, FW_BOLD, FF_ROMAN, MINCHO_FACE);
        g_TextFont6 = MakeFont(16, FW_NORMAL, FF_DONTCARE, MEIRYO_FACE);
        g_TextFont7 = MakeFont(15, FW_BOLD, FF_ROMAN, MINCHO_FACE);
        g_TextFont10 = MakeFont(96, FW_NORMAL, FF_DONTCARE, MEIRYO_FACE);
        g_TextFont11 = MakeFont(64, FW_SEMIBOLD, FF_ROMAN, MINCHO_FACE);
    }
}

#undef GOTHIC_FACE
#undef MINCHO_FACE
#undef MEIRYO_FACE

} // namespace th18
