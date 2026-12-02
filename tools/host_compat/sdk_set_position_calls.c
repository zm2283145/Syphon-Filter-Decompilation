#ifndef SF_FRAME_SDK_CONTRACT_TEST
/* Explicit unverified dependency contract for caller testing only. */
#include "sf/recovered.h"
static uint32_t config[8];
static uintptr_t event[7];
static uint32_t count;
SF_API void sf_test_sdk_set_position_configure(const uint32_t *values)
{
    uint32_t i;
    for(i=0;i<8;++i)config[i]=values[i];
    count=0;
}
SF_API uint32_t sf_test_sdk_set_position_count(void){return count;}
SF_API uintptr_t sf_test_sdk_set_position_event(uint32_t i){return i<7?event[i]:0;}
#ifndef SF_REAL_FRAME_TRANSFORM_POINT
int32_t EGSFrameTransformPoint(const SfVector3 *input,SfAddress from,SfAddress to,SfVector3 *output)
{
    uint32_t i,values[3];
    volatile SfFrame *owner=(volatile SfFrame *)(uintptr_t)config[0];
    for(i=0;i<3;++i)values[i]=input->word[i];
    event[0]=(uintptr_t)input;event[1]=from;event[2]=to;event[3]=(uintptr_t)output;
    for(i=0;i<3;++i)event[4+i]=values[i];
    ++count;
    if(config[2]&1u)for(i=0;i<3;++i)((SfVector3 *)(uintptr_t)input)->word[i]=values[i]^(0x12340000u+i);
    if(config[2]&2u){owner->x_14=0x11111111u;owner->y_18=0x22222222u;owner->z_1c=0x33333333u;*(uint8_t *)(uintptr_t)(config[0]+0x2cu)=0x6a;}
    if(config[2]&4u)owner->node=config[1];
    for(i=0;i<3;++i)output->word[i]=config[4+i];
    return (int32_t)config[3];
}
#endif
#endif
