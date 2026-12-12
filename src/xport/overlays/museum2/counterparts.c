/* Guest twins of the MUSEUM2.OVL counterpart routines in src/recovered/overlay_museum2_counterparts.c. */
#include "sf/overlay_museum2.h"

#ifdef SF_PS1_MATCHING
/* MUSEUM2 0x801468E8; authored name. */
void sf_Museum2InitTextureAnimation0(void)
{
    extern uint32 D_MUSEUM2_80147B24;
    extern uint32 D_MUSEUM2_80147B3C[9];
    uint8 *animation = EGSDisplayInitTextureAnimation(&D_MUSEUM2_80147B24, D_MUSEUM2_80147B3C, 9, 60, 0);

    animation[9] = 32;
}
#endif

/* MUSEUM2 0x80146F2C; authored name; no prototype counterpart paired (use-string query: returns the class-59 object message for use kind 4; unlinked objects count as class 59). */
uint32 sf_Museum2UseString(sint16 id, sint16 kind)
{
    struct SfM2Object { uint8 opaque00[48]; sint32 ref_30; uint8 opaque34[24]; };
#ifdef SF_PS1_MATCHING
    extern uint32 sf_museum2_msg_80147B20;
#else
#define sf_museum2_msg_80147B20 (*(uint32 *)sf_draft_guest_ptr(0x80147B20u))
#endif
    sint32 ref;
    sint32 type;
    uint32 msg;

#ifdef SF_PS1_MATCHING
    ref = ((struct SfM2Object *)gameObjectsInfo)[id].ref_30;
#else
    /* Host build: gameObjectsInfo (0x80115CCC, 0x4C-byte records) and gameObjectsModelInfo (0x80116B98, 20-byte records) in guest RAM. */
    ref = *SF_DRAFT_PTR(sint32, *SF_DRAFT_PTR(uint32, 0x80115CCCu) + (uint32)(sint32)id * 0x4Cu + 0x30u);
#endif
    if (ref != -1) {
#ifdef SF_PS1_MATCHING
        type = ref != 666 ? gameObjectsModelInfo[gameObjectsInfo[ref].definition_00].class_00 : 666;
#else
        type = ref != 666 ? *SF_DRAFT_PTR(sint16, *SF_DRAFT_PTR(uint32, 0x80116B98u) + (uint32)*SF_DRAFT_PTR(sint32, *SF_DRAFT_PTR(uint32, 0x80115CCCu) + (uint32)ref * 0x4Cu) * 20u) : 666;
#endif
    } else {
        type = 59;
    }
    msg = 0;
    if (kind == 4 && type == 59) {
        msg = sf_museum2_msg_80147B20;
    }
    return msg;
#ifndef SF_PS1_MATCHING
#undef sf_museum2_msg_80147B20
#endif
}
