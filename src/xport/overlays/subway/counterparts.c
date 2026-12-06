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

/* SUBWAY 0x80146C88; authored name; prototype func_801416B8 (stop the two texture animations). */
void sf_SubwayStopTextureAnimations(void)
{
    extern SfTextureAnimation *SubwayTextureAnimA;
    extern SfTextureAnimation *SubwayTextureAnimB;
    extern uint8 SubwayTextureAnimAStarted;
    extern uint8 SubwayTextureAnimBStarted;

    if (SubwayTextureAnimAStarted) {
        EGSDisplayStopTextureAnimation(SubwayTextureAnimA);
        SubwayTextureAnimAStarted = 0;
    }
    if (SubwayTextureAnimBStarted) {
        EGSDisplayStopTextureAnimation(SubwayTextureAnimB);
        SubwayTextureAnimBStarted = 0;
    }
}

/* SUBWAY 0x80146CF0; authored name; prototype func_80141720 (flashlight setup; fog bitfields cleared in one byte). */
void sf_SubwayFlashlightSetup(sint32 near, sint32 far, sint32 a, sint32 b, sint32 c)
{
    struct SfSwFog { uint8 count : 2; uint8 keep2 : 2; uint8 stopped : 1; uint8 rest : 3; uint8 opaque01[3]; };
    extern uint32 sf_subway_light_80149A54[6];
    extern sint32 sf_subway_light_param_80149A6C;
    extern sint32 sf_subway_near_80149ADC;
    extern sint32 sf_subway_far_80149AE0;
    extern struct SfSwFog sf_subway_fog_80149B00[];
    extern sint32 sf_subway_EGSDisplayFlashlightInit(uint32 *light);
    extern void sf_subway_EGSDisplayFlashlightParams(uint32 *light, sint32 a, sint32 b, sint32 c);

    sf_subway_EGSDisplayFlashlightInit(sf_subway_light_80149A54);
    sf_subway_EGSDisplayFlashlightParams(sf_subway_light_80149A54, a, b, c);
    sf_subway_light_param_80149A6C = 0x28;
    sf_subway_near_80149ADC = near;
    sf_subway_far_80149AE0 = far;
    sf_subway_fog_80149B00[0].count = 0;
    sf_subway_fog_80149B00[0].stopped = 0;
}

/* SUBWAY 0x8014860C; authored name; prototype func_8014277C (switch objective; retail XA 0x66). */
sint32 sf_SubwaySwitchObjectiveResult(sint16 id)
{
    struct SfSwState { uint8 keep0 : 2; uint8 switchUsed : 1; uint8 rest : 5; uint8 opaque01[3]; };
    struct SfSwObject { uint8 opaque00[48]; sint32 link_30; uint8 opaque34[24]; };
    extern struct SfSwState sf_subway_state_80149910[];
    sint32 ref;

    ref = ((struct SfSwObject *)gameObjectsInfo)[id].link_30;
    if ((ref != 666 ? gameObjectsModelInfo[gameObjectsInfo[ref].definition_00].class_00 : 666) != 11) {
        SysPlayXA(0x66, 0, 1);
        sf_subway_state_80149910[0].switchUsed = 1;
        LevelObjectiveComplete(2);
        return 1;
    }
    return 3;
}

/* SUBWAY 0x801486DC; authored name; prototype func_8014284C (watch the player near the point; re-queued every 5 ticks). */
void sf_SubwayWatchPlayer(void *object)
{
    struct SfSwVec { sint32 vx; sint32 vy; sint32 vz; sint32 pad; };
    struct SfSwMove { struct SfSwVec pos_00; };
    struct SfSwHealth { uint8 opaque00[8]; sint16 health_08; };
    struct SfSwRuntime { uint8 flags_00; uint8 opaque01[11]; struct SfSwMove *move_0c; uint8 opaque10[8]; struct SfSwHealth *health_18; };
    extern struct SfSwRuntime *sf_subway_gObjPlayer_80116B9C;
    extern struct SfSwVec sf_subway_point_801498FC;
    extern void sf_subway_EGSGeometry_GetFuzzyXZDistancePoint2Point(struct SfSwVec *a, struct SfSwVec *b, sint32 *dist);
    extern void sf_subway_func_80148CBC(struct SfSwRuntime *rt, struct SfSwVec *pos);
    extern void sf_subway_SysExeTickQueueTimer(void (*fn)(void *object), sint32 delay, void *object);
    struct SfSwRuntime *rt = (struct SfSwRuntime *)object;
    struct SfSwVec pos;
    sint32 dist;

    if (!(rt->flags_00 & 0x20) && rt->health_18->health_08 > 0) {
        if (rt->flags_00 & 0x40) {
            pos = sf_subway_gObjPlayer_80116B9C->move_0c->pos_00;
            sf_subway_EGSGeometry_GetFuzzyXZDistancePoint2Point(&pos, &sf_subway_point_801498FC, &dist);
            if (dist < 0xA0) {
                sf_subway_func_80148CBC(rt, &pos);
            }
        }
        if (!(rt->flags_00 & 0x20)) {
            sf_subway_SysExeTickQueueTimer(sf_SubwayWatchPlayer, 5, rt);
        }
    }
}
