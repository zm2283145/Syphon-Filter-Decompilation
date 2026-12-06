/* MUSEUM.OVL routines reconstructed from the US retail overlay (load 0x80146630), paired by opcode
 * shape with their Nov 11 1998 prototype counterparts in MrSapps/UnfilteredSyphon (upstream 8950f27;
 * used with the author's permission via Discord, per the user; see docs/UPSTREAM.md) as orientation.
 * Retail decides: bodies follow the retail disassembly where it differs from the prototype.
 * Bodies bind PS1 addresses directly, so they build only for PS1 matching. Original translation
 * unit, types and most names are unknown: prototype MAP names are used where the prototype has one,
 * other names are authored. */
#include "sf/overlay_museum.h"

#ifdef SF_PS1_MATCHING
/* MUSEUM 0x801469F0; authored name; prototype func_80141744 (release the path mover, clear level callbacks, raise the alert). */
void MuseumReleaseMoverAndClearCallbacks(void)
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
void MuseumNpcInteraction(sint16 event)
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
sint32 MuseumSwitchUse(sint16 id)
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
uint32 MuseumLockCodeMessage(sint16 id)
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
void MuseumNpcKilled(sint16 id, sint16 by)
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

#else
typedef int sf_overlay_museum_counterparts_ps1_only;
#endif
