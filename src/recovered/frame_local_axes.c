#include "sf/frame_transform.h"
int32_t EGSFrameGetLocalAxes(SfAddress frame,SfAddress relative,SfVector3 *x_axis,SfVector3 *y_axis,SfVector3 *z_axis)
{
    SfMatrix32 matrix;
    SF_FRAME_ROTATION(frame,relative,&matrix);
    SF_AXIS_VECTOR(x_axis)->word[0]=(int16_t)SF_AXIS_MATRIX(&matrix)->rotation[0];
    SF_AXIS_VECTOR(x_axis)->word[1]=(int16_t)SF_AXIS_MATRIX(&matrix)->rotation[3];
    SF_AXIS_VECTOR(x_axis)->word[2]=(int16_t)SF_AXIS_MATRIX(&matrix)->rotation[6];
    SF_AXIS_VECTOR(y_axis)->word[0]=(int16_t)SF_AXIS_MATRIX(&matrix)->rotation[1];
    SF_AXIS_VECTOR(y_axis)->word[1]=(int16_t)SF_AXIS_MATRIX(&matrix)->rotation[4];
    SF_AXIS_VECTOR(y_axis)->word[2]=(int16_t)SF_AXIS_MATRIX(&matrix)->rotation[7];
    SF_AXIS_VECTOR(z_axis)->word[0]=(int16_t)SF_AXIS_MATRIX(&matrix)->rotation[2];
    SF_AXIS_VECTOR(z_axis)->word[1]=(int16_t)SF_AXIS_MATRIX(&matrix)->rotation[5];
    SF_AXIS_VECTOR(z_axis)->word[2]=(int16_t)SF_AXIS_MATRIX(&matrix)->rotation[8];
    return 0;
}
