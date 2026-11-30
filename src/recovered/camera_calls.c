#include "sf/recovered.h"

uint32_t CameraActivateAndDisplay(SfCamera *camera, uint8_t enabled)
{
    uint32_t result = (uint8_t)CameraActivate(camera, enabled);
    if (result == 1u)
        result = (uint8_t)CameraDisplay(camera, enabled);
    return result;
}
