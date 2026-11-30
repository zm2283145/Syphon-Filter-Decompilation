#include "sf/recovered.h"

int32_t GameSysJoystickSetMode(int32_t mode)
{
    int32_t previous = sf_joystick_control.mode;
    int32_t index;
    sf_joystick_control.mode = mode;
    sf_joystick_control.bindings = (SfAddress)(uintptr_t)mJoyBtnInfo[mode];
    for (index = 0; index < 16; ++index)
        ((SfJoystickBinding *)(uintptr_t)sf_joystick_control.bindings)[index].state_word = mJoyBtnInfo[previous][index].state_word;
    return previous;
}

int32_t GameSysJoystickGetMode(void)
{
    return sf_joystick_control.mode;
}
