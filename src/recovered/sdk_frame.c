#include "sf/recovered.h"

void GsInitCoordinate2(uint32_t parent,uint32_t output_word)
{
#ifdef SF_PS1_MATCHING
    SfGsCoordinate80 *output = SF_GS_COORDINATE(output_word);
    output->matrix04 = GsIDMATRIX;
#else
    volatile SfGsCoordinate80 *output = SF_GS_COORDINATE(output_word);
    uint32_t first = GsIDMATRIX.words[0];
    uint32_t second = GsIDMATRIX.words[1];
    uint32_t third = GsIDMATRIX.words[2];
    /* Preserve the original three/three/two-word copy order for overlapping RAM. */
    output->matrix04.words[0] = first;
    output->matrix04.words[1] = second;
    output->matrix04.words[2] = third;
    first = GsIDMATRIX.words[3];
    second = GsIDMATRIX.words[4];
    third = GsIDMATRIX.words[5];
    output->matrix04.words[3] = first;
    output->matrix04.words[4] = second;
    output->matrix04.words[5] = third;
    first = GsIDMATRIX.words[6];
    second = GsIDMATRIX.words[7];
    output->matrix04.words[6] = first;
    output->matrix04.words[7] = second;
#endif
    output->parent72 = parent;
    output->flags00 = 0;
    if (parent >= 2u)
        SF_GS_COORDINATE(output->parent72)->child76 = output_word;
}

int32_t EGSFrameGetPosition(const SfFrame *frame,const SfFrame *relative,SfVector3 *position)
{
    if (relative == frame) {
        SF_GET_POSITION_ACCESS(SfVector3,position)->word[0] = 0;
        SF_GET_POSITION_ACCESS(SfVector3,position)->word[1] = 0;
        SF_GET_POSITION_ACCESS(SfVector3,position)->word[2] = 0;
    } else if (relative == NULL) {
        SF_GET_POSITION_ACCESS(SfVector3,position)->word[0] = SF_GET_POSITION_ACCESS(const SfFrame,frame)->x_14;
        SF_GET_POSITION_ACCESS(SfVector3,position)->word[1] = SF_GET_POSITION_ACCESS(const SfFrame,frame)->y_18;
        SF_GET_POSITION_ACCESS(SfVector3,position)->word[2] = SF_GET_POSITION_ACCESS(const SfFrame,frame)->z_1c;
    } else if (frame == NULL) {
        SfMatrix32 inverse;
        EGSMath_MatrixInvert(relative,&inverse);
        SF_GET_POSITION_ACCESS(SfVector3,position)->word[0] = inverse.translation[0];
        SF_GET_POSITION_ACCESS(SfVector3,position)->word[1] = inverse.translation[1];
        SF_GET_POSITION_ACCESS(SfVector3,position)->word[2] = inverse.translation[2];
    } else {
        SfMatrix32 inverse;
        SF_GET_POSITION_ACCESS(SfVector3,position)->word[0] = SF_GET_POSITION_ACCESS(const SfFrame,frame)->x_14;
        SF_GET_POSITION_ACCESS(SfVector3,position)->word[1] = SF_GET_POSITION_ACCESS(const SfFrame,frame)->y_18;
        SF_GET_POSITION_ACCESS(SfVector3,position)->word[2] = SF_GET_POSITION_ACCESS(const SfFrame,frame)->z_1c;
        EGSMath_MatrixInvert(relative,&inverse);
        ApplyMatrixLV(&inverse,position,position);
        SF_GET_POSITION_ACCESS(SfVector3,position)->word[0] += inverse.translation[0];
        SF_GET_POSITION_ACCESS(SfVector3,position)->word[1] += inverse.translation[1];
        SF_GET_POSITION_ACCESS(SfVector3,position)->word[2] += inverse.translation[2];
    }
    SF_GET_POSITION_ACCESS(SfVector3,position)->word[1] = 0u - SF_GET_POSITION_ACCESS(SfVector3,position)->word[1];
    return 0;
}

int32_t EGSFrameSetPosition(SfFrame *frame, SfAddress relative, const SfVector3 *position)
{
    int32_t result;
    if (SF_POSITION_NODE(frame) != 0) {
        SfVector3 transformed;
        result = EGSFrameTransformPoint(position, relative, SF_POSITION_PTR(SF_POSITION_NODE(frame))->parent, &transformed);
        transformed.word[1] = 0u - transformed.word[1];
        SF_POSITION_PTR(SF_POSITION_NODE(frame))->x_14 = transformed.word[0];
        SF_POSITION_PTR(SF_POSITION_NODE(frame))->y_18 = transformed.word[1];
        SF_POSITION_PTR(SF_POSITION_NODE(frame))->z_1c = transformed.word[2];
        SF_POSITION_PTR(SF_POSITION_NODE(frame))->dirty_2c = 1;
    } else {
        SfVector3 transformed;
        result = EGSFrameTransformPoint(position, relative, 0, &transformed);
        transformed.word[1] = 0u - transformed.word[1];
        frame->x_14 = transformed.word[0];
        frame->y_18 = transformed.word[1];
        frame->z_1c = transformed.word[2];
    }
    return result;
}

