#include "sf/recovered.h"
#include "game_draft.h"
static uint32_t configured_delta,flags,get_return,set_return,values[3],calls;
static uintptr_t events[2][10];
SF_API void sf_test_move_configure(uint32_t delta,uint32_t mutations,uint32_t getter,uint32_t setter,const uint32_t *position)
{
    uint32_t i,j;
    configured_delta=delta;flags=mutations;get_return=getter;set_return=setter;calls=0;
    for(i=0;i<3;++i)values[i]=position[i];
    for(i=0;i<2;++i)for(j=0;j<10;++j)events[i][j]=0;
}
SF_API uint32_t sf_test_move_count(void){return calls;}
SF_API uintptr_t sf_test_move_event(uint32_t index,uint32_t field){return events[index][field];}
static void record(uint32_t kind,uintptr_t frame,uintptr_t relative,uintptr_t position)
{
    uint32_t i;
    events[calls][0]=kind;events[calls][1]=frame;events[calls][2]=relative;events[calls][3]=position;
    for(i=0;i<3;++i){
        events[calls][4+i]=*SF_DRAFT_PTR(volatile uint32,configured_delta+4u*i);
        if(kind==2)events[calls][7+i]=((volatile uint32_t *)position)[i];
    }
    ++calls;
}
int32_t EGSFrameGetPosition(const SfFrame *frame,const SfFrame *relative,SfVector3 *position)
{
    uint32_t i;
    record(1,(uintptr_t)frame,(uintptr_t)relative,(uintptr_t)position);
    if(flags&1u)for(i=0;i<3;++i)*SF_DRAFT_PTR(volatile uint32,configured_delta+4u*i)=0x12340000u+i;
    if(flags&2u)for(i=0;frame&&i<3;++i)((volatile uint32_t *)frame)[i]=0x24680000u+i;
    if(flags&4u)for(i=0;relative&&i<3;++i)((volatile uint32_t *)relative)[i]=0x369a0000u+i;
    for(i=0;i<3;++i)SF_MOVE_ACCESS(SfVector3,position)->word[i]=values[i];
    return (int32_t)get_return;
}
int32_t EGSFrameSetPosition(SfFrame *frame,SfAddress relative,const SfVector3 *position)
{
    uint32_t i;
    record(2,(uintptr_t)frame,relative,(uintptr_t)position);
    if(flags&8u)for(i=0;i<3;++i)((volatile uint32_t *)position)[i]=0x456b0000u+i;
    if(flags&16u)for(i=0;frame&&i<3;++i)((volatile uint32_t *)frame)[i]=0x567c0000u+i;
    if(flags&32u)for(i=0;relative&&i<3;++i)*SF_DRAFT_PTR(volatile uint32,relative+4u*i)=0x678d0000u+i;
    return (int32_t)set_return;
}
sint32 sf_EGSFrameGetPosition(uint32 frame,uint32 relative,uint32 output)
{
    return EGSFrameGetPosition(SF_DRAFT_PTR(SfFrame,frame),SF_DRAFT_PTR(SfFrame,relative),SF_DRAFT_PTR(SfVector3,output));
}
sint32 sf_EGSFrameSetPosition(uint32 frame,uint32 relative,uint32 position)
{
    return EGSFrameSetPosition(SF_DRAFT_PTR(SfFrame,frame),relative,SF_DRAFT_PTR(SfVector3,position));
}
