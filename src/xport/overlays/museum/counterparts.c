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
