#include "Input.hpp"
#include <Xinput.h>
#include <string.h>

namespace th18 {

extern unsigned int g_XInputButtons[]; // 0x004B4320
extern unsigned char g_BindingKeys[72]; // 0x004B42C0
extern unsigned char g_BindingState[256]; // 0x00570CA0

// 0x00401650
unsigned int __stdcall ReadDirectInput(unsigned int input)
{
    unsigned int previous = input;
    if (g_Joystick != NULL) {
        if (FAILED(g_Joystick->Poll())) {
            int retries = 0;
            HRESULT result = g_Joystick->Acquire();
            while (result == DIERR_INPUTLOST) {
                result = g_Joystick->Acquire();
                if (++retries >= 400) break;
            }
        } else {
            DIJOYSTATE2 state;
            memset(&state, 0, sizeof(state));
            if (SUCCEEDED(g_Joystick->GetDeviceState(sizeof(state), &state))) {
                if (g_InputBindings.directInput[0] >= 0)
                    input |= state.rgbButtons[g_InputBindings.directInput[0]] >> 7;
                if (g_InputBindings.directInput[1] >= 0)
                    input |= (state.rgbButtons[g_InputBindings.directInput[1]] >> 6) & 2;
                if (g_InputBindings.directInput[3] >= 0)
                    input |= (state.rgbButtons[g_InputBindings.directInput[3]] & 0x80) << 1;
                if (g_InputBindings.directInput[2] >= 0)
                    input |= (state.rgbButtons[g_InputBindings.directInput[2]] >> 4) & 8;
                if (g_InputBindings.directInput[8] >= 0)
                    input |= (state.rgbButtons[g_InputBindings.directInput[8]] & 0x80) << 3;
                if (g_InputBindings.directInput[9] >= 0)
                    input |= (state.rgbButtons[g_InputBindings.directInput[9]] & 0x80) << 4;
                unsigned int directions = (state.lX < -g_JoystickDeadZoneX ? kInputLeft : 0)
                    | (state.lY < -g_JoystickDeadZoneY ? kInputUp : 0)
                    | (state.lX > g_JoystickDeadZoneX ? kInputRight : 0)
                    | (state.lY > g_JoystickDeadZoneY ? kInputDown : 0);
                input |= directions;
                if (input != previous) {
                    g_InputBindings.lastDevice = 1;
                }
            }
        }
    }
    return input;
}

// 0x00401860
unsigned int ReadXInput()
{
    unsigned int input = 0;
    for (DWORD controller = 0; controller < 4; ++controller) {
        XINPUT_STATE state;
        memset(&state, 0, sizeof(state));
        if (XInputGetState(controller, &state) == ERROR_SUCCESS) {
            unsigned int buttons = state.Gamepad.wButtons;
            if (state.Gamepad.bLeftTrigger >= XINPUT_GAMEPAD_TRIGGER_THRESHOLD)
                buttons |= 0x10000;
            if (state.Gamepad.bRightTrigger >= XINPUT_GAMEPAD_TRIGGER_THRESHOLD)
                buttons |= 0x20000;
            if (state.Gamepad.sThumbLY >= 7849) buttons |= XINPUT_GAMEPAD_DPAD_UP;
            if (state.Gamepad.sThumbLY <= -7849) buttons |= XINPUT_GAMEPAD_DPAD_DOWN;
            if (state.Gamepad.sThumbLX >= 7849) buttons |= XINPUT_GAMEPAD_DPAD_RIGHT;
            if (state.Gamepad.sThumbLX <= -7849) buttons |= XINPUT_GAMEPAD_DPAD_LEFT;
            if (buttons & XINPUT_GAMEPAD_DPAD_UP) input |= kInputUp;
            if (buttons & XINPUT_GAMEPAD_DPAD_DOWN) input |= kInputDown;
            if (buttons & XINPUT_GAMEPAD_DPAD_LEFT) input |= kInputLeft;
            if (buttons & XINPUT_GAMEPAD_DPAD_RIGHT) input |= kInputRight;
            if (buttons & g_XInputButtons[g_InputBindings.xinput[0]]) input |= kInputShot;
            if (buttons & g_XInputButtons[g_InputBindings.xinput[1]]) input |= kInputBomb;
            if (buttons & g_XInputButtons[g_InputBindings.xinput[2]]) input |= kInputFocus;
            if (buttons & g_XInputButtons[g_InputBindings.xinput[8]]) input |= kInputAction1;
            if (buttons & g_XInputButtons[g_InputBindings.xinput[9]]) input |= kInputAction2;
            if (buttons & g_XInputButtons[g_InputBindings.xinput[3]]) input |= kInputMenu;
        }
    }
    if (input != 0) g_InputBindings.lastDevice = 0;
    return input;
}

// 0x004019F0
unsigned char* ReadBindingState()
{
    memset(g_BindingState, 0, sizeof(g_BindingState));
    GetKeyboardState(g_BindingState);
    for (int i = 0; i < 72; ++i) {
        if ((signed char)g_BindingState[g_BindingKeys[i]] < 0) {
            g_InputBindings.lastDevice = 2;
            return g_BindingState;
        }
    }

    memset(g_BindingState, 0, sizeof(g_BindingState));
    bool found = false;
    for (DWORD controller = 0; controller < 4; ++controller) {
        XINPUT_STATE state;
        memset(&state, 0, sizeof(state));
        if (XInputGetState(controller, &state) == ERROR_SUCCESS) {
            unsigned int buttons = state.Gamepad.wButtons;
            if (buttons & XINPUT_GAMEPAD_A) { g_BindingState[0] = 0x80; found = true; }
            if (buttons & XINPUT_GAMEPAD_B) { g_BindingState[1] = 0x80; found = true; }
            if (buttons & XINPUT_GAMEPAD_X) { g_BindingState[2] = 0x80; found = true; }
            if (buttons & XINPUT_GAMEPAD_Y) { g_BindingState[3] = 0x80; found = true; }
            if (buttons & XINPUT_GAMEPAD_LEFT_THUMB) { g_BindingState[8] = 0x80; found = true; }
            if (buttons & XINPUT_GAMEPAD_RIGHT_THUMB) { g_BindingState[9] = 0x80; found = true; }
            if (buttons & XINPUT_GAMEPAD_LEFT_SHOULDER) { g_BindingState[4] = 0x80; found = true; }
            if (buttons & XINPUT_GAMEPAD_RIGHT_SHOULDER) { g_BindingState[5] = 0x80; found = true; }
            if (buttons & XINPUT_GAMEPAD_START) { g_BindingState[10] = 0x80; found = true; }
            if (buttons & XINPUT_GAMEPAD_BACK) { g_BindingState[11] = 0x80; found = true; }
            if (state.Gamepad.bLeftTrigger >= XINPUT_GAMEPAD_TRIGGER_THRESHOLD) { g_BindingState[6] = 0x80; found = true; }
            if (state.Gamepad.bRightTrigger >= XINPUT_GAMEPAD_TRIGGER_THRESHOLD) { g_BindingState[7] = 0x80; found = true; }
        }
    }
    if (found) g_InputBindings.lastDevice = 0;
    for (int i = 0; i < 256; ++i) {
        if (g_BindingState[i] != 0) return g_BindingState;
    }

    memset(g_BindingState, 0, sizeof(g_BindingState));
    if (g_Joystick != NULL) {
        if (FAILED(g_Joystick->Poll())) {
            int retries = 0;
            HRESULT result = g_Joystick->Acquire();
            while (result == DIERR_INPUTLOST) {
                result = g_Joystick->Acquire();
                if (++retries >= 10) break;
            }
        } else {
            DIJOYSTATE2 state;
            if (SUCCEEDED(g_Joystick->GetDeviceState(sizeof(state), &state))) {
                bool anyButton = false;
                for (int i = 0; i < 32; ++i) {
                    if (state.rgbButtons[i] != 0) {
                        g_BindingState[i] = 0x80;
                        anyButton = true;
                    }
                }
                if (anyButton) g_InputBindings.lastDevice = 1;
            }
        }
    }
    return g_BindingState;
}

} // namespace th18
