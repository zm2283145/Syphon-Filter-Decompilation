/* SF1 unit: overlay_museum2 */
/* Authored MUSEUM2 overlay grouping; original translation units/types unknown. */
#include "sf/overlay_museum2.h"

/* Called before their definitions (the header declares them only outside prototype builds). */
void Museum2DisarmGuard(void);
void Museum2GuardDefeated(void);

/* Authored name; no prototype MAP counterpart. */
sint32 Museum2LockedMessage(void)
{
    return gLockCodeRequiredMsg;
}

/* Authored name; no prototype MAP counterpart. */
void Museum2StopChannel(void)
{
    sub_8006BE10(0, 0xC);
}

/* Authored name; no prototype MAP counterpart. */
void Museum2StartGenerator(void)
{
    sub_8006BC98(0, 0xC, 0, 0);
}

/* Authored name; no prototype MAP counterpart. */
void Museum2ClearObjectiveFlag(sint16 id)
{
    if (id == sf_museum2_half_80116AAE) {
        if (gObjectives)
            *(sint32 *)(gObjectives + 0x24) &= ~1;
    }
}

/* Authored name; no prototype MAP counterpart. */
void Museum2InitTextureAnimation5(void)
{
    uint8 *anim = EGSDisplayInitTextureAnimation(sf_museum2_anim_frames_80147B38, sf_museum2_anim_info_80147BF0, 9, 0x3C, 5);
    anim[9] = 0x20;
}

/* Authored name; no prototype MAP counterpart. */
void Museum2InitTextureAnimation1(void)
{
    uint8 *anim = EGSDisplayInitTextureAnimation(sf_museum2_anim_frames_80147B28, sf_museum2_anim_info_80147B60, 9, 0x3C, 1);
    anim[9] = 0x20;
}

/* Authored name; no prototype MAP counterpart. */
void Museum2InitTextureAnimation3(void)
{
    uint8 *anim = EGSDisplayInitTextureAnimation(sf_museum2_anim_frames_80147B30, sf_museum2_anim_info_80147BA8, 9, 0x3C, 3);
    anim[9] = 0x20;
}

/* Authored name; no prototype MAP counterpart. */
void Museum2InitTextureAnimation2(void)
{
    uint8 *anim = EGSDisplayInitTextureAnimation(sf_museum2_anim_frames_80147B2C, sf_museum2_anim_info_80147B84, 9, 0x3C, 2);
    anim[9] = 0x20;
}

/* Authored name; no prototype MAP counterpart. */
void Museum2StartAlarm(sint32 mode)
{
    uint8 *npc;
    (void)mode;
    if (sf_museum2_alarm_started)
        return;
    if (gObjectives && (*(sint32 *)(gObjectives + 0x10) & 2))
        return;
    npc = *(uint8 **)((uint8 *)SF_LEVEL_INVISIBLE_OBJECT(sf_museum2_half_80116B00) + 0x34);
    sf_museum2_alarm_started = 1;
    sub_80059FCC(npc, 2, 1, 0);
    sub_80056F0C(*(sint16 *)(npc + 2));
    sf_museum2_word_80116B0C = 0;
    if ((uint8)SysSoundIsXAPlaying())
        sub_8006C7CC();
    SysExeTickQueueTimer((void *)Museum2StartAlarm, 0, 0);
}

/* Authored name; no prototype MAP counterpart. */
sint32 Museum2ObjectiveCheck(void)
{
    if (!sf_museum2_byte_80116B24 && gObjectives && (*(sint32 *)(gObjectives + 0x10) & 2)) {
        sub_8006C620(0x34, 0, 1);
        return 1;
    }
    LevelReportMissionFailed();
    return 0;
}

/* Authored name; no prototype MAP counterpart. */
void Museum2GuardHit(sint16 id)
{
    if (id == sf_museum2_half_80116B00 && *(sint16 *)(*(uint8 **)(*(uint8 **)((uint8 *)SF_LEVEL_INVISIBLE_OBJECT(sf_museum2_half_80116AAE) + 0x34) + 0x18) + 8) > 0) {
        if (!gObjectives || !(*(sint32 *)(gObjectives + 0x10) & 2)) {
            Museum2GuardDefeated();
            Museum2DisarmGuard();
        }
    }
}

