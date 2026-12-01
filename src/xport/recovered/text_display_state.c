#include "game_draft.h"

uint32 sf_SetNextTickAllowMsgLongText(uint32 tick_word)
{
#ifdef SF_PROTOTYPE_19981111
    const uint32 sf_msg_next_tick_addr=0x8011023cu;
#else
    const uint32 sf_msg_next_tick_addr=0x801168c8u;
#endif

    uint32 updated;
    FUNCTION_MARKER(0x8008BE60u,"SCUS_942.40");
    updated=(*SF_DRAFT_PTR(volatile uint32,sf_msg_next_tick_addr))<tick_word;
    if(updated)*SF_DRAFT_PTR(volatile uint32,sf_msg_next_tick_addr)=tick_word;
    return updated;
}

uint32 sf_EGSDisplayRegisterFaceCollisionAnim(uint32 animation_word)
{
#ifdef SF_PROTOTYPE_19981111
    const uint32 sf_face_collision_enable_addr=0x8010fe18u;
    const uint32 sf_face_collision_a_addr=0x8012fbc8u;
    const uint32 sf_face_collision_b_addr=0x8012fbe8u;
#else
    const uint32 sf_face_collision_enable_addr=0x801164c4u;
    const uint32 sf_face_collision_a_addr=0x8012fa40u;
    const uint32 sf_face_collision_b_addr=0x8012fa60u;
#endif

    FUNCTION_MARKER(0x800CC72Cu,"SCUS_942.40");
    *SF_DRAFT_PTR(volatile uint32,sf_face_collision_enable_addr)=1;
    *SF_DRAFT_PTR(volatile uint32,sf_face_collision_a_addr)=animation_word;
    *SF_DRAFT_PTR(volatile uint32,sf_face_collision_b_addr)=animation_word;
    return 1;
}

void sf_EGSDisplayRegisterSnifferAnim(uint32 animation_word)
{
#ifdef SF_PROTOTYPE_19981111
    const uint32 sf_sniffer_anim_addr=0x8010fe78u;
#else
    const uint32 sf_sniffer_anim_addr=0x80116524u;
#endif

    FUNCTION_MARKER(0x800D0D9Cu,"SCUS_942.40");
    *SF_DRAFT_PTR(volatile uint32,sf_sniffer_anim_addr)=animation_word;
}
