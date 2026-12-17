#include "NumberPopup.hpp"
#include "FrameTimer.hpp"

#include <stddef.h>

namespace th18 {

struct NumberPopup {
    unsigned char digits[12];
    Vec3 position;
    float scale;
    unsigned int color;
    FrameTimer timer;
    unsigned char unknown034[8];
    unsigned char active;
    unsigned char digitCount;
    unsigned char unknown03E[0x48 - 0x3E];
};

struct NumberPopupOwner {
    unsigned char unknown000[0x10];
    int nextNumber;
    unsigned char unknown014[0x624 - 0x14];
    NumberPopup numbers[10];
};

static_assert(sizeof(NumberPopup) == 0x48, "Popup stride");
static_assert(offsetof(NumberPopup, timer) == 0x20, "Popup timer");
static_assert(offsetof(NumberPopup, active) == 0x3C, "Popup activity flag");
static_assert(offsetof(NumberPopupOwner, numbers) == 0x624, "Popup ring offset");

extern NumberPopupOwner* g_NumberPopupOwner; // 0x004CF420

void __stdcall SpawnNumberPopup(const Vec3* position, int value, unsigned int color)
{
    NumberPopupOwner* owner = g_NumberPopupOwner;
    if (owner->nextNumber >= 10) {
        owner->nextNumber = 0;
    }

    int digits = 0;
    NumberPopup& popup = owner->numbers[owner->nextNumber];
    popup.active = 1;
    if (value < 0) {
        popup.digits[0] = 10;
        digits = 1;
    } else {
        while (value != 0) {
            const int quotient = value / 10;
            popup.digits[digits++] = static_cast<unsigned char>(value - quotient * 10);
            value = quotient;
        }
        if (digits == 0) {
            popup.digits[0] = 0;
            digits = 1;
        }
    }

    popup.digitCount = static_cast<unsigned char>(digits);
    popup.color = color;
    popup.timer.Reset();
    popup.position = *position;
    popup.scale = 1.0f;
    ++owner->nextNumber;
}

} // namespace th18
