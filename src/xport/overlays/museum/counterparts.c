/* Guest twins of the MUSEUM.OVL counterpart routines in src/recovered/overlay_museum_counterparts.c. */
#include "sf/overlay_museum.h"

/* MUSEUM 0x801469F0; authored name; prototype func_80141744 (release the path mover, clear level callbacks, raise the alert). */
void sf_MuseumReleaseMoverAndClearCallbacks(void)
{
    extern sint16 MuseumMoverObject;
    extern void DamageSetDamagedCallback(void *callback);
    extern void WeaponSetWeaponFiredCallback(void *callback);
    extern void npcSetLevelAlert(void);
    sint32 ref;

    ref = ((SfOverlayObject76 *)gameObjectsInfo)[MuseumMoverObject].link_30;
    if (ref != -1) {
        SysPostMessage(0x14, 1, MuseumMoverObject, ref, 0, 0, 0, 0);
    }
    DamageSetDamagedCallback(0);
    NPCCombatModeCallback(0);
    WeaponSetWeaponFiredCallback(0);
    npcSetLevelAlert();
}

/* MUSEUM 0x80146A78; authored name (header MuseumNpcInteraction); prototype func_801417CC (Phagan flees, mission failed; retail message 0x37). */
void sf_MuseumNpcInteraction(sint16 event)
{
    struct SfMuHealth { uint8 opaque00[8]; sint16 health_08; };
    struct SfMuNpc { uint8 opaque00[71]; uint8 nameMsg_47; };
    struct SfMuRuntime { uint8 opaque00[2]; sint16 id_02; uint8 opaque04[20]; struct SfMuHealth *health_18; struct SfMuNpc *npc_1c; };
    struct SfMuObjectives { uint8 opaque00[16]; uint32 completed_10; uint32 flags_14; };
    struct SfMuObject { uint8 opaque00[36]; uint8 flags_24; uint8 opaque25[15]; struct SfMuRuntime *gobj_34; uint8 opaque38[20]; };
    extern struct SfMuObjectives *gObjectives;
    extern void MuseumReleaseMoverAndClearCallbacks(void);
    extern void CASRequestAction(sint16 id, sint32 action);
    extern void NPCSetAwarenessLevel(struct SfMuRuntime *rt, sint32 level, sint32 a, sint32 b);
    extern void LevelMissionFailed(sint16 reason, sint32 message, sint32 mode);
    struct SfMuRuntime *npc;

    MuseumReleaseMoverAndClearCallbacks();
    if (!gMissionFailed && (gObjectives == 0 || !(gObjectives->completed_10 & 1))) {
        npc = ((struct SfMuObject *)gameObjectsInfo)[gLevelSpecificNpcID].gobj_34;
        if (npc->health_18->health_08 > 0) {
            ((struct SfMuObject *)gameObjectsInfo)[npc->id_02].flags_24 = 4;
            CASRequestAction(npc->id_02, 0x25);
            npc->npc_1c->nameMsg_47 = 0x50;
            NPCSetAwarenessLevel(npc, 2, 1, 0);
        }
        if (gObjectives != 0) {
            gObjectives->flags_14 |= 1;
        }
        LevelMissionFailed(event, 0x37, 0);
    }
}

/* MUSEUM 0x80146DA0; authored name; prototype func_80141AA0 (class-65 switch use posts message 0x23 to its target). */
sint32 sf_MuseumSwitchUse(sint16 id)
{
    struct SfMuRuntime { uint8 flags_00; uint8 opaque01; sint16 id_02; };
    struct SfMuObject { uint8 opaque00[48]; sint32 link_30; struct SfMuRuntime *gobj_34; uint8 opaque38[20]; };
    extern void sf_museum_SysPostMessage(sint32 msg, sint32 mode, sint32 from, sint32 a, sint32 b, sint32 c, sint32 d, sint32 e);
    sint32 ref;

    if (id != 666 && gameObjectsModelInfo[gameObjectsInfo[id].definition_00].class_00 == 65) {
        ref = ((struct SfMuObject *)gameObjectsInfo)[((struct SfMuObject *)gameObjectsInfo)[id].gobj_34->id_02].link_30;
        if (ref != -1 && !(((struct SfMuObject *)gameObjectsInfo)[ref].gobj_34->flags_00 & 8)) {
            sf_museum_SysPostMessage(0x23, 3, id, ref, 0, 0, 0, 0);
        }
        return 2;
    }
    return 3;
}

