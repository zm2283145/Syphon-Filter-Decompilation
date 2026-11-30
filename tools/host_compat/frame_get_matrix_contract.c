/* Isolated adversarial ABI contracts only. No recovered GTE/numerical claim. */
#include "sf/recovered.h"
#ifndef SF_FRAME_GET_MATRIX_CONTRACT_TEST
#error This provider is an isolated unverified test contract, not production math
#endif
static uintptr_t owners[3],events[2][32];
static uint32_t seed,flags,results[2],count;
SF_API void sf_test_get_matrix_configure(uintptr_t frame,uintptr_t relative,uintptr_t output,uint32_t value,uint32_t mutations,uint32_t invert_result,uint32_t compose_result)
{owners[0]=frame;owners[1]=relative;owners[2]=output;seed=value;flags=mutations;results[0]=invert_result;results[1]=compose_result;count=0;}
SF_API uint32_t sf_test_get_matrix_count(void){return count;}
SF_API uintptr_t sf_test_get_matrix_event(uint32_t index,uint32_t field){return index<count&&index<2u&&field<32u?events[index][field]:0;}
static void mutate(uintptr_t address,uint32_t value)
{
    uint32_t i;if(address==0)return;
    for(i=0;i<8;++i)sf_get_matrix_write_word((uint8_t *)address+4u*i,sf_get_matrix_read_word((uint8_t *)address+4u*i)^value^i);
}
static void snapshot(const SfMatrix32 *matrix,uint32_t values[12])
{
    uint32_t i;for(i=0;i<9;++i)values[i]=sf_get_matrix_read_half((const uint8_t *)matrix+2u*i);
    for(i=0;i<3;++i)values[9+i]=sf_get_matrix_read_word((const uint8_t *)matrix+20u+4u*i);
    /* Deliberately never read padding_12 from an uninitialized local matrix. */
}
static void record(uint32_t kind,uintptr_t a,uintptr_t b,uintptr_t c,const uint32_t *first,uint32_t na,const uint32_t *second,uint32_t nb)
{
    uint32_t i;uintptr_t *row=events[count];for(i=0;i<32;++i)row[i]=0;
    row[0]=kind;row[1]=a;row[2]=b;row[3]=c;
    for(i=0;i<na;++i)row[4+i]=first[i];
    for(i=0;i<nb;++i)row[16+i]=second[i];
    ++count;
}
int32_t EGSMath_MatrixInvert(const SfFrame *input,SfMatrix32 *output)
{
    uint32_t i,values[8];for(i=0;i<8;++i)values[i]=sf_get_matrix_read_word((const uint8_t *)input+4u*i);
    record(1,(uintptr_t)input,(uintptr_t)output,0,values,8,0,0);
    if(flags&1u)mutate((uintptr_t)input,seed^0x12340000u);
    if(flags&2u)mutate(owners[0],seed^0x56780000u);
    if(flags&4u)mutate(owners[2],seed^0x9abc0000u);
    for(i=0;i<9;++i)sf_get_matrix_write_half((uint8_t *)output+2u*i,values[i%8]^seed^(i*0x104u));
    for(i=0;i<3;++i)sf_get_matrix_write_word((uint8_t *)output+20u+4u*i,values[5+i]^seed^(0x11110000u+i));
    if(flags&8u)sf_get_matrix_write_half((uint8_t *)output+18u,seed^0xabcd);
    return(int32_t)results[0];
}
int32_t CompMatrixLV(SfMatrix32 *left,const SfFrame *right,SfMatrix32 *output)
{
    uint32_t i,a[12],b[8];snapshot(left,a);for(i=0;i<8;++i)b[i]=sf_get_matrix_read_word((const uint8_t *)right+4u*i);
    record(2,(uintptr_t)left,(uintptr_t)right,(uintptr_t)output,a,12,b,8);
    if(flags&16u){for(i=0;i<9;++i)sf_get_matrix_write_half((uint8_t *)left+2u*i,sf_get_matrix_read_half((const uint8_t *)left+2u*i)^seed^i);for(i=0;i<3;++i)sf_get_matrix_write_word((uint8_t *)left+20u+4u*i,sf_get_matrix_read_word((const uint8_t *)left+20u+4u*i)^(seed+i));}
    if(flags&32u)mutate((uintptr_t)right,seed^0xdef00000u);
    for(i=0;i<9;++i)sf_get_matrix_write_half((uint8_t *)output+2u*i,(a[i]+b[i%8])^seed^(0x321u*i));
    for(i=0;i<3;++i)sf_get_matrix_write_word((uint8_t *)output+20u+4u*i,a[9+i]^b[5+i]^seed);
    if(flags&64u)sf_get_matrix_write_half((uint8_t *)output+18u,seed^0xdcba);
    if(flags&128u)mutate(owners[1],seed^0xfedc0000u);
    return(int32_t)results[1];
}
