#include "sf/recovered.h"
int32_t EGSFrameGetMatrix(SfAddress frame,SfAddress relative,uint32_t *matrix)
{
    SfMatrix32 *output=(SfMatrix32 *)matrix;
    if(relative==frame){
#ifdef SF_PS1_MATCHING
        *output=gEGSIdentityMatrix;
#else
        sf_get_matrix_copy(output,&gEGSIdentityMatrix,3);
#endif
    }else if(relative==0){
#ifdef SF_PS1_MATCHING
        *output=*(const SfMatrix32 *)SF_MATRIX_FRAME(frame);
#else
        sf_get_matrix_copy(output,SF_MATRIX_FRAME(frame),4);
#endif
    }else if(frame==0){
        EGSMath_MatrixInvert(SF_MATRIX_FRAME(relative),output);
    }else{
        SfMatrix32 inverse;
        EGSMath_MatrixInvert(SF_MATRIX_FRAME(relative),&inverse);
        CompMatrixLV(&inverse,SF_MATRIX_FRAME(frame),output);
    }
#ifdef SF_PS1_MATCHING
    SF_MATRIX_ACCESS(output)->rotation[1]=(uint16_t)(0u-SF_MATRIX_ACCESS(output)->rotation[1]);
    SF_MATRIX_ACCESS(output)->rotation[3]=(uint16_t)(0u-SF_MATRIX_ACCESS(output)->rotation[3]);
    SF_MATRIX_ACCESS(output)->rotation[5]=(uint16_t)(0u-SF_MATRIX_ACCESS(output)->rotation[5]);
    SF_MATRIX_ACCESS(output)->rotation[7]=(uint16_t)(0u-SF_MATRIX_ACCESS(output)->rotation[7]);
    SF_MATRIX_ACCESS(output)->translation[1]=0u-SF_MATRIX_ACCESS(output)->translation[1];
#else
    sf_get_matrix_adjust(output);
#endif
    return 0;
}
