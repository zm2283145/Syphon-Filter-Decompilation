#include "game_draft.h"
#include "../../../include/sf/vector_reduce_ops.h"
sint32 sf_EGSMath_VectorFIXtoINT(uint32 input,uint32 output)
{
    uint32 value=*SF_DRAFT_PTR(volatile uint32,input);
    FUNCTION_MARKER(0x800D9500u,"SCUS_942.40");
    *SF_DRAFT_PTR(volatile uint32,output)=(sint32)value>=0?SF_REDUCE_SRA(value,12):0u-SF_REDUCE_SRA(0u-value,12);
    value=*SF_DRAFT_PTR(volatile uint32,input+4u);
    *SF_DRAFT_PTR(volatile uint32,output+4u)=(sint32)value>=0?SF_REDUCE_SRA(value,12):0u-SF_REDUCE_SRA(0u-value,12);
    value=*SF_DRAFT_PTR(volatile uint32,input+8u);
    *SF_DRAFT_PTR(volatile uint32,output+8u)=(sint32)value>=0?SF_REDUCE_SRA(value,12):0u-SF_REDUCE_SRA(0u-value,12);
    return 0;
}
sint32 sf_EGSMath_VectorHalf(uint32 input,uint32 output)
{
    uint32 value=*SF_DRAFT_PTR(volatile uint32,input);
    FUNCTION_MARKER(0x800D9DE4u,"SCUS_942.40");
    *SF_DRAFT_PTR(volatile uint32,output)=(sint32)value>=0?SF_REDUCE_SRA(value,1):0u-SF_REDUCE_SRA(0u-value,1);
    value=*SF_DRAFT_PTR(volatile uint32,input+4u);
    *SF_DRAFT_PTR(volatile uint32,output+4u)=(sint32)value>=0?SF_REDUCE_SRA(value,1):0u-SF_REDUCE_SRA(0u-value,1);
    value=*SF_DRAFT_PTR(volatile uint32,input+8u);
    *SF_DRAFT_PTR(volatile uint32,output+8u)=(sint32)value>=0?SF_REDUCE_SRA(value,1):0u-SF_REDUCE_SRA(0u-value,1);
    return 0;
}