int32_t EGSFrameGetOrientation(SfAddress frame,SfAddress relative,SfVector3 *orientation)
{
    SfMatrix32 matrix;
    int32_t result=EGSFrameGetRotationMatrix((SfMatrix32 *)(uintptr_t)frame,(SfMatrix32 *)(uintptr_t)relative,&matrix);
    orientation->word[0]=(uint32_t)(int32_t)(int16_t)matrix.rotation[2];
    orientation->word[1]=(uint32_t)(int32_t)(int16_t)matrix.rotation[5];
    orientation->word[2]=(uint32_t)(int32_t)(int16_t)matrix.rotation[8];
    return result;
}

int32_t EGSFrameGetRotationMatrix(SfMatrix32 *frame,SfMatrix32 *relative,SfMatrix32 *output)
{
    if (relative == frame) {
        SF_ROTATION_ACCESS(output)->rotation[0] = SF_ROTATION_ACCESS(&gEGSIdentityMatrix)->rotation[0];
        SF_ROTATION_ACCESS(output)->rotation[1] = SF_ROTATION_ACCESS(&gEGSIdentityMatrix)->rotation[1];
        SF_ROTATION_ACCESS(output)->rotation[2] = SF_ROTATION_ACCESS(&gEGSIdentityMatrix)->rotation[2];
        SF_ROTATION_ACCESS(output)->rotation[3] = SF_ROTATION_ACCESS(&gEGSIdentityMatrix)->rotation[3];
        SF_ROTATION_ACCESS(output)->rotation[4] = SF_ROTATION_ACCESS(&gEGSIdentityMatrix)->rotation[4];
        SF_ROTATION_ACCESS(output)->rotation[5] = SF_ROTATION_ACCESS(&gEGSIdentityMatrix)->rotation[5];
        SF_ROTATION_ACCESS(output)->rotation[6] = SF_ROTATION_ACCESS(&gEGSIdentityMatrix)->rotation[6];
        SF_ROTATION_ACCESS(output)->rotation[7] = SF_ROTATION_ACCESS(&gEGSIdentityMatrix)->rotation[7];
        SF_ROTATION_ACCESS(output)->rotation[8] = SF_ROTATION_ACCESS(&gEGSIdentityMatrix)->rotation[8];
    } else if (relative == NULL) {
        SF_ROTATION_ACCESS(output)->rotation[0] = SF_ROTATION_ACCESS(frame)->rotation[0];
        SF_ROTATION_ACCESS(output)->rotation[1] = SF_ROTATION_ACCESS(frame)->rotation[1];
        SF_ROTATION_ACCESS(output)->rotation[2] = SF_ROTATION_ACCESS(frame)->rotation[2];
        SF_ROTATION_ACCESS(output)->rotation[3] = SF_ROTATION_ACCESS(frame)->rotation[3];
        SF_ROTATION_ACCESS(output)->rotation[4] = SF_ROTATION_ACCESS(frame)->rotation[4];
        SF_ROTATION_ACCESS(output)->rotation[5] = SF_ROTATION_ACCESS(frame)->rotation[5];
        SF_ROTATION_ACCESS(output)->rotation[6] = SF_ROTATION_ACCESS(frame)->rotation[6];
        SF_ROTATION_ACCESS(output)->rotation[7] = SF_ROTATION_ACCESS(frame)->rotation[7];
        SF_ROTATION_ACCESS(output)->rotation[8] = SF_ROTATION_ACCESS(frame)->rotation[8];
    } else if (frame == NULL) {
        TransposeMatrix(relative,output);
        SF_ROTATION_ACCESS(output)->translation[0] = SF_ROTATION_ACCESS(relative)->translation[0];
        SF_ROTATION_ACCESS(output)->translation[1] = SF_ROTATION_ACCESS(relative)->translation[1];
        SF_ROTATION_ACCESS(output)->translation[2] = SF_ROTATION_ACCESS(relative)->translation[2];
    } else {
        SfMatrix32 inverse;
        TransposeMatrix(relative,&inverse);
        inverse.translation[0] = SF_ROTATION_ACCESS(relative)->translation[0];
        inverse.translation[1] = SF_ROTATION_ACCESS(relative)->translation[1];
        inverse.translation[2] = SF_ROTATION_ACCESS(relative)->translation[2];
        MulMatrix0(&inverse,frame,output);
    }
    SF_ROTATION_FINAL_ACCESS(output)->translation[0] = 0;
    SF_ROTATION_FINAL_ACCESS(output)->translation[1] = 0;
    SF_ROTATION_FINAL_ACCESS(output)->translation[2] = 0;
    SF_ROTATION_FINAL_ACCESS(output)->rotation[1] = (uint16_t)(0u - SF_ROTATION_FINAL_ACCESS(output)->rotation[1]);
    SF_ROTATION_FINAL_ACCESS(output)->rotation[3] = (uint16_t)(0u - SF_ROTATION_FINAL_ACCESS(output)->rotation[3]);
    SF_ROTATION_FINAL_ACCESS(output)->rotation[5] = (uint16_t)(0u - SF_ROTATION_FINAL_ACCESS(output)->rotation[5]);
    SF_ROTATION_FINAL_ACCESS(output)->rotation[7] = (uint16_t)(0u - SF_ROTATION_FINAL_ACCESS(output)->rotation[7]);
    SF_ROTATION_FINAL_ACCESS(output)->translation[1] = 0u - SF_ROTATION_FINAL_ACCESS(output)->translation[1];
    return 0;
}
