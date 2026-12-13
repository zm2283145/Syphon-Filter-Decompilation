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

/* MUSEUM2 0x80147450; authored name (after MUSEUM MuseumLevelInit); level init: texture animations, objectives, callbacks, guard scan and hostage setup. */
void sf_Museum2LevelInit(sint32 mode)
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
    extern uint8 sf_m2init_text_80130130[];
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
    sf_m2init_data_80147C14.texts_04[0] = sf_m2init_text_80130130;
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
