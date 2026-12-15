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
#ifdef SF_FRAME_SDK_CONTRACT_TEST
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
#endif


#ifdef SF_FRAME_COPY_CONTRACT_TEST
void CameraUpdatePositionState(SfPositionState *state,const SfOffset4 *input,uint8_t enabled)
{
    SfOffset4 *position = &state->value_00;
    uint32 i;
    record(2,(uintptr_t)position,(uintptr_t)input,enabled,0,input);
    for(i=0;i<4u;++i)position->word[i]=input->word[i];
    if(flags&2u)*SF_DRAFT_PTR(uint32,owner+frame_offset)=after_copy;
}
#endif


#ifdef SF_FRAME_COPY_CONTRACT_TEST
sint32 sf_CameraUpdatePositionState(uint32 position,uint32 input,uint32 vector)
{
    CameraUpdatePositionState(SF_DRAFT_PTR(SfPositionState,position),SF_DRAFT_PTR(SfOffset4,input),(uint8_t)vector);
    return 0x13579bdf;
}
#endif



#ifdef SF_FRAME_SDK_CONTRACT_TEST
int32_t EGSFrameTransformPoint(const SfVector3 *offset,SfAddress frame,SfAddress relative,SfVector3 *position)
{
    const SfOffset4 *wide_offset=(const SfOffset4 *)(const void *)offset;
    SfOffset4 *wide_position=(SfOffset4 *)(void *)position;
    record(4,(uintptr_t)offset,frame,relative,(uintptr_t)position,wide_offset);
    transform(wide_offset,frame,wide_position);
    return (int32_t)0xdeadbeefu;
}
int32_t EGSFrameGetOrientation(SfAddress frame,SfAddress relative,SfVector3 *orientation)
{
    uint32 i,j;
    uint32 *wide=(uint32 *)(void *)orientation;
    const uint32 state_offsets[4]={0x14u,0x24u,0x44u,0x54u};
    record(3,frame,relative,(uintptr_t)orientation,0,0);
    for(i=0;i<4u;++i)wide[i]=0xa55a0000u^frame^seed^i;
    if(flags&4u)for(i=0;i<4u;++i)for(j=0;j<4u;++j)
        *SF_DRAFT_PTR(uint32,owner+frame_offset+state_offsets[i]+4u*j)=seed^(i*16u+j);
    return 0x2468ace0;
}
sint32 sf_EGSFrameTransformPoint(sint32 offset,uint32 frame,uint32 relative,uint32 position)
{
    return EGSFrameTransformPoint(SF_DRAFT_PTR(SfVector3,(uint32)offset),frame,relative,SF_DRAFT_PTR(SfVector3,position));
}
sint32 sf_EGSFrameGetOrientation(uint32 frame,uint32 relative,uint32 orientation)
{
    return EGSFrameGetOrientation(frame,relative,SF_DRAFT_PTR(SfVector3,orientation));
}
#endif

/* Replace only the two old unguarded transform stubs in camera_frame_calls.c.
 * Its existing record()/transform() helpers remain in that host-only file. */
#ifdef SF_FRAME_SDK_CONTRACT_TEST
uint32_t CameraTransformPointLevel(const SfOffset4 *offset, uintptr_t frame, SfOffset4 *position)
{
    record(1,(uintptr_t)offset,frame,(uintptr_t)position,0,offset);
    transform(offset,(SfAddress)frame,position);
    return 0xdeadbeefu;
}
sint32 sf_CameraTransformPointLevel(sint32 offset, sint32 frame, uint32 position)
{
    return (sint32)CameraTransformPointLevel(SF_DRAFT_PTR(SfOffset4,(uint32)offset),(uint32)frame,SF_DRAFT_PTR(SfOffset4,position));
}
#endif
