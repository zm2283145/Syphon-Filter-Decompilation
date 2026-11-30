/* Explicit unverified math contracts, not recovered SDK implementations. */
#include "sf/recovered.h"
SfMatrix32 gEGSIdentityMatrix;
static uintptr_t owner_frame,owner_relative,owner_output;
static uint32_t seed,flags,transpose_result,multiply_result,count;
static uintptr_t events[2][32];
SF_API uintptr_t sf_test_sdk_rotation_identity_address(void){return (uintptr_t)&gEGSIdentityMatrix;}
SF_API void sf_test_sdk_rotation_configure(void *frame,void *relative,void *output,uint32_t value,uint32_t mutations,uint32_t transpose_return,uint32_t multiply_return)
{
    owner_frame=(uintptr_t)frame;owner_relative=(uintptr_t)relative;owner_output=(uintptr_t)output;
    seed=value;flags=mutations;transpose_result=transpose_return;multiply_result=multiply_return;count=0;
}
SF_API uint32_t sf_test_sdk_rotation_count(void){return count;}
SF_API uintptr_t sf_test_sdk_rotation_event(uint32_t index,uint32_t field){return index<count && index<2u && field<32u?events[index][field]:0;}
static void snapshot(const SfMatrix32 *matrix,uint32_t *values)
{
    uint32_t i;
    for(i=0;i<9;++i)values[i]=matrix->rotation[i];
    for(i=0;i<3;++i)values[9+i]=matrix->translation[i];
}
static void mutate(uintptr_t address,uint32_t value)
{
    uint32_t i;
    volatile SfMatrix32 *matrix=(volatile SfMatrix32 *)address;
    if(address!=0){
        for(i=0;i<9;++i)matrix->rotation[i]=(uint16_t)((uint32_t)matrix->rotation[i]^value^i);
        for(i=0;i<3;++i)matrix->translation[i]^=value+i;
    }
}
static void record(uint32_t kind,uintptr_t a,uintptr_t b,uintptr_t c,const uint32_t *first,const uint32_t *second)
{
    uint32_t i;
    for(i=0;i<32;++i)events[count][i]=0;
    events[count][0]=kind;events[count][1]=a;events[count][2]=b;events[count][3]=c;
    for(i=0;i<12;++i)events[count][5+i]=first[i];
    if(second)for(i=0;i<12;++i)events[count][17+i]=second[i];
    ++count;
}
int32_t TransposeMatrix(SfMatrix32 *input,SfMatrix32 *output)
{
    uint32_t i,values[12];
    const uint32_t index[9]={0,3,6,1,4,7,2,5,8};
    snapshot(input,values);record(1,(uintptr_t)input,(uintptr_t)output,0,values,0);
    for(i=0;i<9;++i)output->rotation[i]=(uint16_t)(values[index[i]]^seed^(i*0x321u));
    if(flags&1u)mutate((uintptr_t)input,seed^0x12340000u);
    if(flags&2u)mutate(owner_frame,seed^0x56780000u);
    if(flags&4u)output->padding_12=(uint16_t)(seed^0xabcd);
    /* Translations and usually padding remain uninitialized when output is
     * local scratch. The caller must fill its translations before Mul. */
    return (int32_t)transpose_result;
}
int32_t MulMatrix0(SfMatrix32 *left,SfMatrix32 *right,SfMatrix32 *output)
{
    uint32_t i,a[12],b[12];
    snapshot(left,a);snapshot(right,b);record(2,(uintptr_t)left,(uintptr_t)right,(uintptr_t)output,a,b);
    for(i=0;i<9;++i)output->rotation[i]=(uint16_t)((a[i]+b[(i+3)%9])^seed^a[9+i%3]^b[9+(i+1)%3]);
    for(i=0;i<3;++i)output->translation[i]=seed^(0x55550000u+i);
    if(flags&8u)mutate((uintptr_t)left,seed^0x33330000u);
    if(flags&16u)mutate((uintptr_t)right,seed^0x44440000u);
    if(flags&32u)mutate(owner_relative,seed^0x77770000u);
    if(flags&64u)output->padding_12=(uint16_t)(seed^0xdcba);
    return (int32_t)multiply_result;
}
