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

/* CAVE 0x801476DC; authored name; prototype func_80141C68 (switch/elevator message text). */
uint32 sf_CaveSwitchMessage(sint16 id, sint16 kind)
{
#ifdef SF_PS1_MATCHING
    extern uint32 sf_cave_msg_80149CD8;
#else
#define sf_cave_msg_80149CD8 (*(uint32 *)sf_draft_guest_ptr(0x80149CD8u))
#endif
#ifdef SF_PS1_MATCHING
    extern uint32 sf_cave_gElevatorCallSwitchMsg;
#else
#define sf_cave_gElevatorCallSwitchMsg (*(uint32 *)sf_draft_guest_ptr(0x80116308u))
#endif
#ifdef SF_PS1_MATCHING
    extern uint32 sf_cave_msg_80149CD0;
#else
#define sf_cave_msg_80149CD0 (*(uint32 *)sf_draft_guest_ptr(0x80149CD0u))
#endif
#ifdef SF_PS1_MATCHING
    extern uint32 sf_cave_msg_80149CCC;
#else
#define sf_cave_msg_80149CCC (*(uint32 *)sf_draft_guest_ptr(0x80149CCCu))
#endif
    sint32 type;

    if (kind == 1) {
        return sf_cave_msg_80149CD8;
    }
    if (kind == 4) {
#ifdef SF_PS1_MATCHING
        type = id != 666 ? gameObjectsModelInfo[gameObjectsInfo[id].definition_00].class_00 : 666;
#else
        /* Host build: gameObjectsInfo (0x80115CCC, 0x4C-byte records) and gameObjectsModelInfo (0x80116B98, 20-byte records) in guest RAM. */
        type = id != 666 ? *SF_DRAFT_PTR(sint16, *SF_DRAFT_PTR(uint32, 0x80116B98u) + (uint32)*SF_DRAFT_PTR(sint32, *SF_DRAFT_PTR(uint32, 0x80115CCCu) + (uint32)(sint32)id * 0x4Cu) * 20u) : 666;
#endif
        if (type == 36 || type == 123) {
            return sf_cave_gElevatorCallSwitchMsg;
        }
        if (type == 28 || type == 122) {
            return sf_cave_msg_80149CD0;
        }
        return sf_cave_msg_80149CCC;
    }
    return 0;
#ifndef SF_PS1_MATCHING
#undef sf_cave_msg_80149CD8
#undef sf_cave_gElevatorCallSwitchMsg
#undef sf_cave_msg_80149CD0
#undef sf_cave_msg_80149CCC
#endif
}

/* CAVE 0x80147F58; authored name; prototype func_80142004 (activate burning objects and shake the camera). */
void sf_CaveIgniteObjects(void)
{
    struct SfCvRuntime { uint8 opaque00[35]; uint8 flags_23; };
    extern sint32 sf_cave_gLevelGameObjCount;
    extern uint32 *sf_cave_gCamera_80115D84;
    extern uint32 sf_cave_shake_80149D88[];
    extern void sf_cave_GSActivateGameObject(struct SfCvRuntime *rt, uint32 camera, sint32 mode);
    extern void sf_cave_GameCameraShakeStart(sint32 a, sint32 b, sint32 c, uint32 *d, sint32 e, sint32 f);
    sint32 i;
    sint32 type;

    for (i = 0; i < sf_cave_gLevelGameObjCount; i++) {
        type = i != 666 ? gameObjectsModelInfo[gameObjectsInfo[i].definition_00].class_00 : 666;
        if (type == 0x30) {
            ((struct SfCvRuntime *)((SfOverlayObject76 *)gameObjectsInfo)[i].gobj_34)->flags_23 &= ~2;
            ((struct SfCvRuntime *)((SfOverlayObject76 *)gameObjectsInfo)[i].gobj_34)->flags_23 |= 1;
            sf_cave_GSActivateGameObject((struct SfCvRuntime *)((SfOverlayObject76 *)gameObjectsInfo)[i].gobj_34, *sf_cave_gCamera_80115D84, 0);
        }
        if (type == 0x36) {
            ((struct SfCvRuntime *)((SfOverlayObject76 *)gameObjectsInfo)[i].gobj_34)->flags_23 |= 2;
        }
    }
    sf_cave_GameCameraShakeStart(0, 0x140, 1, sf_cave_shake_80149D88, 0, 0);
}

/* CAVE 0x80148730; authored name; prototype func_80142804 (player hits an object of class 108: XA once; retail track 0x27). */
void sf_CaveHitXA(sint16 id, sint16 by)
{
    extern uint8 sf_cave_hit_xa_80149E64;

    if (by == gPlayerOffset && !sf_cave_hit_xa_80149E64 && id != 666
        && gameObjectsModelInfo[gameObjectsInfo[id].definition_00].class_00 == 108) {
        sf_cave_hit_xa_80149E64 = 1;
        SysPlayXA(0x27, 0, 1);
    }
}
