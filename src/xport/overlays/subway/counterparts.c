/* Guest twins of the SUBWAY.OVL counterpart routines in src/recovered/overlay_subway_counterparts.c. */
#include "sf/overlay_subway.h"

/* SUBWAY 0x80146C18; authored name; prototype func_80141648 (start the two texture animations once). */
void sf_SubwayStartTextureAnimations(void)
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
sint16 sf_SubwayObjectiveResult(sint32 objective)
{
#ifdef SF_PS1_MATCHING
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
#else
    /* Host build: gameObjectsInfo (0x80115CCC) and the object -> runtime -> anim -> frame chain are
     * read from guest RAM; each object record is 0x4C bytes, the frame's Y word is at +0x18. */
    uint32 object;
    uint32 frame;
    sint32 y;

    if (objective == -1) {
        return 0;
    }
    object = *SF_DRAFT_PTR(uint32, 0x80115CCCu) + (uint32)objective * 0x4Cu;
    frame = *SF_DRAFT_PTR(uint32, *SF_DRAFT_PTR(uint32, *SF_DRAFT_PTR(uint32, object + 0x34u) + 8u) + 0xCu);
    y = -*SF_DRAFT_PTR(sint32, frame + 0x18u);
    return (sint16)(y >= 0x4BA ? 1 : 3);
#endif
}