/* MUSEUM 0x801470AC; authored name; prototype func_80141D34 (lock-code message; retail XA 0x2D). */
uint32 sf_MuseumLockCodeMessage(sint16 id)
{
    struct SfMuObject { uint8 opaque00[48]; sint32 link_30; uint8 opaque34[24]; };
    extern sint16 sf_museum_npc_id2_80116B00;
    extern uint8 sf_museum_lock_xa_80147D34;
    extern uint32 sf_museum_gLockCodeRequiredMsg;
    extern void sf_museum_SysPlayXA(sint16 track, const void *entity, sint32 force);

    if (id == ((struct SfMuObject *)gameObjectsInfo)[sf_museum_npc_id2_80116B00].link_30 && !sf_museum_lock_xa_80147D34) {
        sf_museum_lock_xa_80147D34 = 1;
        sf_museum_SysPlayXA(0x2D, 0, 1);
    }
    return sf_museum_gLockCodeRequiredMsg;
}

/* MUSEUM 0x80146C10; authored name; prototype func_80141964 (level NPC destroyed; retail XA 0x2C, action 0x5C and the radio flag). */
void sf_MuseumNpcKilled(sint16 id, sint16 by)
{
    extern sint16 sf_museum_npc_id2_80116B00;
    extern uint8 sf_museum_gPlayerRadioFlag_80116944;
    extern uint8 sf_museum_SysSoundIsXAPlaying(void);
    extern void sf_museum_SysStopXA(void);
    extern void sf_museum_SysSoundQueueXA(sint32 entity, sint32 track);
    extern void sf_museum_GameSysSetLetterBoxMode(sint32 mode);
    extern void sf_museum_JoystickDeactivate(void);
    extern void sf_museum_CASRequestAction(sint32 id, sint32 action);

    if (!gMissionFailed && id == gLevelSpecificNpcID) {
        MuseumNpcInteraction(0);
    } else if (id == sf_museum_npc_id2_80116B00) {
        if (sf_museum_SysSoundIsXAPlaying()) {
            sf_museum_SysStopXA();
        }
        sf_museum_SysSoundQueueXA(-1, 0x2C);
        sf_museum_GameSysSetLetterBoxMode(1);
        sf_museum_JoystickDeactivate();
        sf_museum_CASRequestAction(gPlayerOffset, 0x5C);
        sf_museum_gPlayerRadioFlag_80116944 = 1;
    }
}

/* MUSEUM 0x80146F98; authored name; prototype counterpart of the guard surrender handler (camera cut, XA 0x39, objective completion). */
void sf_MuseumGuardSurrender(sint16 id)
{
    struct SfMuRuntime { uint8 opaque00[35]; uint8 flags_23; };
    struct SfMuObject { uint8 opaque00[52]; struct SfMuRuntime *gobj_34; uint8 opaque38[20]; };
    struct SfMuObjectives { uint8 opaque00[36]; uint32 flags_24; };
    extern struct SfMuObject *sfMuInfo __asm__("gameObjectsInfo");
    extern sint16 sf_museum_npc_id2_80116B00;
    extern struct SfMuObjectives *sf_museum_objectives_8011699C;
    extern sint32 sf_museum_sub_80082044(void (*cb)());
    extern void sf_museum_sub_8002CFAC(sint16 id, sint32 handle);
    extern void sf_museum_GameCameraRequestCutToBehind(void);
    extern void MuseumReleaseMoverAndClearCallbacks(void);
    extern void sf_museum_SysPlayXA(sint32 track, sint32 a, sint32 b);
    extern void sf_museum_sub_80017ED8(sint32 a, sint32 b);
    extern void sf_museum_LevelObjectiveComplete(sint32 objective);
    extern void sf_museum_cb_80146944();

    sfMuInfo[sf_museum_npc_id2_80116B00].gobj_34->flags_23 &= 0xFD;
    sf_museum_sub_8002CFAC(id, sf_museum_sub_80082044(sf_museum_cb_80146944));
    sf_museum_GameCameraRequestCutToBehind();
    MuseumReleaseMoverAndClearCallbacks();
    sf_museum_SysPlayXA(0x39, 0, 1);
    sf_museum_sub_80017ED8(2, -1);
    if (sf_museum_objectives_8011699C != 0) {
        sf_museum_objectives_8011699C->flags_24 &= ~1;
    }
    sf_museum_LevelObjectiveComplete(0);
}

