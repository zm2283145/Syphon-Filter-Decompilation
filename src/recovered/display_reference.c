#include "sf/recovered.h"
void EGSAnimSetReferenceAnim(uint32_t reference_animation)
{
    gCameraArray.reference_animation_9c=reference_animation;
}
SfDefaultCameraPrefix *EGSDisplayGetDefaultCamera(void)
{
    return &gCameraArray;
}
void EGSDisplayRegisterScrimModel(uint32_t model)
{
    gScrimModel=model;
}
