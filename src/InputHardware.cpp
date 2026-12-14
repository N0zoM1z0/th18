#include "Input.hpp"

namespace th18 {

#define KEY(button, key) ((keys[key] & 0x80) ? (button) : 0)

// 0x00401C50
unsigned int ReadHardwareInput()
{
    unsigned int input = ReadXInput();
    if (g_WindowActive) {
        unsigned char keys[256];
        GetKeyboardState(keys);
        unsigned int previous = input;
        input |= KEY(kInputShot, g_InputBindings.keyboard[0]);
        input |= KEY(kInputBomb, g_InputBindings.keyboard[1]);
        input |= KEY(kInputFocus, g_InputBindings.keyboard[2]);
        input |= KEY(kInputUp, VK_UP) | KEY(kInputUp, VK_NUMPAD8);
        input |= KEY(kInputDown, VK_DOWN) | KEY(kInputDown, VK_NUMPAD2);
        input |= KEY(kInputLeft, VK_LEFT) | KEY(kInputLeft, VK_NUMPAD4);
        input |= KEY(kInputSnapshot, VK_HOME) | KEY(kInputSnapshot, 'P');
        input |= KEY(kInputEnter, VK_RETURN);
        input |= KEY(kInputReset, VK_END) | KEY(kInputReset, 'R');
        input |= KEY(kInputAction2, g_InputBindings.keyboard[9]);
        input |= KEY(kInputAction1, g_InputBindings.keyboard[8]);
        input |= KEY(kInputMenu, g_InputBindings.keyboard[3]);
        input |= KEY(kInputRight, VK_RIGHT) | KEY(kInputRight, VK_NUMPAD6);
        input |= KEY(kInputDown | kInputRight, VK_NUMPAD3);
        input |= KEY(kInputUp | kInputRight, VK_NUMPAD9);
        input |= KEY(kInputDown | kInputLeft, VK_NUMPAD1);
        input |= KEY(kInputUp | kInputLeft, VK_NUMPAD7);
        if (input != previous) g_InputBindings.lastDevice = 2;
    }
    input = ReadDirectInput(input);
    g_HardwareInput.previous = g_HardwareInput.current;
    g_HardwareInput.current = input;
    g_HardwareInput.UpdateRepeats();
    return input;
}

#undef KEY
} // namespace th18
