#include "sf/frame_transform.h"
int32_t EGSFrameTransformVector(const SfVector3 *point,SfAddress frame,SfAddress relative,SfVector3 *output)
{
    SfMatrix32 matrix;
    int32_t status;
    status=SF_FRAME_ROTATION(frame,relative,&matrix);
    (void)ApplyMatrixLV(&matrix,point,output);
    return status;
}