/* Authored name; no prototype MAP counterpart. */
void Museum2DisarmGuard(void)
{
    uint8 *o = *(uint8 **)((uint8 *)SF_LEVEL_INVISIBLE_OBJECT(sf_museum2_half_80116AAE) + 0x34);
    sub_80056994(sf_museum2_half_80116B00);
    (*(uint8 **)(o + 0x1C))[0x47] = 9;
    o[0x23] &= ~1;
    NPCSetCopDeactivateCallback((uint32)(uintptr_t)Museum2ClearObjectiveFlag);
    SysExeTickQueueTimer((void *)Museum2StartAlarm, 0, 0);
    sf_museum2_word_80116B0C = 0;
}

/* Authored name; no prototype MAP counterpart. */
void Museum2GuardDefeated(void)
{
    uint8 *n;
    sub_80061328(sf_museum2_half_80116B00);
    if ((uint8)SysSoundIsXAPlaying())
        sub_8006C7CC();
    sub_8006C620(0x35, 0, 1);
    n = *(uint8 **)(*(uint8 **)((uint8 *)SF_LEVEL_INVISIBLE_OBJECT(sf_museum2_half_80116B00) + 0x34) + 0x1C);
    *(sint32 *)(n + 0x20) |= 0x80000;
    CASRequestAction(sf_museum2_half_80116B00, 0x61);
    LevelObjectiveComplete(1);
    if (**(sint16 **)(gObjPlayer + 0x14) >= 0)
        sub_8003320C(gObjPlayer, 0);
}

/* Authored name; no prototype MAP counterpart. */
void Museum2CameraCut(sint16 index)
{
    sint32 target;
    sub_8002CFAC(index, sub_80082044(sf_museum2_name_80146834));
    target = *(sint32 *)((uint8 *)SF_LEVEL_INVISIBLE_OBJECT(index) + 0x30);
    if (target != -1) {
        uint8 *o = *(uint8 **)((uint8 *)SF_LEVEL_INVISIBLE_OBJECT(target) + 0x34);
        *(sint16 *)(*(uint8 **)(o + 0x18) + 8) = -1;
        o[0x23] |= 2;
    }
    GameCameraRequestCutToBehind();
}

/* Authored name; no prototype MAP counterpart. */
void Museum2ObjectMovie(sint16 index)
{
    if (index != 0x29A && SF_LEVEL_INVISIBLE_MODEL(SF_LEVEL_INVISIBLE_OBJECT(index)->definition_00)->class_00 == 0x22) {
        ObjectDoMovieEx(sf_museum2_movie_8014682C, 0x2D, index, index);
        sub_800CD818(0x188);
    } else {
        sub_8006C2E4(sf_museum2_data_80147C4C);
        SysExeTickQueueTimer((void *)Museum2StartAlarm, 0x17C, 0);
    }
}

/* Authored name; no prototype MAP counterpart. */
void Museum2TriggerOnId(sint16 id)
{
    if (id == sf_museum2_half_80116B00)
        Museum2StartAlarm(0);
}

/* Authored name; no prototype MAP counterpart. */
sint32 Museum2ObjectiveOpen(void)
{
    sint32 r = 0;
    if (!sf_museum2_byte_80116B24) {
        if (!gObjectives || !(*(sint32 *)(gObjectives + 0x10) & 2))
            r = 1;
    }
    return r;
}

/* Authored name; no prototype MAP counterpart. */
sint32 Museum2ObjectiveOpenForId(sint16 id)
{
    sint32 r = 0;
    if (id != sf_museum2_half_80116B00 || !gObjectives || !(*(sint32 *)(gObjectives + 0x10) & 2))
        r = 1;
    return r;
}

/* Authored name; no prototype MAP counterpart. */
void Museum2SoundObject(sint32 object)
{
    if ((uint8)SysSoundIsXAPlaying())
        sub_8006C7CC();
    sub_8006C620(object, 0, 1);
}

