#include "sf/recovered.h"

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
