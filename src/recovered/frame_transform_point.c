#include "sf/frame_transform.h"
int32_t EGSFrameTransformPoint(const SfVector3 *point,SfAddress frame,SfAddress relative,SfVector3 *output)
{
    uint32_t matrix[8];
    int32_t status;
    uint32_t z;
    status=EGSFrameGetMatrix(frame,relative,matrix);
    (void)ApplyMatrixLV((SfMatrix32 *)matrix,point,output);
    SF_FRAME_W32(output,0,SF_FRAME_R32(output,0)+SF_FRAME_R32(matrix,5));
    z=SF_FRAME_R32(output,2);
    SF_FRAME_W32(output,1,SF_FRAME_R32(output,1)+SF_FRAME_R32(matrix,6));
    SF_FRAME_W32(output,2,z+SF_FRAME_R32(matrix,7));
    return status;
}
