#pragma once

#include <windows.h>
#include <dinput.h>

namespace th18 {

enum InputButtons {
    kInputShot = 1, kInputBomb = 2, kInputFocus = 8,
    kInputUp = 0x10, kInputDown = 0x20, kInputLeft = 0x40, kInputRight = 0x80,
    kInputMenu = 0x100, kInputAction1 = 0x400, kInputAction2 = 0x800,
    kInputSnapshot = 0x40000, kInputEnter = 0x80000, kInputReset = 0x200000
};

// Configuration arrays are adjacent in the original input object.
struct InputBindings {
    int lastDevice;
    short directInput[10];
    short xinput[10];
    short keyboard[10];
};
extern InputBindings g_InputBindings; // 0x004CA444
extern IDirectInputDevice8A* g_Joystick; // 0x004CCE14
extern short g_JoystickDeadZoneX; // 0x004CD004
extern short g_JoystickDeadZoneY; // 0x004CD006
extern int g_WindowActive; // 0x00568C40

struct InputState {
    unsigned int current, previous, repeat, rising, falling;
    union {
        unsigned int holdFrames[64];
        struct { unsigned int hardwareHoldFrames[32], gameHoldFrames[32]; };
    };
    union {
        unsigned int totalHoldFrames[64];
        struct { unsigned int hardwareTotalHoldFrames[32], gameTotalHoldFrames[32]; };
    };
    union {
        unsigned int auxiliaryState[6]; // +0x214
        struct {
            unsigned int auxiliaryUnknown;
            unsigned int gameCurrent, gamePrevious, gameRepeat, gameRising, gameFalling;
        };
    };
    unsigned int heldLong;
    unsigned int auxiliaryLong; // +0x230

    void ResetAuxiliary(); // 0x00418CE0
    void UpdateRepeats(); // 0x00404E90
};
extern InputState g_HardwareInput; // 0x004CA210

unsigned int __stdcall ReadDirectInput(unsigned int input); // 0x00401650
int __stdcall MenuPressed(unsigned int mask); // 0x00416B70
unsigned int ReadXInput(); // 0x00401860
unsigned char* ReadBindingState(); // 0x004019F0
unsigned int ReadHardwareInput();
void UpdateGameInputRepeats(); // 0x0042ABC0 // 0x00401C50

} // namespace th18
