#include "sf/recovered.h"
int32_t EGSMath_VectorFIXtoINT(const SfVector3 *input,SfVector3 *output)
{
    uint32_t value=SF_REDUCE_READ(input,0);
    SF_REDUCE_WRITE(output,0,(int32_t)value>=0?SF_REDUCE_SRA(value,12):0u-SF_REDUCE_SRA(0u-value,12));
    value=SF_REDUCE_READ(input,1);
    SF_REDUCE_WRITE(output,1,(int32_t)value>=0?SF_REDUCE_SRA(value,12):0u-SF_REDUCE_SRA(0u-value,12));
    value=SF_REDUCE_READ(input,2);
    SF_REDUCE_WRITE(output,2,(int32_t)value>=0?SF_REDUCE_SRA(value,12):0u-SF_REDUCE_SRA(0u-value,12));
    return 0;
}
int32_t EGSMath_VectorHalf(const SfVector3 *input,SfVector3 *output)
{
    uint32_t value=SF_REDUCE_READ(input,0);
    SF_REDUCE_WRITE(output,0,(int32_t)value>=0?SF_REDUCE_SRA(value,1):0u-SF_REDUCE_SRA(0u-value,1));
    value=SF_REDUCE_READ(input,1);
    SF_REDUCE_WRITE(output,1,(int32_t)value>=0?SF_REDUCE_SRA(value,1):0u-SF_REDUCE_SRA(0u-value,1));
    value=SF_REDUCE_READ(input,2);
    SF_REDUCE_WRITE(output,2,(int32_t)value>=0?SF_REDUCE_SRA(value,1):0u-SF_REDUCE_SRA(0u-value,1));
    return 0;
}