/* Authored name; no prototype MAP counterpart. */
void Museum2UpdateObjective(void)
{
    if (sf_museum2_word_80116B2C != sf_museum2_word_80116B20) {
        if (!sf_museum2_byte_80116B24 && *(sint16 *)(*(uint8 **)(gObjPlayer + 0x18) + 8) > 0
            && (*(uint8 **)(gObjPlayer + 0x10))[8] != 6) {
            sub_80017530(sf_museum2_word_801162E0, sf_museum2_strlen(sf_museum2_word_801162E0) * 2 + 0x18);
            sub_80092808();
        }
    } else {
        LevelObjectiveComplete(0);
    }
}

/* Authored name; no prototype MAP counterpart. */
void Museum2GuardEvent(sint16 id, sint32 flags)
{
    if (id != sf_museum2_half_80116B00)
        return;
    if ((flags & 0x8100) || sf_museum2_word_80115FB8 == 0xE) {
        if (SF_MUSEUM2_GUARD_HP() > 0 && !(gObjectives && (*(sint32 *)(gObjectives + 0x10) & 2))) {
            Museum2GuardDefeated();
            Museum2DisarmGuard();
        }
    } else if (flags & 1) {
        if (SF_MUSEUM2_GUARD_HP() > 0)
            Museum2DisarmGuard();
    } else {
        Museum2StartAlarm(0);
    }
}

/* Authored name; no prototype MAP counterpart. */
void Museum2GuardKilled(sint16 index)
{
    if (sf_museum2_byte_80116B24)
        return;
    if (index == sf_museum2_half_80116AAE) {
        Museum2SoundObject(0x33);
        if (gObjectives)
            *(sint32 *)(gObjectives + 0x14) |= 2;
        sub_80017970(0, -1, 0);
    }
    if (sf_museum2_byte_80116B24)
        return;
    if (index == sf_museum2_half_80116B00) {
        Museum2SoundObject(0x32);
        if (gObjectives)
            *(sint32 *)(gObjectives + 0x14) |= 2;
        sub_80017970(1, -1, 0);
    }
}

/* SF1 unit: overlay_museum2_counterparts */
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

