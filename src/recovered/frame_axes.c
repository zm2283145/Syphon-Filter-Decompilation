#include "sf/recovered.h"

/* MAP names confirmed; all C/type/local source ownership remains authored. */
int32_t EGSFrameGetLocalX(SfMatrix32 *frame,SfMatrix32 *relative,SfVector3 *output)
{
    SfMatrix32 matrix;
    EGSFrameGetRotationMatrix(frame,relative,&matrix);
    SF_AXIS_VECTOR(output)->word[0]=(int16_t)SF_AXIS_MATRIX(&matrix)->rotation[0];
    SF_AXIS_VECTOR(output)->word[1]=(int16_t)SF_AXIS_MATRIX(&matrix)->rotation[3];
    SF_AXIS_VECTOR(output)->word[2]=(int16_t)SF_AXIS_MATRIX(&matrix)->rotation[6];
    return 0;
}

int32_t EGSFrameGetLocalY(SfMatrix32 *frame,SfMatrix32 *relative,SfVector3 *output)
{
    SfMatrix32 matrix;
    EGSFrameGetRotationMatrix(frame,relative,&matrix);
    SF_AXIS_VECTOR(output)->word[0]=(int16_t)SF_AXIS_MATRIX(&matrix)->rotation[1];
    SF_AXIS_VECTOR(output)->word[1]=(int16_t)SF_AXIS_MATRIX(&matrix)->rotation[4];
    SF_AXIS_VECTOR(output)->word[2]=(int16_t)SF_AXIS_MATRIX(&matrix)->rotation[7];
    return 0;
}

int32_t EGSFrameGetLocalZ(SfMatrix32 *frame,SfMatrix32 *relative,SfVector3 *output)
{
    SfMatrix32 matrix;
    EGSFrameGetRotationMatrix(frame,relative,&matrix);
    SF_AXIS_VECTOR(output)->word[0]=(int16_t)SF_AXIS_MATRIX(&matrix)->rotation[2];
    SF_AXIS_VECTOR(output)->word[1]=(int16_t)SF_AXIS_MATRIX(&matrix)->rotation[5];
    SF_AXIS_VECTOR(output)->word[2]=(int16_t)SF_AXIS_MATRIX(&matrix)->rotation[8];
    return 0;
}
