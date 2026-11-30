#include "sf/recovered.h"
#include "game_draft.h"

static uint32_t configured_output,configured_flags,configured_return;
static uint16_t configured_rotation[9];
static uintptr_t event_words[12];
static uint32_t call_count;

SF_API void sf_test_axes_configure(uint32_t output,uint32_t flags,uint32_t returned,const uint16_t *rotation)
{
    uint32_t i;
    configured_output=output;configured_flags=flags;configured_return=returned;
    call_count=0;
    for(i=0;i<9;++i)configured_rotation[i]=rotation[i];
    for(i=0;i<12;++i)event_words[i]=0;
}
SF_API uint32_t sf_test_axes_count(void){return call_count;}
SF_API uintptr_t sf_test_axes_event(uint32_t index){return event_words[index];}

int32_t EGSFrameGetRotationMatrix(SfMatrix32 *frame,SfMatrix32 *relative,SfMatrix32 *matrix)
{
    uint32_t i;
    ++call_count;
    event_words[0]=(uintptr_t)frame;event_words[1]=(uintptr_t)relative;event_words[2]=(uintptr_t)matrix;
    for(i=0;i<3;++i){
        event_words[3+i]=frame?((volatile uint32_t *)frame)[i]:0;
        event_words[6+i]=relative?((volatile uint32_t *)relative)[i]:0;
        event_words[9+i]=*SF_DRAFT_PTR(volatile uint32,configured_output+4u*i);
    }
    if(configured_flags&1u)for(i=0;frame&&i<3;++i)((volatile uint32_t *)frame)[i]=0x13570000u+i;
    if(configured_flags&2u)for(i=0;relative&&i<3;++i)((volatile uint32_t *)relative)[i]=0x24680000u+i;
    if(configured_flags&4u)for(i=0;i<3;++i)*SF_DRAFT_PTR(volatile uint32,configured_output+4u*i)=0x36990000u+i;
    for(i=0;i<9;++i)((volatile uint16_t *)matrix)[i]=configured_rotation[i];
    return (int32_t)configured_return;
}

sint32 sf_EGSFrameGetRotationMatrix(uint32 frame,uint32 relative,uint32 matrix)
{
    return EGSFrameGetRotationMatrix(SF_DRAFT_PTR(SfMatrix32,frame),
        SF_DRAFT_PTR(SfMatrix32,relative),SF_DRAFT_PTR(SfMatrix32,matrix));
}
