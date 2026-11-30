#include "sf/recovered.h"

/* Original mapped names are preserved; pointer layouts are authored views. */
SfOffset4 *ApplyTransposeMatrixLV(uint32_t *matrix, SfOffset4 *input, SfOffset4 *output);

int32_t EGSGeometry_ReverseTransformVector(SfOffset4 *input, uint32_t *matrix, SfOffset4 *output)
{
    ApplyTransposeMatrixLV(matrix, input, output);
    return 0;
}

#include "sf/recovered.h"

int32_t EGSGeometryFIX_VectorGetAngleFromXZPlane(SfOffset4 *input,uint32_t *output)
{
    int32_t horizontal;
    EGSMathFIX_VectorGetXZComponent(input,&horizontal);
#ifdef SF_PS1_MATCHING
    *output=0u-(uint32_t)ratan2((int32_t)input->word[1],horizontal);
#else
    /* The callback may change Y. Preserve the original post-call word read
     * and wrapping negation even for an arbitrary INT_MIN atan result. */
    *(volatile uint32_t *)output=0u-(uint32_t)ratan2((int32_t)((const volatile uint32_t *)input->word)[1],horizontal);
#endif
    return 0;
}

int32_t EGSGeometry_VectorGetXZAngleFromZAxis(SfOffset4 *input,uint32_t *output)
{
#ifdef SF_PS1_MATCHING
    *output=(uint32_t)ratan2((int32_t)input->word[0],(int32_t)input->word[2]);
#else
    int32_t x=(int32_t)((const volatile uint32_t *)input->word)[0];
    int32_t z=(int32_t)((const volatile uint32_t *)input->word)[2];
    *(volatile uint32_t *)output=(uint32_t)ratan2(x,z);
#endif
    return 0;
}
