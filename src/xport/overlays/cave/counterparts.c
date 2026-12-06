/* Guest twins of the CAVE.OVL counterpart routines in src/recovered/overlay_cave_counterparts.c. */
#include "sf/overlay_cave.h"

/* CAVE 0x80147060; authored name; prototype func_801417E8 (start a chain of falling objects). */
void sf_CaveStartFallingChain(void *object)
{
    struct SfCvRuntime { uint8 opaque00; uint8 flags_01; sint16 id_02; sint32 tick_04; };
    struct SfCvObject { uint8 opaque00[48]; sint32 link_30; struct SfCvRuntime *gobj_34; uint8 opaque38[20]; };
    extern sint32 gExeTick;
    extern sint16 CaveFallingCount;
    extern uint8 CaveFallingShake[];
    extern sint32 PathGetVelocity(struct SfCvRuntime *rt);
    extern void GameCameraShakeStart(sint32 a, sint32 ticks, sint32 b, void *shake, sint32 c, sint32 d);
    struct SfCvRuntime *rt = (struct SfCvRuntime *)object;
    struct SfCvRuntime *first;
    sint32 next;
    sint32 tick;
    sint32 delay;

    tick = gExeTick;
    rt->tick_04 = tick;
    SysPlaySong(0, 0x18, (sint32)rt, 0);
    SysPostMessage(10, 4, rt->id_02, rt->id_02, 0, 0, 0, 0);
    first = rt;
    while ((next = ((struct SfCvObject *)gameObjectsInfo)[rt->id_02].link_30) != -1) {
        rt = ((struct SfCvObject *)gameObjectsInfo)[next].gobj_34;
        if (rt->flags_01 & 0x80) {
            delay = PathGetVelocity(rt);
        } else {
            delay = 10;
        }
        tick += delay;
        rt->tick_04 = tick;
        CaveFallingCount++;
        SysPostMessage(10, 4, first->id_02, next, 0, 0, 0, 0);
    }
    GameCameraShakeStart(0, tick - gExeTick + CaveFallingCount, 1, CaveFallingShake, 0, 0);
}
