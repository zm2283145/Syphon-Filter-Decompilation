#include "sf/frame_transform.h"
sint32 sf_EGSFrameGetLocalAxes(uint32 frame,uint32 relative,uint32 x_axis,uint32 y_axis,uint32 z_axis)
{
    uint32 *x=SF_DRAFT_PTR(uint32,x_axis);
    uint32 *y=SF_DRAFT_PTR(uint32,y_axis);
    uint32 *z=SF_DRAFT_PTR(uint32,z_axis);
    sint16 matrix[16];
    sf_EGSFrameGetRotationMatrix(frame,relative,sf_draft_guest_address(matrix));
    x[0]=matrix[0];
    x[1]=matrix[3];
    x[2]=matrix[6];
    y[0]=matrix[1];
    y[1]=matrix[4];
    y[2]=matrix[7];
    z[0]=matrix[2];
    z[1]=matrix[5];
    z[2]=matrix[8];
    return 0;
}
