#include "sf/recovered.h"

int32_t sub_8001C838(int32_t mode, uint8_t enabled)
{
    int32_t priority = ((int32_t *)(uintptr_t)sf_game_camera_control.joystick_priorities_7c)[mode];
    int32_t highest;
    if (enabled == 0) {
        if ((sf_game_camera_control.joystick_requests_6c & SF_CAMERA_MODE_BIT(priority)) == 0)
            return 0;
        sf_game_camera_control.joystick_requests_6c &= ~SF_CAMERA_MODE_BIT(priority);
    } else
        sf_game_camera_control.joystick_requests_6c |= SF_CAMERA_MODE_BIT(priority);
    for (highest = SF_CAMERA_MAX_REQUESTED_MODE; highest >= 0; --highest) {
        if ((sf_game_camera_control.joystick_requests_6c & (1u << highest)) != 0) {
            GameSysJoystickSetMode(((int32_t *)(uintptr_t)sf_game_camera_control.joystick_modes_80)[highest]);
            sf_game_camera_control.joystick_mode_68 = ((int32_t *)(uintptr_t)sf_game_camera_control.joystick_modes_80)[highest];
            return 1;
        }
    }
    GameSysJoystickSetMode(5);
    sf_game_camera_control.joystick_mode_68 = 5;
    return 1;
}

int32_t GameCameraGetMode(void)
{
    return sf_game_camera_control.mode_58;
}

int32_t GameCameraGetAction(void)
{
    return sf_game_camera_control.action_60;
}

int32_t sub_8001C780(int32_t mode, uint8_t enabled, uint8_t *unused_option, uint32_t *context)
{
    int32_t highest;
    (void)unused_option;
    if (enabled == 0) {
        if ((sf_game_camera_control.requested_modes_64 & SF_CAMERA_MODE_BIT(mode)) == 0)
            return 0;
        sf_game_camera_control.requested_modes_64 &= ~SF_CAMERA_MODE_BIT(mode);
    } else
        sf_game_camera_control.requested_modes_64 |= SF_CAMERA_MODE_BIT(mode);
    for (highest = SF_CAMERA_MAX_REQUESTED_MODE; highest >= 0; --highest) {
        if ((sf_game_camera_control.requested_modes_64 & (1u << highest)) != 0) {
            if (mode < highest)
                return 0;
            *context = ((uint32_t *)(uintptr_t)sf_game_camera_control.mode_contexts_78)[highest];
            return 1;
        }
    }
    return 0;
}

int32_t GameCameraSetModeDefault(uint8_t enabled, SfAddress object, int8_t option)
{
    uint8_t checked_option = (uint8_t)option;
    uint32_t context;
    if ((uint8_t)sub_8001C780(0, enabled, &checked_option, &context) == 1) {
        if (object != 0)
            sf_game_camera_control.activation_object = object;
        sub_8001B584(context, enabled, checked_option);
    }
    sub_8001C838(0, enabled);
    return 1;
}

int32_t CameraActivate(SfCamera *camera, uint8_t enabled)
{
    uint8_t result = 1;
    int32_t slot;
    if (enabled == 1)
        CameraActivate(camera, 0);
    if (camera == NULL)
        result = 0;
    else {
        for (slot = 0; slot < 2; ++slot) {
            if (enabled == 1) {
                if (gCameraList[slot] == 0) {
                    gCameraList[slot] = (SfAddress)(uintptr_t)camera;
                    break;
                }
            } else if (gCameraList[slot] == (SfAddress)(uintptr_t)camera) {
                gCameraList[slot] = 0;
                break;
            }
        }
        if (slot >= 2)
            result = 0;
    }
    return result;
}

int32_t GameCameraActivate(uint8_t enabled, SfAddress object)
{
    int32_t result;
    if (enabled != 0) {
        if (object == 0) {
            result = (int32_t)sf_game_camera_control.activation_object;
            if (result == 0)
                goto finished;
        } else
            sf_game_camera_control.activation_object = object;
        if (sf_game_camera_control.mode_58 == -1)
            GameCameraSetModeDefault(1, object, 1);
    }
    result = CameraActivate(gCamera, enabled);
finished:
    return result;
}

int32_t GameCameraActivateAndDisplay(uint8_t enabled, SfAddress object)
{
    GameCameraActivate(enabled, object);
    return GameCameraDisplay(enabled);
}

int32_t GameCameraDisplay(uint8_t enabled)
{
    return CameraDisplay(gCamera, enabled);
}

uint32_t CameraActivateAndDisplay(SfCamera *camera, uint8_t enabled)
{
    uint32_t result = (uint8_t)CameraActivate(camera, enabled);
    if (result == 1u)
        result = (uint8_t)CameraDisplay(camera, enabled);
    return result;
}