/* MUSEUM2 0x80147450; authored name (after MUSEUM MuseumLevelInit); level init: texture animations, objectives, callbacks, guard scan and hostage setup. */
void Museum2LevelInit(sint32 mode)
{
    struct SfM2Anim { uint8 opaque00[9]; uint8 rate_09; };
    struct SfM2Npc { uint8 opaque00[32]; uint32 flags_20; };
    struct SfM2Health { uint8 opaque00[8]; sint16 health_08; };
    struct SfM2Runtime { uint8 opaque00[2]; sint16 id_02; uint8 opaque04[20]; struct SfM2Health *health_18; struct SfM2Npc *npc_1c; uint8 opaque20[3]; uint8 flags_23; };
    struct SfM2Object { sint32 model_00; uint8 opaque04[32]; uint8 flag_24; uint8 opaque25[15]; struct SfM2Runtime *gobj_34; uint8 opaque38[20]; };
    struct SfM2Model { sint16 type_00; uint8 opaque02[18]; };
    struct SfM2Objective { uint8 opaque00[8]; sint32 count_08; uint8 opaque0c[4]; uint32 done_10; uint8 opaque14[4]; sint32 count_18; uint8 opaque1c[8]; uint32 flags_24; };
    struct SfM2Texts { sint32 unk_00; void **texts_04; };
    extern uint8 sf_m2init_anim_80147B34[];
    extern uint8 sf_m2init_frames_80147BCC[];
    extern uint8 sf_museum2_alarm_started;
    extern struct SfM2Texts sf_m2init_data_80147C14;
#if SF_PAL_VIDEO || defined(SF_VERSION_NTSC_J)
    extern char *SfJpObjectiveCountMsg;
#else
    extern uint8 sf_m2init_text_80130130[];
#endif
    extern struct SfM2Objective *sf_m2init_objective_8011699C;
    extern void (*sf_m2init_cb_80115C80)();
    extern void (*sf_m2init_cb_801169BC)();
    extern void (*sf_m2init_cb_80116B0C)();
    extern sint32 sf_m2init_count_80116A5C;
    extern struct SfM2Object *sfM2iInfo __asm__("gameObjectsInfo");
    extern struct SfM2Model *sfM2iModels __asm__("gameObjectsModelInfo");
    extern sint16 sf_m2init_npc_id_80116AAE;
    extern sint32 sf_m2init_npc_text_80116330;
    extern sint32 sf_m2init_npc_name_80116934;
    extern sint16 sf_m2init_npc2_id_80116B00;
    extern sint32 sf_m2init_npc2_text_8011633C;
    extern sint32 sf_m2init_npc2_name_80116970;
    extern sint16 sf_m2init_dmgfx_80116A20;
    extern struct SfM2Anim *sf_m2init_EGSDisplayInitTextureAnimation(void *anim, void *frames, sint32 a, sint32 b, sint32 c);
    extern void sf_m2init_EGSDisplayQueueInterrupt(void (*cb)(), sint32 period, sint32 c);
    extern void sf_m2init_SaveObjectivesNTimersReinit(struct SfM2Texts *texts, sint32 *timer);
    extern void sf_m2init_LevelObjectiveAdd(sint32 a, sint32 b);
    extern void sf_m2init_DamageSetDestroyedCallback(void (*cb)());
    extern void sf_m2init_SetCallback8001746C(void (*cb)());
    extern void sf_m2init_LevelSetEOLCallback(void (*cb)());
    extern void sf_m2init_ObjectSetSpecialObjectCallback(void (*cb)());
    extern void sf_m2init_ObjectSetMovieDoneCallback(void (*cb)());
    extern void sf_m2init_SetLockedStringCallback(void (*cb)());
    extern void sf_m2init_SetUseStringCallback(void (*cb)());
    extern void sf_m2init_PickupSetKeyCallback(void (*cb)());
    extern void sf_m2init_NPCCombatModeCallback(void (*cb)());
    extern void sf_m2init_WeaponSetTaserHitNpcCallback(void (*cb)());
    extern struct SfM2Runtime *sf_m2init_ObjectMatchToRefID(sint16 id, sint32 kind);
    extern void sf_m2init_NPCInitHostageTaker(sint16 id);
    extern void sf_m2init_CASRequestAction(sint16 id, sint32 action);
    extern void sf_m2init_func_80045F84(struct SfM2Runtime *rt, sint32 a);
    void Museum2InitTextureAnimation0(void);
    uint32 Museum2UseString(sint16 id, sint16 kind);
    struct SfM2Anim *anim;
    struct SfM2Runtime *rt;
    struct SfM2Runtime *other;
    int i;
    sint16 type;
    sint32 bit;
    sint32 count;

    anim = sf_m2init_EGSDisplayInitTextureAnimation(sf_m2init_anim_80147B34, sf_m2init_frames_80147BCC, 9, 60, 4);
    anim->rate_09 = 32;
    sf_m2init_EGSDisplayQueueInterrupt((void (*)())Museum2InitTextureAnimation0, 10, 0);
    sf_m2init_EGSDisplayQueueInterrupt((void (*)())Museum2InitTextureAnimation5, 20, 0);
    sf_m2init_EGSDisplayQueueInterrupt((void (*)())Museum2InitTextureAnimation1, 30, 0);
    sf_m2init_EGSDisplayQueueInterrupt((void (*)())Museum2InitTextureAnimation3, 40, 0);
    sf_m2init_EGSDisplayQueueInterrupt((void (*)())Museum2InitTextureAnimation2, 50, 0);
    sf_museum2_alarm_started = 0;
#if SF_PAL_VIDEO || defined(SF_VERSION_NTSC_J)
    sf_m2init_data_80147C14.texts_04[0] = SfJpObjectiveCountMsg;
#else
    sf_m2init_data_80147C14.texts_04[0] = sf_m2init_text_80130130;
#endif
    sf_m2init_SaveObjectivesNTimersReinit(&sf_m2init_data_80147C14, 0);
    if (sf_m2init_objective_8011699C->count_18 == 0) {
        sf_m2init_LevelObjectiveAdd(0, -1);
        sf_m2init_LevelObjectiveAdd(1, -1);
        if (sf_m2init_objective_8011699C != 0) {
            count = sf_m2init_objective_8011699C->count_08;
            for (bit = 0; bit < count; bit++) {
                if (sf_m2init_objective_8011699C != 0) {
                    sf_m2init_objective_8011699C->flags_24 |= 1 << bit;
                }
            }
        }
    }
    if (mode == 3) {
        Museum2StartGenerator();
    } else {
        sf_m2init_cb_80115C80 = (void (*)())Museum2StartGenerator;
    }
    sf_m2init_DamageSetDestroyedCallback((void (*)())Museum2GuardKilled);
    sf_m2init_SetCallback8001746C((void (*)())Museum2StopChannel);
    sf_m2init_LevelSetEOLCallback((void (*)())Museum2ObjectiveCheck);
    sf_m2init_ObjectSetSpecialObjectCallback((void (*)())Museum2ObjectMovie);
    sf_m2init_ObjectSetMovieDoneCallback((void (*)())Museum2CameraCut);
    sf_m2init_SetLockedStringCallback((void (*)())Museum2LockedMessage);
    sf_m2init_SetUseStringCallback((void (*)())Museum2UseString);
    sf_m2init_PickupSetKeyCallback((void (*)())Museum2UpdateObjective);
    sf_m2init_cb_801169BC = (void (*)())Museum2ObjectiveOpenForId;
    if (sf_m2init_objective_8011699C == 0 || !(sf_m2init_objective_8011699C->done_10 & 2)) {
        sf_m2init_NPCCombatModeCallback((void (*)())Museum2TriggerOnId);
        sf_m2init_cb_80116B0C = (void (*)())Museum2GuardEvent;
        sf_m2init_WeaponSetTaserHitNpcCallback((void (*)())Museum2GuardHit);
    }
    for (i = 0; i < sf_m2init_count_80116A5C; i++) {
        type = i == 666 ? 666 : sfM2iModels[sfM2iInfo[i].model_00].type_00;
        if (type == 76) {
            if (sf_m2init_npc_id_80116AAE == -1) {
                sf_m2init_npc_id_80116AAE = i;
            }
        }
    }
    if (sf_m2init_npc_id_80116AAE != -1) {
        sf_m2init_npc_name_80116934 = sf_m2init_npc_text_80116330;
        rt = sfM2iInfo[sf_m2init_npc_id_80116AAE].gobj_34;
        rt->flags_23 |= 1;
        other = sf_m2init_ObjectMatchToRefID(rt->id_02, 1);
        if (other->id_02 != rt->id_02) {
            sf_m2init_npc2_id_80116B00 = other->id_02;
            sf_m2init_npc2_name_80116970 = sf_m2init_npc2_text_8011633C;
            other->flags_23 |= 1;
            if (sf_m2init_objective_8011699C == 0 || !(sf_m2init_objective_8011699C->done_10 & 2)) {
                sf_m2init_NPCInitHostageTaker(sf_m2init_npc2_id_80116B00);
            } else if (other->health_18->health_08 > 0) {
                sf_m2init_CASRequestAction(sf_m2init_npc2_id_80116B00, 97);
                other->npc_1c->flags_20 |= 0x80000;
                sf_m2init_func_80045F84(other, 0);
                sfM2iInfo[other->id_02].flag_24 = 0;
            }
        }
    }
    sf_m2init_dmgfx_80116A20 = 11;
}

