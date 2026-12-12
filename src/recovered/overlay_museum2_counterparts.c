/* MUSEUM2.OVL routines reconstructed from the US retail overlay. MUSEUM2 is retail-only (no Nov 11
 * 1998 prototype overlay); rows here were paired by opcode shape against prototype routines in
 * MrSapps/UnfilteredSyphon (upstream 8950f27; used with the author's permission via Discord, per the
 * user; see docs/UPSTREAM.md) as orientation only. Retail decides.
 * Bodies bind PS1 addresses directly, so they build only for PS1 matching. Original translation
 * unit, types and names are unknown: names are authored. */
#include "sf/overlay_museum2.h"

#ifdef SF_PS1_MATCHING
/* MUSEUM2 0x801468E8; authored name. */
void Museum2InitTextureAnimation0(void)
{
    extern uint32 D_MUSEUM2_80147B24;
    extern uint32 D_MUSEUM2_80147B3C[9];
    uint8 *animation = EGSDisplayInitTextureAnimation(&D_MUSEUM2_80147B24, D_MUSEUM2_80147B3C, 9, 60, 0);

    animation[9] = 32;
}

/* MUSEUM2 0x80146F2C; authored name; no prototype counterpart paired (use-string query: returns the class-59 object message for use kind 4; unlinked objects count as class 59). */
uint32 Museum2UseString(sint16 id, sint16 kind)
{
    struct SfM2Object { uint8 opaque00[48]; sint32 ref_30; uint8 opaque34[24]; };
    extern uint32 sf_museum2_msg_80147B20;
    sint32 ref;
    sint32 type;
    uint32 msg;

    ref = ((struct SfM2Object *)gameObjectsInfo)[id].ref_30;
    if (ref != -1) {
        type = ref != 666 ? gameObjectsModelInfo[gameObjectsInfo[ref].definition_00].class_00 : 666;
    } else {
        type = 59;
    }
    msg = 0;
    if (kind == 4 && type == 59) {
        msg = sf_museum2_msg_80147B20;
    }
    return msg;
}

#else
typedef int sf_overlay_museum2_counterparts_ps1_only;
#endif
