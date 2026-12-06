/* SUBWAY.OVL routines reconstructed from the US retail overlay (load 0x80146630), paired by opcode
 * shape with their Nov 11 1998 prototype counterparts in MrSapps/UnfilteredSyphon (upstream 8950f27;
 * used with the author's permission via Discord, per the user; see docs/UPSTREAM.md) as orientation.
 * Retail decides: bodies follow the retail disassembly where it differs from the prototype.
 * Bodies bind PS1 addresses directly, so they build only for PS1 matching. Original translation
 * unit, types and most names are unknown: prototype MAP names are used where the prototype has one,
 * other names are authored. */
#include "sf/overlay_subway.h"

#ifdef SF_PS1_MATCHING
/* SUBWAY 0x80146C18; authored name; prototype func_80141648 (start the two texture animations once). */
void SubwayStartTextureAnimations(void)
{
    extern SfTextureAnimation *SubwayTextureAnimA;
    extern SfTextureAnimation *SubwayTextureAnimB;
    extern uint8 SubwayTextureAnimAStarted;
    extern uint8 SubwayTextureAnimBStarted;

    if (!SubwayTextureAnimAStarted) {
        EGSDisplayStartTextureAnimation(SubwayTextureAnimA);
        SubwayTextureAnimAStarted = 1;
    }
    if (!SubwayTextureAnimBStarted) {
        EGSDisplayStartTextureAnimation(SubwayTextureAnimB);
        SubwayTextureAnimBStarted = 1;
    }
}

/* SUBWAY 0x80147D88; authored name (header overlay_subway.h); objective result from the objective object's frame Y (retail: 32-bit objective). The host guest reads the object chain from guest RAM. */
sint16 SubwayObjectiveResult(sint32 objective)
{
    struct SfSwFrame { uint8 opaque00[20]; sint32 x_14; sint32 y_18; sint32 z_1c; };
    struct SfSwAnim { uint8 opaque00[12]; struct SfSwFrame *frame_0c; };
    struct SfSwRuntime { uint8 opaque00[8]; struct SfSwAnim *anim_08; };
    struct SfSwObject { uint8 opaque00[52]; struct SfSwRuntime *gobj_34; uint8 opaque38[20]; };
    sint32 pos[3];
    sint32 ret;

    if (objective == -1) {
        return 0;
    }
    pos[0] = ((struct SfSwObject *)gameObjectsInfo)[objective].gobj_34->anim_08->frame_0c->x_14;
    pos[1] = ((struct SfSwObject *)gameObjectsInfo)[objective].gobj_34->anim_08->frame_0c->y_18;
    pos[2] = ((struct SfSwObject *)gameObjectsInfo)[objective].gobj_34->anim_08->frame_0c->z_1c;
    ret = 3;
    pos[1] = -pos[1];
    if (pos[1] >= 0x4BA) {
        ret = 1;
    }
    return ret;
}

#else
typedef int sf_overlay_subway_counterparts_ps1_only;
#endif