/* MUSEUM2 0x801478C8; prototype SIPHON.MAP name (MrSapps/UnfilteredSyphon counterpart used as orientation; retail decides); breakable-window message handler (switch on the message id through the tracked .rdata jump table 0x80146844 in D_MUSEUM2_80146840); retail adds InitAttachObjectPath on init. */
void TGTMUSEUM2ObjDispatch(void *message)
{
    struct SfM2wMsg { uint16 id_00; uint8 opaque02[6]; sint32 to_08; };
    struct SfM2wAnim { uint8 opaque00[9]; uint8 rate_09; uint8 opaque0a[14]; sint32 unk_18; };
    struct SfM2wHealth { uint8 opaque00[8]; sint16 health_08; };
    struct SfM2wGobj { uint8 flags0_00; uint8 flags1_01; sint16 id_02; uint8 opaque04[4]; struct SfM2wAnim *anim_08; void *path_0c;
        sint32 unk_10; uint8 opaque14[4]; struct SfM2wHealth *health_18; uint8 opaque1c[4]; uint8 unk_20; uint8 opaque21; uint8 unk_22; uint8 flags23_23; };
    struct SfM2wObj { uint8 opaque00[52]; struct SfM2wGobj *runtime_34; uint8 opaque38[20]; };
    extern struct SfM2wObj *sf_m2win_info;
    extern uint8 sf_m2win_pathscale_8010B760[];
    extern uint8 sf_m2win_target_80147C54[];
    extern void sf_m2win_PathHandleEx(struct SfM2wGobj *gobj, void *scale, sint32 a, sint32 b, sint32 c, sint32 d, sint32 *out);
    extern void sf_m2win_SysPostMessage(sint32 kind, sint32 type, sint32 from, sint32 to, sint32 a, sint32 b, sint32 c, sint32 d);
    extern void sf_m2win_CobjAddWindowGobj(struct SfM2wGobj *gobj, sint32 a, sint32 b, sint32 c);
    extern void sf_m2win_CobjRemoveWindowGobj(struct SfM2wGobj *gobj);
    extern void sf_m2win_TargetInitGobj(struct SfM2wGobj *gobj, void *target, sint32 a, sint32 b);
    extern void LevelCreateGOBJ(sint32 id, sint32 mode);
    extern void ObjectMakeMinimumBox(struct SfM2wGobj *gobj, sint32 x, sint32 y, sint32 z);
    extern void InitAttachObjectPath(struct SfM2wGobj *gobj, sint32 mode);
    struct SfM2wMsg *msg = (struct SfM2wMsg *)message;
    struct SfM2wGobj *m;
    sint32 out;

    m = sf_m2win_info[msg->to_08].runtime_34;
    switch (msg->id_00) {
    case 10:
        if (m->path_0c != 0 && (m->flags0_00 & 0x40)) {
            sf_m2win_PathHandleEx(m, sf_m2win_pathscale_8010B760, 1, 1, -1, -1, &out);
            sf_m2win_SysPostMessage(10, 4, m->id_02, m->id_02, 0, 0, 0, 0);
        }
        break;
    case 6:
        m->flags0_00 |= 0x40;
        sf_m2win_CobjAddWindowGobj(m, 1, 0, 0);
        if (m->path_0c != 0) {
            sf_m2win_SysPostMessage(10, 4, m->id_02, m->id_02, 0, 0, 0, 0);
        }
        break;
    case 5:
        m->flags0_00 &= ~0x40;
        sf_m2win_CobjRemoveWindowGobj(m);
        break;
    case 42:
        if (m->health_18->health_08 > 0) {
            break;
        }
        m->flags1_01 |= 0x80;
    case 13:
        if (m->health_18->health_08 <= 0 && !(m->flags0_00 & 0x80)) {
            m->flags0_00 |= 0x80;
            m->flags23_23 |= 2;
        }
        break;
    case 2:
        LevelCreateGOBJ(m->id_02, 0);
        m->unk_22 = 10;
        sf_m2win_TargetInitGobj(m, sf_m2win_target_80147C54, 0, 0);
        m->flags0_00 &= 0x3D;
        m->unk_10 = 0;
        m->flags1_01 &= 0x7F;
        m->anim_08->unk_18 = 0;
        m->anim_08->rate_09 = 0x17;
        m->unk_20 |= 0x20;
        ObjectMakeMinimumBox(m, 0x20, 0x10, 0x20);
        InitAttachObjectPath(m, 1);
        break;
    }
}

#else
typedef int sf_overlay_museum2_counterparts_ps1_only;
#endif

