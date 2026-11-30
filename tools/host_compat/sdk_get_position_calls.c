/* Explicit unverified matrix dependencies, only for caller comparison. */
#include "sf/recovered.h"
static uint32_t owner_frame,owner_relative,owner_output,seed,flags,invert_result,apply_result;
static uint32_t count;
static uintptr_t events[2][20];
SF_API void sf_test_sdk_get_position_configure(uint32_t frame,uint32_t relative,uint32_t output,uint32_t value,uint32_t mutations,uint32_t inverse_return,uint32_t apply_return)
{
    owner_frame=frame;owner_relative=relative;owner_output=output;seed=value;flags=mutations;
    invert_result=inverse_return;apply_result=apply_return;count=0;
}
SF_API uint32_t sf_test_sdk_get_position_count(void){return count;}
SF_API uintptr_t sf_test_sdk_get_position_event(uint32_t index,uint32_t field){return index<count && index<2u && field<20u?events[index][field]:0;}
static void mutate_frame(uint32_t address,uint32_t value)
{
    uint32_t i;
    if(address!=0)for(i=0;i<3;++i)((volatile uint32_t *)(uintptr_t)(address+0x14u))[i]^=value+i;
}
#ifdef SF_SDK_GET_POSITION_CONTRACT_TEST
int32_t EGSMath_MatrixInvert(const SfFrame *input,SfMatrix32 *output)
{
    uint32_t i,values[8],before[3];
    const uint32_t *source=(const uint32_t *)input;
    uint32_t *position=(uint32_t *)(uintptr_t)owner_output;
    for(i=0;i<8;++i)values[i]=source[i];
    for(i=0;i<3;++i)before[i]=position[i];
    events[count][0]=1;events[count][1]=(uintptr_t)input;events[count][2]=(uintptr_t)output;events[count][3]=0;events[count][4]=0;
    for(i=0;i<8;++i)events[count][5+i]=values[i];
    for(i=0;i<3;++i)events[count][13+i]=before[i];
    for(i=16;i<20;++i)events[count][i]=0;
    ++count;
    if(flags&1u)for(i=0;i<3;++i)position[i]^=seed+i;
    if(flags&2u)mutate_frame(owner_relative,seed^0xabcdef00u);
    if(flags&4u)mutate_frame(owner_frame,seed^0xfedcba00u);
    /* The null-frame branch never calls ApplyMatrixLV and needs no rotation
     * initialization. Padding remains uninitialized in both branches. */
    if(owner_frame!=0)for(i=0;i<9;++i)output->rotation[i]=(uint16_t)(values[i%8]^seed^(0x104u*i));
    for(i=0;i<3;++i)output->translation[i]=values[5+i]^seed^(0x11110000u+i);
    return (int32_t)invert_result;
}
#endif

int32_t ApplyMatrixLV(SfMatrix32 *matrix,const SfVector3 *input,SfVector3 *output)
{
    uint32_t i,values[3];
    events[count][0]=2;events[count][1]=(uintptr_t)matrix;events[count][2]=(uintptr_t)input;events[count][3]=(uintptr_t)output;events[count][4]=0;
    for(i=0;i<9;++i)events[count][5+i]=(uint16_t)matrix->rotation[i];
    for(i=0;i<3;++i){events[count][14+i]=matrix->translation[i];values[i]=input->word[i];events[count][17+i]=values[i];}
    ++count;
    for(i=0;i<3;++i)output->word[i]=values[i]^seed^((uint32_t)(uint16_t)matrix->rotation[2+i*3]*0x101u);
    if(flags&8u)for(i=0;i<3;++i)matrix->translation[i]^=0x55667788u^seed^i;
    if(flags&16u)mutate_frame(owner_frame,seed^0x55550000u);
    if(flags&32u)mutate_frame(owner_relative,seed^0xaaaa0000u);
    return (int32_t)apply_result;
}
