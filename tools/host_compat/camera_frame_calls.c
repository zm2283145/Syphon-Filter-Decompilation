/* Explicit unverified dependency responses, never production game code. */
#include "game_draft.h"
#include "sf/recovered.h"
/* Merge frame_guest_declarations.h into the host guest header before linking. */
static uint32 owner,frame_offset,after_transform,after_copy,seed,flags,event_count;
static uintptr_t events[4][9];

SF_TEST_EXPORT void sf_test_frame_configure(uint32 camera,uint32 which_frame,uint32 new_transform_frame,uint32 new_copy_frame,uint32 value,uint32 mutations)
{
    owner=camera;frame_offset=which_frame;after_transform=new_transform_frame;
    after_copy=new_copy_frame;seed=value;flags=mutations;event_count=0;
}
SF_TEST_EXPORT uint32 sf_test_frame_event_count(void){return event_count;}
SF_TEST_EXPORT uintptr_t sf_test_frame_event(uint32 index,uint32 field)
{
    return index<event_count && index<4u && field<9u?events[index][field]:0u;
}
static void record(uint32 kind,uintptr_t a,uintptr_t b,uintptr_t c,uintptr_t d,const SfOffset4 *input)
{
    uint32 i;
    if(event_count<4u){
        events[event_count][0]=kind;events[event_count][1]=a;events[event_count][2]=b;events[event_count][3]=c;events[event_count][4]=d;
        for(i=0;i<4u;++i)events[event_count][5u+i]=input?input->word[i]:0u;
    }
    ++event_count;
}
static void transform(const SfOffset4 *offset,SfAddress frame,SfOffset4 *position)
{
    uint32 i;
    for(i=0;i<4u;++i)position->word[i]=offset->word[i]^seed^(0x1020304u*i)^frame;
    if(flags&1u)*SF_DRAFT_PTR(uint32,owner+frame_offset)=after_transform;
}
void sub_80019B94(const SfOffset4 *offset,SfAddress frame,SfOffset4 *position)
{
    record(1,(uintptr_t)offset,frame,(uintptr_t)position,0,offset);
    transform(offset,frame,position);
}
int32_t EGSFrameTransformPoint(const SfOffset4 *offset,SfAddress frame,SfAddress relative,SfOffset4 *position)
{
    record(4,(uintptr_t)offset,frame,relative,(uintptr_t)position,offset);
    transform(offset,frame,position);
    return (int32_t)0xdeadbeefu;
}
#ifdef SF_FRAME_COPY_CONTRACT_TEST
void sub_80019A3C(SfPositionState *state,const SfOffset4 *input,uint8_t enabled)
{
    SfOffset4 *position = &state->value_00;
    uint32 i;
    record(2,(uintptr_t)position,(uintptr_t)input,enabled,0,input);
    for(i=0;i<4u;++i)position->word[i]=input->word[i];
    if(flags&2u)*SF_DRAFT_PTR(uint32,owner+frame_offset)=after_copy;
}
#endif
int32_t EGSFrameGetOrientation(SfAddress frame,SfAddress relative,SfOffset4 *orientation)
{
    uint32 i,j;
    const uint32 state_offsets[4]={0x14u,0x24u,0x44u,0x54u};
    record(3,frame,relative,(uintptr_t)orientation,0,0);
    for(i=0;i<4u;++i)orientation->word[i]=0xa55a0000u^frame^seed^i;
    if(flags&4u)for(i=0;i<4u;++i)for(j=0;j<4u;++j)
        *SF_DRAFT_PTR(uint32,owner+frame_offset+state_offsets[i]+4u*j)=seed^(i*16u+j);
    return 0x2468ace0;
}
sint32 sf_sub_80019B94(sint32 offset,sint32 frame,uint32 position)
{
    sub_80019B94(SF_DRAFT_PTR(SfOffset4,(uint32)offset),(uint32)frame,SF_DRAFT_PTR(SfOffset4,position));
    return (sint32)0xdeadbeefu;
}
#ifdef SF_FRAME_COPY_CONTRACT_TEST
sint32 sf_sub_80019A3C(uint32 position,uint32 input,uint32 vector)
{
    sub_80019A3C(SF_DRAFT_PTR(SfPositionState,position),SF_DRAFT_PTR(SfOffset4,input),(uint8_t)vector);
    return 0x13579bdf;
}
#endif
sint32 sf_EGSFrameTransformPoint(sint32 offset,uint32 frame,uint32 relative,uint32 position)
{
    return EGSFrameTransformPoint(SF_DRAFT_PTR(SfOffset4,(uint32)offset),frame,relative,SF_DRAFT_PTR(SfOffset4,position));
}
sint32 sf_EGSFrameGetOrientation(uint32 frame,uint32 relative,uint32 orientation)
{
    return EGSFrameGetOrientation(frame,relative,SF_DRAFT_PTR(SfOffset4,orientation));
}