/* MUSEUM 0x80147134; authored name; prototype counterpart of the use-string callback (model class 0x3B text). */
uint32 sf_MuseumUseText(sint16 id, sint16 kind)
{
    struct SfMuObject { sint32 model_00; uint8 opaque04[44]; sint32 link_30; uint8 opaque34[24]; };
    struct SfMuModel { sint16 type_00; uint8 opaque02[18]; };
#ifdef SF_PS1_MATCHING
    extern struct SfMuObject *sfMuInfo __asm__("gameObjectsInfo");
#else
#define sfMuInfo (*(struct SfMuObject * *)sf_draft_guest_ptr(0x80115CCCu))
#endif
#ifdef SF_PS1_MATCHING
    extern struct SfMuModel *sf_museum_models_80116B98;
#else
#define sf_museum_models_80116B98 (*(struct SfMuModel * *)sf_draft_guest_ptr(0x80116B98u))
#endif
#ifdef SF_PS1_MATCHING
    extern uint32 sf_museum_text_80147C2C;
#else
#define sf_museum_text_80147C2C (*(uint32 *)sf_draft_guest_ptr(0x80147C2Cu))
#endif
#ifdef SF_PS1_MATCHING
    extern uint32 sf_museum_text_80116308;
#else
#define sf_museum_text_80116308 (*(uint32 *)sf_draft_guest_ptr(0x80116308u))
#endif
    sint32 ref;
    sint32 type;

    if (kind != 4) {
        return 0;
    }
    ref = sfMuInfo[id].link_30;
    type = ref == -1 ? 0x3B : (ref == 666 ? 666 : sf_museum_models_80116B98[sfMuInfo[ref].model_00].type_00);
    return type == 0x3B ? sf_museum_text_80147C2C : sf_museum_text_80116308;
#ifndef SF_PS1_MATCHING
#undef sf_museum_models_80116B98
#undef sf_museum_text_80147C2C
#undef sf_museum_text_80116308
#undef sfMuInfo
#endif
}

/* MUSEUM 0x80147200; authored name; prototype counterpart of the level-specific use callback (lock code contact, objective completion). */
void sf_MuseumUseLevSpecObj(sint16 id)
{
    struct SfMuObject { uint8 opaque00[48]; sint32 link_30; uint8 opaque34[24]; };
    struct SfMuHealth { uint8 opaque00[8]; sint16 value_08; };
    struct SfMuState { uint8 opaque00[8]; uint8 mode_08; };
    struct SfMuPlayer { uint8 opaque00[16]; struct SfMuState *state_10; uint8 opaque14[4]; struct SfMuHealth *health_18; };
    extern struct SfMuObject *sfMuInfo __asm__("gameObjectsInfo");
    extern sint16 sf_museum_npc_id2_80116B00;
    extern uint8 sf_museum_lock_xa_80147D34;
    extern sint32 sf_museum_word_80116B2C;
    extern sint32 sf_museum_word_80116B20;
    extern uint8 sf_museum_byte_80116B24;
    extern struct SfMuPlayer *sf_museum_gObjPlayer_80116B9C;
    extern char *sf_museum_text_801162E0;
    extern void sf_museum_sub_8006C9D4(sint32 a, sint32 b);
    extern void sf_museum_sub_8008BBCC(void);
    extern void sf_museum_sub_80017ED8(sint32 a, sint32 b);
    extern sint32 sf_museum_strlen(char *text);
    extern void sf_museum_sub_80017530(char *text, sint32 width);
    extern void sf_museum_sub_80092808(void);
    extern void sf_museum_LevelObjectiveComplete(sint32 objective);

    if (sfMuInfo[id].link_30 == sfMuInfo[sf_museum_npc_id2_80116B00].link_30) {
        sf_museum_sub_8006C9D4(-1, 0x2E);
        sf_museum_sub_8008BBCC();
        sf_museum_lock_xa_80147D34 = 1;
        sf_museum_sub_80017ED8(1, -1);
    }
    if (sf_museum_word_80116B2C != sf_museum_word_80116B20) {
        if (!sf_museum_byte_80116B24 && sf_museum_gObjPlayer_80116B9C->health_18->value_08 > 0 && sf_museum_gObjPlayer_80116B9C->state_10->mode_08 != 6) {
            sf_museum_sub_80017530(sf_museum_text_801162E0, sf_museum_strlen(sf_museum_text_801162E0) * 2 + 24);
            sf_museum_sub_80092808();
        }
    } else {
        sf_museum_LevelObjectiveComplete(1);
    }
}
