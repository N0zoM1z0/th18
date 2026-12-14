#pragma once

#include "AnmManager.hpp"

namespace th18 {

struct GuiDialogue {
    unsigned char unknown000[0x40];
    AnmId playerFaces[4]; // +0x40
    AnmId enemyFaces[4]; // +0x50
    AnmId speakerIndicator; // +0x60
    AnmId textLine1;
    AnmId textLine2;
    AnmId furigana1;
    AnmId furigana2;
    AnmId intro;
    AnmId textbox; // +0x78
    AnmId auxiliaryText;
    unsigned char unknown080[0x1AC - 0x80];
    int activeSide;
    unsigned char unknown1B0[0x1D4 - 0x1B0];
    int textboxKind;

    void Hide(); // 0x004412B0
    void Show(); // 0x004414C0
    void SetTextbox(float x, float y, float width, int kind); // 0x004416D0
    void SetTextboxWidth(float width, int kind); // 0x00441900
};

static_assert(offsetof(GuiDialogue, textbox) == 0x78, "Dialogue textbox offset");
static_assert(offsetof(GuiDialogue, textboxKind) == 0x1D4, "Dialogue textbox type offset");

} // namespace th18
