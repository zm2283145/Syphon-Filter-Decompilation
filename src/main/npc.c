/* SF1 unit: npc_callbacks */
#include "sf/recovered.h"

uint32_t NPCCombatModeCallback(uint32_t callback_word)
{
    uint32_t previous=sf_npc_combat_callback_word;
    sf_npc_combat_callback_word=callback_word;
    return previous;
}

uint32_t NPCSetCopDeactivateCallback(uint32_t callback_word)
{
    uint32_t previous=sf_npc_cop_deactivate_callback_word;
    sf_npc_cop_deactivate_callback_word=callback_word;
    return previous;
}

uint32_t NPCSetInteractEnteredRangeCallback(uint32_t callback_word)
{
    uint32_t previous=sf_npc_entered_callback_word;
    sf_npc_entered_callback_word=callback_word;
    return previous;
}

uint32_t NPCSetInteractExitedRangeCallback(uint32_t callback_word)
{
    uint32_t previous=sf_npc_exited_callback_word;
    sf_npc_exited_callback_word=callback_word;
    return previous;
}

uint32_t NPCSetInteractOtherCallback(uint32_t callback_word)
{
    uint32_t previous=sf_npc_other_callback_word;
    sf_npc_other_callback_word=callback_word;
    return previous;
}

uint32_t NPCInitData(void)
{
    NPCCombatModeCallback(0);
    NPCSetCopDeactivateCallback(0);
    NPCSetInteractEnteredRangeCallback(0);
    NPCSetInteractExitedRangeCallback(0);
    return NPCSetInteractOtherCallback(0);
}

/* SF1 unit: demo_map_matches part 102 of 270 */
/* 0x80056588: NPCInit (prototype and demo SIPHON.MAP name). Resets the NPC subsystem state: clears the six NPC list slots and their flags, resets the strafe, generator, pop-removal and shoot trackers, live counts, line-of-sight override and visibility distance, sets the alert generation delay to 140, clears the last-played index of every NPC XA table entry and sets the XA spacing to 2048. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void NPCInit(void)
{
    typedef struct SfNpcXAEntry {
        int16_t *tracks_00;
        int16_t count_04;
        int16_t last_06;
    } SfNpcXAEntry;
    extern int32_t npcList[];
    extern uint8_t SfBytes_8011678C[];
    extern int16_t SfNpcStrafeGobjId;
    extern int16_t SfInt16_801167A0;
    extern int16_t SfNpcGenLastId;
    extern int16_t SfHalf_801168C4;
    extern int16_t SfHalf_801167B0;
    extern int16_t SfHalf_801167B4;
    extern int16_t NPCPopRemoveID;
    extern int16_t SfHalf_80116B44;
    extern int16_t SfHalf_80116914;
    extern uint8_t SfByte_80116988;
    extern int32_t SfWord_801168CC;
    extern uint8_t gNPCLevelAlertFlag;
    extern int32_t SfNpcGenLastTick;
    extern uint8_t SfNpcLiveCountSide0;
    extern uint8_t SfNpcLiveCountSide1;
    extern uint8_t SfByte_80116976;
    extern uint8_t SfByte_801167C0;
    extern uint8_t SfByte_801167C4;
    extern int16_t SfHalf_801169BA;
    extern int32_t SfWord_80116794;
    extern int32_t mLosOverride[];
    extern int32_t npcVisibilityDistance;
    extern uint8_t SfByte_8011691C;
    extern uint8_t SfByte_80116961;
    extern uint8_t NPCEndActivationFlag;
    extern int16_t SfHalf_80116A92;
    extern uint8_t direction;
    extern int16_t SfHalf_80116A06;
    extern int16_t SfNpcShootIndex;
    extern uint8_t SfByte_801167C8;
    extern uint8_t NPCLevelAlertGenDelay;
    extern SfNpcXAEntry SfNpcXATable[12][6];
    extern int16_t SfInt16_80116A22;
    extern int16_t SfHalf_80116ACC;
    int32_t i;
    int32_t j;

    for (i = 0; i < 6; i++) {
        npcList[i] = -1;
        SfBytes_8011678C[i] = 0;
    }
    SfByte_80116988 = 0;
    SfWord_801168CC = 0;
    gNPCLevelAlertFlag = 0;
    SfNpcStrafeGobjId = -1;
    SfInt16_801167A0 = -1;
    SfNpcGenLastId = -1;
    SfNpcGenLastTick = -40;
    SfHalf_801168C4 = -1;
    SfHalf_801167B0 = -1;
    SfHalf_801167B4 = -1;
    NPCPopRemoveID = -1;
    SfHalf_80116B44 = -1;
    SfHalf_80116914 = -1;
    SfNpcLiveCountSide0 = 0;
    SfNpcLiveCountSide1 = 0;
    SfByte_80116976 = 0;
    SfByte_801167C0 = 0;
    SfByte_801167C4 = 0;
    SfHalf_801169BA = 0;
    SfWord_80116794 = 0;
    mLosOverride[3] = 0;
    npcVisibilityDistance = 0;
    SfByte_8011691C = 0;
    SfByte_80116961 = 0;
    NPCEndActivationFlag = 0;
    SfHalf_80116A92 = 0;
    direction = 0;
    SfHalf_80116A06 = 0;
    SfNpcShootIndex = 0;
    SfByte_801167C8 = 0;
    NPCLevelAlertGenDelay = 140;
    for (j = 0; j < 12; j++) {
        for (i = 5; i >= 0; i--)
            SfNpcXATable[j][i].last_06 = 0;
    }
    SfInt16_80116A22 = 2048;
    SfHalf_80116ACC = -1;
}
#endif


/* SF1 unit: claude_main_r3 part 23 of 35 */
/* 0x80056698: NPCPlayNextQuipXA (retail inventory name). Plays the next of four XA quips (rotating byte counter) for an object whose mode is below 2 and marks its state. Match-main round 3, reconstructed from the US retail executable. */
void NPCPlayNextQuipXA(int32_t id)
{
    typedef struct SfXqState {
        uint8_t pad00[32];
        uint32_t flags;
        uint8_t pad24[46];
        uint8_t mode;
    } SfXqState;
    typedef struct SfXqObj {
        uint8_t pad00[28];
        SfXqState *state;
    } SfXqObj;
    typedef struct SfXqInfo {
        int32_t type;
        uint8_t pad04[48];
        SfXqObj *runtime;
        uint8_t pad38[20];
    } SfXqInfo;
#ifdef SF_PS1_MATCHING
    extern SfXqInfo *sfXqInfos __asm__("gameObjectsInfo");
#define SF_XQ_INFOS sfXqInfos
#else
#define SF_XQ_INFOS ((SfXqInfo *)(void *)gameObjectsInfo)
#endif
    extern int16_t SfHalf_8010CB1C[];
    extern uint8_t SfByte_80116778;
    extern void SysPlayXA(int32_t track, void *entity, int32_t force);
    SfXqObj *obj = SF_XQ_INFOS[id].runtime;

    if (obj->state->mode < 2) {
        SysPlayXA(SfHalf_8010CB1C[SfByte_80116778 & 3], obj, 0);
        SfByte_80116778++;
        obj->state->flags |= 0x80000000;
    }
#undef SF_XQ_INFOS
}


/* SF1 unit: demo_map_matches part 51 of 270 */
/* 0x80056740: NPCPlayRandXA (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). Plays a random XA voice line of the requested kind for an NPC's voice set, avoiding the line played last and skipping when an XA line is already playing. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void NPCPlayRandXA(uint8_t *obj, int32_t kind)
{
    typedef struct SfPrxEntry { int16_t *tracks; uint8_t count; uint8_t pad05; int16_t used; } SfPrxEntry;
    typedef struct SfPrxNpc { uint8_t pad00[44]; int16_t dist; uint8_t pad2E[34]; uint8_t timer; uint8_t pad51; uint8_t voice; uint8_t pad53; } SfPrxNpc;
    extern SfPrxEntry sfPrxTable[][6] __asm__("SfNpcXATable");
    extern int32_t sfPrxLast __asm__("SfNpcLastXA");
    extern uint8_t *sfPrxPlayer __asm__("gObjPlayer");
    extern uint8_t sfPrxBusy(void) __asm__("SysSoundIsXAPlaying");
    extern void sfPrxPlay(int32_t track, void *obj, int32_t flags) __asm__("SysPlayXA");
    extern int rand(void);
    SfPrxNpc *npc = *(SfPrxNpc **)((uint8_t *)obj + 28);
    SfPrxEntry *e;
    int32_t r;
    int32_t offset;

    if (sfPrxBusy() != 0) {
        return;
    }
    if (npc->timer != 0 && kind >= 2) {
        return;
    }
    if (npc->voice == 12) {
        return;
    }
    e = &sfPrxTable[npc->voice][kind];
    if (e->tracks == NULL) {
        return;
    }
    r = rand() % e->count;
    if (npc->voice == 10) {
        if (!(**(uint32_t **)(sfPrxPlayer + 16) & 2)) {
            return;
        }
        if (npc->dist > 256) {
            return;
        }
    }
    if (kind >= 2) {
        if (sfPrxLast == e->tracks[r]) {
            return;
        }
        if ((e->used >> r) & 1) {
            return;
        }
    }
    offset = 0;
    if (npc->voice == 0) {
        offset = *(uint16_t *)((uint8_t *)obj + 2) & 1;
    } else if (npc->voice == 2) {
        if (!(**(uint32_t **)(sfPrxPlayer + 16) & 2)) {
            return;
        }
        offset = *(uint16_t *)((uint8_t *)obj + 2) & 3;
    }
    sfPrxPlay(e->tracks[r] + offset, obj, 0);
    sfPrxLast = e->tracks[r];
    npc->timer = rand() | 0xC0;
    if (npc->voice < 2) {
        return;
    }
    e->used |= 1 << r;
    if (npc->voice < 3) {
        return;
    }
    npc->timer >>= 1;
}
#endif

/* 0x80060500: NPCActivationOK (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). Decides whether an NPC may be activated: checks its path, the level alert and active-NPC limits and the pop-remove and end-activation flags, deactivating another NPC when needed. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
int32_t NPCActivationOK(int32_t id)
{
    extern uint8_t *sfAokInfos __asm__("gameObjectsInfo");
    extern uint8_t *sfAokModels __asm__("gameObjectsModelInfo");
    extern uint8_t sfAokEnd __asm__("NPCEndActivationFlag");
    extern int16_t sfAokGenId __asm__("SfNpcGenLastId");
    extern int32_t sfAokGenTick __asm__("SfNpcGenLastTick");
    extern uint8_t sfAokActive __asm__("SfByte_80116988");
    extern int16_t sfAokPopRemove __asm__("NPCPopRemoveID");
    extern int32_t sfAokActiveTick __asm__("SfWord_801168CC");
    extern int32_t sfAokTick __asm__("gExeTick");
    extern uint8_t sfAokAlert __asm__("gNPCLevelAlertFlag");
    extern int16_t sfAokLevel __asm__("gSysInfo");
    extern int16_t sfAokSpecific __asm__("gLevelSpecificNpcID");
    extern uint8_t *sfAokLevData __asm__("gLevData");
    extern void sfAokPathInfo(int32_t id, int32_t *a, int32_t *b) __asm__("LevelGetPathInfo");
    extern void sfAokDeactivate(int32_t force, int32_t id) __asm__("NPCTryToDeactivate");
    int32_t a;
    int32_t b;
    int32_t ok = 1;
    int32_t force;
    int32_t type;

    sfAokPathInfo(id, &a, &b);
    if (b == 0) {
        *(uint8_t *)(*(uint8_t **)(sfAokInfos + id * 76 + 52) + 35) |= 2;
        return 0;
    }
    if (sfAokEnd) {
        return 0;
    }
    if (sfAokGenId >= 0 && (uint32_t)(sfAokTick - sfAokGenTick) < 20) {
        if (sfAokGenId == id) {
            sfAokGenId = -1;
        } else {
            ok = 0;
        }
    } else if (sfAokAlert && sfAokLevel == 7) {
        ok = 0;
        if (id == sfAokSpecific) {
            if (sfAokActive < *(int16_t *)(sfAokLevData + 82)) {
                ok = 1;
            } else if (sfAokPopRemove < 0) {
                sfAokDeactivate(0, id);
            }
        }
    } else if (sfAokActive >= *(int16_t *)(sfAokLevData + 82)) {
        if (sfAokPopRemove < 0) {
            force = 0;
            if (sfAokLevel == 11 || sfAokLevel == 12 || sfAokLevel == 13) {
                if (id != 666) {
                    type = *(int16_t *)(sfAokModels + *(int32_t *)(sfAokInfos + id * 76) * 20);
                } else {
                    type = 666;
                }
                if (type == 101 || type == 92) {
                    force = 1;
                }
            }
            sfAokDeactivate(force, id);
        }
        ok = 0;
    }
    if (ok) {
        sfAokActive++;
        sfAokActiveTick = sfAokTick;
    }
    return ok;
}
#endif


/* SF1 unit: counterpart_matches part 94 of 128 */
#ifndef SF_PS1_MATCHING
#undef sfSchWeapon
#undef sfSchSorted
#endif

/* 0x80058BC0: NPCPutFireOnNPCMove (prototype and demo MAP name). Per-tick update of the flames on a burning character: for a character with an NPC block it shows the flames once (sub_8005898C, demo MAP NPCPutFireOnNPCShow), posts the on-fire alert message when the player is not burning, the character still has fire particles (sub_800501F8, demo MAP ParticleIsNPCOnFire) and its heat is below 128, refreshes the fire timer of a living character and moves one tick-selected flame; otherwise it moves all four. Each flame follows a random bone from its bone-table row, and flames of dead characters (or of a player whose fire is going out) are faded. When the last move reports done the NPC burning flag is cleared. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
void NPCPutFireOnNPCMove(int32_t id)
{
    typedef struct SfFireFrame { uint8_t pad_0[20]; int32_t x; int32_t y; int32_t z; } SfFireFrame;
    typedef struct SfFireAnim { uint8_t pad_0[24]; SfFireFrame **frames; } SfFireAnim;
    typedef struct SfFireHealth { uint8_t pad_0[8]; int16_t health; } SfFireHealth;
    typedef struct SfFireNpc { uint8_t pad_0[32]; uint32_t flags; uint8_t pad_24[8]; int16_t heat; uint8_t pad_2e[6]; int16_t timer; } SfFireNpc;
    typedef struct SfFireGobj { uint8_t pad_0[8]; SfFireAnim *anim; uint8_t pad_c[12]; SfFireHealth *healthInfo; SfFireNpc *npc; } SfFireGobj;
    typedef struct SfFirePos { int32_t x; int32_t y; int32_t z; } SfFirePos;
#ifdef SF_PS1_MATCHING
    extern uint8_t *sfFireObjects[] __asm__("gameObjectsInfo");
#define SF_FIRE_OBJECTS sfFireObjects[0]
#else
    extern SfLevelObjectRecord76 *gameObjectsInfo;
#define SF_FIRE_OBJECTS ((uint8_t *)gameObjectsInfo)
#endif
    extern uint8_t gPlayerOnFireFlag;
    extern uint8_t bone[][4];
    extern int32_t gPlayerOffset;
    extern uint32_t gExeTick;
    extern int rand(void);
    extern void sub_8005898C(int32_t id);
    extern int32_t sub_800501F8(int16_t id);
    extern void SysPostMessage(int32_t a, int32_t b, int32_t c, int32_t d, int32_t e, int32_t f, int32_t g, int32_t h);
#ifdef SF_PS1_MATCHING
    extern int32_t ParticleNPCFireMove(int16_t id, SfFirePos *pos, int32_t size);
#else
#define ParticleNPCFireMove(id, pos, size) ParticleNPCFireMove((uint16_t)(id), (int32_t *)(void *)(pos))
#endif
    extern void ParticleNPCFireFade(int32_t id);
    SfFireGobj *obj = *(SfFireGobj **)(SF_FIRE_OBJECTS + id * 76 + 52);
    int32_t done = 0;
    int32_t i;
    int32_t last;
    SfFirePos pos;
    int16_t pid;

    if (obj->npc != NULL) {
        if (!(obj->npc->flags & 4)) {
            sub_8005898C(id);
        }
        if (!gPlayerOnFireFlag && sub_800501F8(id) && obj->npc->heat < 128) {
            SysPostMessage(13, 4, 666, gPlayerOffset, 0, 0, 0, 0);
        }
        if (obj->healthInfo->health != -1) {
            obj->npc->timer = 100;
        }
        last = (gExeTick + id) & 3;
        i = last;
    } else {
        i = 0;
        last = 3;
    }
    for (; i <= last; i++) {
        pos.x = obj->anim->frames[bone[i][rand() & 3]]->x;
        pos.y = obj->anim->frames[bone[i][rand() & 3]]->y;
        pos.z = obj->anim->frames[bone[i][rand() & 3]]->z;
        pos.y = -pos.y;
        pid = id | (i << 12);
        done = ParticleNPCFireMove(pid, &pos, 0);
        if (obj->healthInfo->health == -1 || (id == gPlayerOffset && gPlayerOnFireFlag == 2)) {
            ParticleNPCFireFade(pid);
        }
    }
    if (done && obj->npc != NULL) {
        obj->npc->flags &= ~2;
    }
}

/* 0x80056994: NPCInitHostageTaker (prototype and demo MAP name). Toggles the hostage-taker state of a character: entering sets the hostage flags and fog level, leaving clears them and plays the release sound. Then it names the taker, targets its linked object and walks the linked object chain, toggling each living linked character between held (armoured, health 50) and released (release animation and fog by NPC kind), resetting its awareness and marking it activated. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
void NPCInitHostageTaker(int32_t id)
{
    typedef struct SfHtHealth { uint8_t pad_0[6]; int16_t armor; int16_t health; } SfHtHealth;
    typedef struct SfHtNpc { uint8_t pad_0[32]; uint32_t flags; uint8_t pad_24[33]; uint8_t b45; uint8_t pad_46; uint8_t nameMsgId; uint8_t awareness; uint8_t pad_49[9]; uint8_t kind; } SfHtNpc;
    typedef struct SfHtTarget { int16_t targetId; } SfHtTarget;
    typedef struct SfHtGobj { uint8_t pad_0[2]; int16_t id; uint8_t pad_4[8]; void *move; uint8_t pad_10[4]; SfHtTarget *target; SfHtHealth *healthInfo; SfHtNpc *npc; uint8_t pad_20; uint8_t fog; uint8_t pad_22; uint8_t flags23; } SfHtGobj;
    typedef struct SfHtRecord { uint8_t pad_0[48]; int32_t refId; SfHtGobj *runtime; uint8_t pad_38[20]; } SfHtRecord;
#ifdef SF_PS1_MATCHING
    extern SfHtRecord *sfHtObjects[] __asm__("gameObjectsInfo");
#define SF_HT_OBJECTS sfHtObjects[0]
#else
    extern SfLevelObjectRecord76 *gameObjectsInfo;
#define SF_HT_OBJECTS ((SfHtRecord *)(void *)gameObjectsInfo)
#endif
    extern void NPCSound(int32_t sound, void *pos, int32_t volume, int32_t id);
    extern void CASRequestAction(int32_t id, int32_t action);
    SfHtGobj *cur = SF_HT_OBJECTS[id].runtime;
    SfHtNpc *npc = cur->npc;
    uint32_t flags = npc->flags;
    int32_t ref;
    SfHtHealth *health;
    SfHtGobj *taker = cur;

    if (!(flags & 0x80000)) {
        npc->flags = flags | 0x10;
        cur->npc->flags |= 0x80000;
        cur->fog = 100;
    } else {
        npc->flags = flags & ~0x10;
        cur->npc->flags &= ~0x80000;
        NPCSound(5, cur->move, 32000, cur->id);
    }
    taker->npc->nameMsgId = 99;
    taker->target->targetId = SF_HT_OBJECTS[cur->id].refId;
do {
next:
    ref = SF_HT_OBJECTS[cur->id].refId;
    if (ref >= 0) {
        cur = SF_HT_OBJECTS[ref].runtime;
        npc = cur->npc;
        if (npc != NULL) {
        if (cur->healthInfo->health > 0) {
            if (!(npc->flags & 0x80000)) {
                npc->flags |= 0x80000;
            } else {
                npc->flags &= ~0x80000;
            }
            if (cur->npc->flags & 0x80000) {
                cur->npc->flags |= 0x400000;
                health = cur->healthInfo;
                cur->fog = 1;
                health->armor = 50;
                health->health = 50;
            } else {
                cur->npc->flags &= ~0x400000;
                CASRequestAction(cur->id, 87);
                if (cur->npc->kind != 4) {
                    cur->fog = 0;
                } else {
                    cur->fog = 80;
                }
                cur->flags23 |= 8;
            }
            cur->npc->nameMsgId &= ~1;
            cur->npc->awareness = 0;
            cur->npc->b45 = 0;
            cur->npc->flags |= 8;
            cur->npc->flags |= 0x8000;
        }
        goto next;
        }
    }
    } while (0);
}


/* SF1 unit: demo_map_matches part 36 of 270 */
/* 0x80056C3C: npcHostageSetActivation (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). For a linked hostage NPC (flag 0x10), walks its chain of referenced objects and activates each live one through GSActivateGameObject, or resets its state when deactivating. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void npcHostageSetActivation(void *self, int32_t activate)
{
    typedef struct SfHsaHealth { uint8_t pad00[8]; int16_t health; } SfHsaHealth;
    typedef struct SfHsaNpc { uint8_t pad00[32]; uint32_t flags; } SfHsaNpc;
    typedef struct SfHsaObj {
        uint8_t pad00[2]; int16_t id; uint8_t pad04[20];
        SfHsaHealth *healthInfo; SfHsaNpc *npc;
        uint8_t pad20; uint8_t state21; uint8_t pad22; uint8_t flags23;
    } SfHsaObj;
    typedef struct SfHsaInfo { uint8_t pad00[48]; int32_t refId; SfHsaObj *runtime; uint8_t pad38[20]; } SfHsaInfo;
    extern SfHsaInfo *sfHsaInfos __asm__("gameObjectsInfo");
    extern void *sfHsaCamera[] __asm__("gCamera");
    extern void sfHsaActivate(SfHsaObj *obj, void *camera, int32_t flags) __asm__("GSActivateGameObject");
    SfHsaObj *obj = self;
    int32_t ref;

    if (obj->npc->flags & 0x10) {
    next:
        ref = sfHsaInfos[obj->id].refId;
        if (ref >= 0) {
            obj = sfHsaInfos[ref].runtime;
            if (obj->npc != 0) {
                if (obj->healthInfo->health > 0) {
                    if (activate) {
                        obj->state21 = 255;
                        obj->flags23 &= ~2;
                        sfHsaActivate(obj, *(void **)sfHsaCamera[0], 0);
                    } else {
                        obj->state21 = 1;
                    }
                }
                goto next;
            }
        }
    }
}
#endif


/* SF1 unit: demo_map_matches part 196 of 270 */
/* 0x80056D40: NPCPickHostageTarget (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). Picks a hostage target for an NPC holding a hostage: when the NPC is flagged or in hostage state 0x1000/0x2000, records it as the strafe object, requests CAS action 43 unless already in it, and walks the linked object chain for the first live NPC; with release set and no target, clears the hostage flags, targets the player, raises awareness and records the sighting. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
int32_t NPCPickHostageTarget(int32_t id, int32_t release)
{
    typedef struct SfHtNpc { uint8_t pad00[32]; uint32_t flags; } SfHtNpc;
    typedef struct SfHtHealth { uint8_t pad00[8]; int16_t health; } SfHtHealth;
    typedef struct SfHtCas { uint32_t flags; } SfHtCas;
    typedef struct SfHtObj {
        uint8_t pad00[2];
        int16_t id;
        uint8_t pad04[12];
        SfHtCas *cas;
        uint8_t pad14[4];
        SfHtHealth *health;
        SfHtNpc *npc;
    } SfHtObj;
    typedef struct SfHtInfo {
        uint8_t pad00[36];
        uint32_t flags;
        uint8_t pad28[8];
        int32_t link;
        SfHtObj *runtime;
        uint8_t pad38[20];
    } SfHtInfo;
    extern SfHtInfo *sfHtInfos __asm__("gameObjectsInfo");
    extern int16_t sfHtStrafeId __asm__("SfNpcStrafeGobjId");
    extern int32_t sfHtPlayer __asm__("gPlayerOffset");
    extern void CASRequestAction(int32_t id, int32_t action);
    extern void NPCSetAwarenessLevel(uint8_t *npc, int32_t level, int32_t mode, int32_t force);
    extern void NPCRecordPlayerSighting(uint8_t *gobj);
    SfHtObj *obj = sfHtInfos[id].runtime;
    SfHtObj *hostage;
    int32_t target = -1;
    int32_t ref;
    SfHtInfo *infos;
    uint32_t flags;

    if (*(uint8_t *)&sfHtInfos[obj->id].flags != 0
        || ((flags = sfHtInfos[obj->id].flags) & 0x3000) == 0x1000 || (flags & 0x3000) == 0x2000) {
        ref = id;
        sfHtStrafeId = ref;
        hostage = obj;
        if (!(obj->cas->flags & 0x100))
            CASRequestAction(ref, 43);
        infos = sfHtInfos;
    next:
        ref = infos[hostage->id].link;
        if (ref >= 0) {
            hostage = infos[ref].runtime;
            if (hostage->npc != 0 && hostage->health->health > 0)
                target = ref;
            else
                goto next;
        }
        if (target < 0 && release) {
            obj->npc->flags &= ~1;
            obj->npc->flags &= ~0x10;
            obj->npc->flags &= ~0x80000;
            target = sfHtPlayer;
            NPCSetAwarenessLevel((uint8_t *)obj, 2, 1, 1);
            NPCRecordPlayerSighting((uint8_t *)obj);
        }
    }
    return target;
}
#endif


/* SF1 unit: demo_map_matches part 21 of 270 */
/* 0x80056F0C: NPCShootHostage (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). Marks the NPC as shooting its hostage, raises its awareness and clears flag 0x8000. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void NPCShootHostage(int32_t id)
{
    typedef struct SfNpcObjRecord {
        int32_t opaque00[13];
        uint8_t *runtime;
        int32_t opaque38[5];
    } SfNpcObjRecord;
    extern SfNpcObjRecord *sfNpcObjInfo __asm__("gameObjectsInfo");
    extern void NPCSetAwarenessLevel(uint8_t *npc, int32_t level, int32_t mode, int32_t force);    uint8_t *obj = sfNpcObjInfo[id].runtime;

    *(uint32_t *)(*(uint8_t **)(obj + 28) + 32) |= 1;
    NPCSetAwarenessLevel(obj, 2, 1, 0);
    *(uint32_t *)(*(uint8_t **)(obj + 28) + 32) &= ~0x8000;
}
#endif

/* 0x8005AB10: NPCSetChaseStopFlag (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). Sets or clears the NPC chase-stop flag (0x80000), kneels or stands the NPC accordingly and raises its awareness. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void NPCSetChaseStopFlag(int32_t id, int32_t stop)
{
    typedef struct SfNpcObjRecord {
        int32_t opaque00[13];
        uint8_t *runtime;
        int32_t opaque38[5];
    } SfNpcObjRecord;
    extern SfNpcObjRecord *sfNpcObjInfo __asm__("gameObjectsInfo");
    extern void NPCSetAwarenessLevel(uint8_t *npc, int32_t level, int32_t mode, int32_t force);    extern void NPCKneel(uint8_t *gobj);
    extern void NPCStand(uint8_t *gobj);
    uint8_t *obj = sfNpcObjInfo[id].runtime;
    uint8_t *npc = *(uint8_t **)(obj + 28);

    if (stop) {
        *(uint32_t *)(npc + 32) |= 0x80000;
    } else {
        *(uint32_t *)(npc + 32) &= ~0x80000;
    }
    if (stop) {
        npc[75] = 0;
        NPCKneel(obj);
    } else {
        npc[75] = 0;
        npc[65] = 0;
        NPCStand(obj);
    }
    NPCSetAwarenessLevel(obj, 2, 1, 0);
}
#endif


/* SF1 unit: claude_main_r18_forced part 5 of 14 */
#ifdef SF_PS1_MATCHING
/* NPCPickNPCTarget. FORCED: shaping_local keeps the signed strafe snapshot
 * and mask live together, and the flat normal uses a full XYZ difference.
 * The empty asm_barrier preserves the second strafe read on the fallback path. */
int32_t NPCPickNPCTarget(int32_t self)
{
    typedef struct SfNpTarget { int16_t targetId; int16_t pad02; uint32_t flags; uint8_t pad08[80]; int16_t unk58; int16_t unk5A; int16_t unk5C; } SfNpTarget;
    typedef struct SfNpHealth { uint8_t pad00[8]; int16_t health; } SfNpHealth;
    typedef struct SfNpNpc {
        SfNpcPickVec dir;
        uint8_t pad10[16];
        uint32_t flags;
        uint8_t pad24[8];
        int16_t unk2C;
        uint8_t pad2E[6];
        int16_t unk34;
        uint8_t pad36[11];
        uint8_t unk41;
        uint8_t pad42[3];
        uint8_t unk45;
        uint8_t pad46;
        uint8_t nameMsgId;
        uint8_t pad48[3];
        uint8_t unk4B;
        uint8_t pad4C[6];
        uint8_t unk52;
    } SfNpNpc;
    typedef struct SfNpCas { uint32_t flags; } SfNpCas;
    typedef struct SfNpGobj { uint8_t pad00[2]; int16_t id; uint8_t pad04[8]; SfNpcPickVec *move; SfNpCas *cas; SfNpTarget *target; SfNpHealth *healthInfo; SfNpNpc *npc; } SfNpGobj;
    typedef struct SfNpInfo { uint8_t pad00[52]; SfNpGobj *runtime; uint8_t pad38[20]; } SfNpInfo;
    extern SfNpInfo *sfInfo_ __asm__("gameObjectsInfo");
    extern int32_t sfPlayerOffset_ __asm__("gPlayerOffset");
    extern SfNpGobj *sfObjPlayer_ __asm__("gObjPlayer");
    extern int16_t sfSysLevel_ __asm__("gSysInfo");
    extern int32_t sfNpcList_[] __asm__("npcList");
    extern int16_t sfGetNPCIndex_ __asm__("getNPCIndex");
    extern SfNpcPickVec sfPcPos_ __asm__("pcPos");
    extern SfNpcPickVec sfFlatDir_ __asm__("D_8011CEB8");
    extern uint8_t sfSide0_ __asm__("SfNpcLiveCountSide0");
    extern uint8_t sfSide1_ __asm__("SfNpcLiveCountSide1");
    extern int16_t sfStrafeId_ __asm__("SfNpcStrafeGobjId");
    extern int16_t sfCopNearest_ __asm__("SfHalf_801167B4");
    extern int16_t sfCop2Nearest_ __asm__("SfHalf_801167B0");
    extern uint8_t sfCopKilledByPC_ __asm__("SfByte_80116976");
    extern int16_t sfXaNpc_ __asm__("SfHalf_80116ACC");
    extern void sfFuzzy_(SfNpcPickVec *a, SfNpcPickVec *b, int32_t *out) __asm__("EGSGeometry_GetFuzzyDistancePoint2Point");
    extern int32_t sfPickHostage_(int32_t self, int32_t arg) __asm__("NPCPickHostageTarget");
    extern int32_t sfKneelRelease_(uint8_t *obj) __asm__("npcRequestKneelRelease");
    extern void sfPlayXA_(int32_t id, void *a, int32_t b) __asm__("SysPlayXA");
#define NPC_SCAN_IDS(id, i)                  \
    for (; i < 6; i++) {                     \
        id = sfNpcList_[i];                  \
        if (id >= 0) {                       \
            sfGetNPCIndex_ = i + 1;          \
            break;                           \
        }                                    \
    }
#define NPC_NEXT_ID(id, i) \
    id = -1;               \
    i = sfGetNPCIndex_;    \
    NPC_SCAN_IDS(id, i)
    int32_t best = 0x7FFFFFF;
    int32_t copBest = 0x7FFFFFF;
    SfNpGobj *obj = sfInfo_[self].runtime;
    SfNpNpc *npc = obj->npc;
    int32_t target = obj->target->targetId;
    int32_t cop2Best = 0x7FFFFFF;
    SfNpcPickVec pos;
    int32_t dist;
    int32_t dist2;
    int32_t d3;
    int32_t d4;
    int32_t d5;
    int32_t id;
    int32_t i;
    int32_t j;
    SfNpGobj *o;

    if (sfSysLevel_ == 14) {
        if (obj->healthInfo->health > 0) {
            if (target < 0) {
                o = 0;
            } else {
                o = sfInfo_[target].runtime;
            }
            if (npc->flags & 0x100000) {
                if (o == 0 || o->healthInfo->health <= 0 || (o->npc != 0 && !(o->npc->flags & 0x200))) {
                    target = -1;
                    npc->flags &= ~0x100000;
                }
            } else {
                pos = *obj->move;
                sfGetNPCIndex_ = 0;
                j = 0;
                NPC_SCAN_IDS(id, j)
                sfSide0_ = 0;
                sfSide1_ = 0;
                sfFuzzy_(&pos, &sfPcPos_, &dist);
                target = -1;
                if (dist <= 480) {
                    target = sfPlayerOffset_;
                    best = dist;
                }
                while (id >= 0) {
                    o = sfInfo_[id].runtime;
                    if (o->healthInfo->health > 0 && (o->npc->flags & 1)) {
                        if (!(o->npc->nameMsgId & 1)) {
                            sfSide0_++;
                        } else {
                            sfSide1_++;
                        }
                        if ((uint8_t)!(obj->npc->nameMsgId & 1) != (uint8_t)!(o->npc->nameMsgId & 1)) {
                            sfFuzzy_(&pos, o->move, &dist);
                            if (dist < best) {
                                target = id;
                                best = dist;
                            }
                        }
                    }
                    NPC_NEXT_ID(id, i);
                }
                if (target < 0 && !(sfObjPlayer_->cas->flags & 0x200000)) {
                    target = sfPlayerOffset_;
                }
            }
            npc->unk4B = 0;
        }
    } else if (sfSysLevel_ == 13) {
        if (npc->unk52 >= 3) {
            target = -1;
            if (obj->healthInfo->health > 0) {
                SfNpcPickVec other;

                sfStrafeId_ = obj->id;
                pos = *obj->move;
                sfGetNPCIndex_ = 0;
                j = 0;
                NPC_SCAN_IDS(id, j)
                while (id >= 0) {
                    if (id != obj->id) {
                        o = sfInfo_[id].runtime;
                        other = *o->move;
                        sfFuzzy_(&pos, &other, &dist2);
                        if (o->healthInfo->health != -1) {
                            SfNpcPickVecDiffFlatNorm(&sfFlatDir_, &pos, &other);
                            if ((SfNpcPickVecDotXZ(&sfFlatDir_, &npc->dir) < 0 || dist2 < 480) && dist2 < best) {
                                target = id;
                                best = dist2;
                            }
                        }
                    }
                    NPC_NEXT_ID(id, i);
                }
                npc->unk4B = 0;
                if (target < 0) {
                    if (npc->unk41 != 0) {
                        npc->unk41 = 0;
                    }
                    return target;
                }
            }
        } else {
            int32_t strafe = sfStrafeId_;
            uint32_t mask = 0x100000;
            __asm__("" : : "r"(strafe), "r"(mask) : "memory");
            if (npc->flags & mask) {
                /* NPCDamaged stores the attacker ID before setting this bit. */
                o = sfInfo_[target].runtime;
                npc->flags |= 1;
                if (o != 0 && o->healthInfo->health > 0 && (o->npc == 0 || (o->npc->flags & 0x200))) {
                    if (target != obj->target->unk5A || obj->target->unk58 > 0) {
                        return target;
                    }
                }
                target = -1;
                npc->flags &= ~0x100000;
                npc->flags &= ~1;
                npc->nameMsgId |= 1;
            } else {
                target = sfStrafeId_;
            }
        }
    } else if (npc->flags & 0x10) {
        target = sfPickHostage_(self, 1);
    } else if (obj->healthInfo->health > 0) {
        SfNpcPickVec other;
        SfNpGobj *victim;

        if ((npc->nameMsgId & 1) && (obj->target->flags & 2) && target >= 0 && sfInfo_[target].runtime->healthInfo->health > 0) {
            return target;
        }
        victim = 0;
        if (obj->target->unk5C >= 0) {
            victim = sfInfo_[obj->target->unk5C].runtime;
        }
        npc->unk34 = 100;
        if (!(obj->npc->nameMsgId & 1) && sfCopNearest_ == self && sfCopKilledByPC_) {
            target = sfPlayerOffset_;
        } else if ((obj->npc->nameMsgId & 1) && victim != 0 &&
                   (victim->id == sfPlayerOffset_ || (!(victim->npc->nameMsgId & 1) && (victim->npc->flags & 1)))) {
            target = victim->id;
        } else {
            other = *obj->move;
            sfGetNPCIndex_ = 0;
            j = 0;
            NPC_SCAN_IDS(id, j)
            sfSide0_ = 0;
            if (obj->npc->nameMsgId & 1) {
                if (sfSysLevel_ != 3 || (obj->id & 1)) {
                    target = sfPlayerOffset_;
                    sfFuzzy_(&other, sfObjPlayer_->move, &best);
                } else {
                    target = -1;
                }
            } else {
                target = -1;
            }
            while (id >= 0) {
                o = sfInfo_[id].runtime;
                if (o->healthInfo->health > 0 && (o->npc->flags & 1)) {
                    if (!(o->npc->nameMsgId & 1)) {
                        sfSide0_++;
                        if (o->npc->unk2C < copBest) {
                            sfCopNearest_ = o->id;
                            copBest = o->npc->unk2C;
                        }
                        if (obj->npc->nameMsgId & 1) {
                            sfFuzzy_(&other, o->move, &d3);
                            if (d3 < best) {
                                target = id;
                                best = d3;
                            }
                        }
                    } else {
                        if (o->npc->unk2C < cop2Best) {
                            sfCop2Nearest_ = o->id;
                            cop2Best = o->npc->unk2C;
                        }
                        if (!(obj->npc->nameMsgId & 1)) {
                            sfFuzzy_(&other, o->move, &d4);
                            if (d4 < best) {
                                target = id;
                                best = d4;
                            }
                        }
                    }
                }
                NPC_NEXT_ID(id, i);
            }
            if (target < 0) {
                if ((obj->npc->nameMsgId & 1) || sfCopKilledByPC_) {
                    target = sfPlayerOffset_;
                } else {
                    sfKneelRelease_((uint8_t *)obj);
                    npc->unk41 = 0;
                    npc->unk45 = 0;
                    if (obj->id == sfXaNpc_) {
                        sfFuzzy_(&other, &sfPcPos_, &d5);
                        if (d5 < 640) {
                            sfPlayXA_(68, 0, 1);
                            sfXaNpc_ = -1;
                        }
                    }
                }
            }
        }
    }
    return target;
#undef NPC_SCAN_IDS
#undef NPC_NEXT_ID
}
#endif


/* SF1 unit: main_a_retail part 166 of 278 */
/* NPCDamaged: retail 0x80057B14, 160 bytes; prototype 0x800590D8 (SIPHON.MAP). */
void NPCDamaged(int32_t npc, int32_t attacker)
{
    extern SfLevelObjectRecord76 * gameObjectsInfo;
    uint8_t *gobj;
    uint8_t *other;
    if (npc >= 0 && attacker >= 0) {
        gobj = *(uint8_t **)((uint8_t *)&gameObjectsInfo[npc] + 52);
        other = *(uint8_t **)((uint8_t *)&gameObjectsInfo[attacker] + 52);
        if (gobj[34] == 2 && (uint8_t)(other[34] - 1) < 2) {
            **(int16_t **)(gobj + 20) = (int16_t)attacker;
            *(int32_t *)(*(uint8_t **)(gobj + 28) + 32) |= 0x100000;
        }
    }
}


/* SF1 unit: main_a_retail part 236 of 278 */
/* NPCSoundGobj: retail 0x80057EF0, 252 bytes; prototype 0x800594B4 (SIPHON.MAP). */
void NPCSoundGobj(int32_t type, int32_t id, void * position, int32_t value)
{
    extern int32_t gPlayerOffset;
    extern void NPCSound(int32_t type, void *position, int32_t value, int32_t id);
    extern void NPCSoundFromPC(int32_t type, int32_t value);
    uint8_t *gobj;
    uint8_t *npc;
    if (id < 0)
        return;
    gobj = *(uint8_t **)((uint8_t *)&gameObjectsInfo[id] + 52);
    if (id == gPlayerOffset) {
        if (type != 1) {
            NPCSoundFromPC(3, value);
            return;
        }
        type = 3;
    } else if (type == 4) {
        *(int16_t *)(*(uint8_t **)(gobj + 28) + 54) = (int16_t)value;
        *(*(uint8_t **)(gobj + 28) + 64) = (uint8_t)type;
    }
    if (id != gPlayerOffset) {
        npc = *(uint8_t **)(gobj + 28);
        if (npc == 0)
            return;
        if ((*(uint32_t *)(npc + 32) & 1) && **(int16_t **)(gobj + 20) != gPlayerOffset)
            return;
    }
    if (position == 0)
        position = *(void **)(gobj + 12);
    NPCSound(type, position, value, id);
}

/* NPCSoundFromPC: retail 0x80057DD4, 284 bytes; prototype 0x80059398 (SIPHON.MAP). */
void NPCSoundFromPC(int32_t type, int32_t value)
{
    extern int32_t npcList[];
    extern int16_t getNPCIndex;
    int32_t id;
    int32_t i;
    uint8_t *npc;
    if (value > 35000)
        value = 35000;
    getNPCIndex = 0;
    {
        int32_t k;
        for (k = 0; k < 6; k++) {
            id = npcList[k];
            if (id >= 0) {
                getNPCIndex = (int16_t)(k + 1);
                break;
            }
        }
    }
    while (id >= 0) {
        npc = *(uint8_t **)(*(uint8_t **)((uint8_t *)&gameObjectsInfo[id] + 52) + 28);
        if (npc != 0 && *(int16_t *)(npc + 54) < value && *(int16_t *)(npc + 44) < value) {
            *(int16_t *)(npc + 54) = (int16_t)value;
            npc[64] = (uint8_t)type;
        }
        id = -1;
        for (i = getNPCIndex; i < 6; i++) {
            id = npcList[i];
            if (id >= 0) {
                getNPCIndex = (int16_t)(i + 1);
                break;
            }
        }
    }
}

/* NPCSound: retail 0x80057BB4, 544 bytes; prototype 0x80059178 (SIPHON.MAP). */
void NPCSound(int32_t type, void * position, int32_t value, int32_t id)
{
    extern int32_t npcList[];
    extern int16_t getNPCIndex;
    int32_t npcId;
    int32_t i;
    uint8_t *gobj;
    uint8_t *npc;
    int32_t distance;
#define SF_NPC_LIST_NEXT(start) \
    npcId = -1; \
    for (i = (start); i < 6; i++) { \
        npcId = npcList[i]; \
        if (npcId >= 0) { \
            getNPCIndex = (int16_t)(i + 1); \
            break; \
        } \
    }
    getNPCIndex = 0;
    {
        int32_t k;
        for (k = 0; k < 6; k++) {
            npcId = npcList[k];
            if (npcId >= 0) {
                getNPCIndex = (int16_t)(k + 1);
                break;
            }
        }
    }
    if (value >= 3200 || type == 0) {
        while (npcId >= 0) {
            if (npcId != id) {
                npc = *(uint8_t **)(*(uint8_t **)((uint8_t *)&gameObjectsInfo[npcId] + 52) + 28);
                *(int16_t *)(npc + 54) = (int16_t)value;
                npc[64] = (uint8_t)type;
            }
            SF_NPC_LIST_NEXT(getNPCIndex)
        }
    } else {
        while (npcId >= 0) {
            if (npcId != id) {
                gobj = *(uint8_t **)((uint8_t *)&gameObjectsInfo[npcId] + 52);
                npc = *(uint8_t **)(gobj + 28);
                if (*(int16_t *)(npc + 54) == 0 && npc != 0) {
                    EGSGeometry_GetFuzzyDistancePoint2Point((uint32_t)(uintptr_t)position, *(uint32_t *)(gobj + 12), (uint32_t)(uintptr_t)&distance);
                    if (distance < value) {
                        *(int16_t *)(npc + 54) = (int16_t)value;
                        npc[64] = (uint8_t)type;
                    }
                }
            }
            SF_NPC_LIST_NEXT(getNPCIndex)
        }
    }
#undef SF_NPC_LIST_NEXT
}


/* SF1 unit: main_a_retail part 66 of 278 */
/* NPCRegPCSound: retail 0x80057FEC, 112 bytes; prototype 0x800595B0 (SIPHON.MAP). */
void NPCRegPCSound(int16_t id)
{
    extern int32_t gPlayerOffset;
    extern uint32_t gExeTick;
    extern uint8_t * gObjPlayer;
    extern void NPCSoundFromPC(int32_t sound, int32_t volume);
    if (id == gPlayerOffset && !(gExeTick & 7) && (*(uint8_t **)(gObjPlayer + 16))[8] != 2)
        NPCSoundFromPC(2, 480);
}


/* SF1 unit: counterpart_matches part 105 of 128 */
/* 0x8005805C: NPCGobjInit (prototype MAP name). Initialises an NPC game object: path start point and spawn position from pathInfo, armor for player-linked or flagged records, weapon reaction and CAS mode from gWeaponInfo, linked-object voice/flag rules, awareness level from record flags and the level-specific NPC IDs. Retail passes &pathInfo with an absolute lui/addiu (ASPSX 2.77 la), modelled by the adapter --absolute-la flag; gameObjectsInfo is reached absolutely (--absolute-externs). Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
void NPCGobjInit(uint8_t *gobj)
{
    typedef struct SfNgNpc {
        int32_t dir[3];
        uint8_t pad_0c[20];
        uint32_t flags;
        int32_t word_24;
        uint8_t pad_28[4];
        int16_t half_2c;
        uint8_t pad_2e[2];
        int16_t half_30;
        int16_t floor_y;
        int16_t half_34;
        int16_t half_36;
        int16_t reaction;
        uint8_t pad_3a[2];
        int32_t cas_action;
        uint8_t pad_40;
        uint8_t byte_41;
        uint8_t byte_42;
        uint8_t cur_point;
        uint8_t byte_44;
        uint8_t byte_45;
        uint8_t byte_46;
        uint8_t kind;
        uint8_t awareness;
        uint8_t byte_49;
        uint8_t byte_4a;
        uint8_t path_flags;
        uint8_t byte_4c;
        uint8_t pad_4d[3];
        uint8_t xa_timer;
        uint8_t pad_51;
        uint8_t voice;
        uint8_t byte_53;
        uint8_t byte_54;
    } SfNgNpc;
    typedef struct SfNgFrame { uint8_t pad_00[20]; int32_t x, y, z, relative; } SfNgFrame;
    typedef struct SfNgAnim { uint8_t pad_00[11]; uint8_t flags; SfNgFrame *frame; } SfNgAnim;
    typedef struct SfNgHealth { uint8_t pad_0[6]; int16_t armor; } SfNgHealth;
    typedef struct SfNgGobj {
        uint8_t pad_00[2];
        int16_t id;
        uint8_t pad_04[4];
        SfNgAnim *anim;
        uint8_t pad_0c[12];
        SfNgHealth *health;
        SfNgNpc *npc;
        uint8_t pad_20[2];
        uint8_t npc_state;
        uint8_t flags;
    } SfNgGobj;
    typedef struct SfNgRecord { int32_t model; uint8_t pad_04[20]; int32_t t[3]; int32_t flags; uint8_t pad_28[8]; int32_t ref; SfNgGobj *runtime; uint8_t pad_38[20]; } SfNgRecord;
    typedef struct SfNgModel { int16_t type; uint8_t pad_02[18]; } SfNgModel;
    typedef struct SfNgPath { int16_t x, y, z; uint8_t flags; } SfNgPath;
    typedef struct SfNgWpn { uint8_t pad_0[9]; uint8_t reaction; uint8_t pad_a[2]; uint32_t flags; uint8_t pad_10[16]; } SfNgWpn;
    extern uint8_t *pathInfo;
    extern int32_t LevelGetPathInfo(int32_t index, int32_t *first, int32_t *second);
    extern void NPCUninitSlot(uint8_t *slot);
    extern void PlayerCASInit(uint8_t *gobj, int32_t mode);
    extern void NPCSetAwarenessLevel(uint8_t *npc, int32_t level, int32_t mode, int32_t force);
    extern void LevelSetLevelSpecificNpcID(int16_t id);
    extern void LevelSetLevelSpecificNpcID2(int16_t id);
    extern int rand(void);
#ifdef SF_PS1_MATCHING
    extern SfNgRecord *sfNgObjects __asm__("gameObjectsInfo");
    extern SfNgModel *sfNgModels[] __asm__("gameObjectsModelInfo");
    extern int32_t sfNgPlayer[] __asm__("gPlayerOffset");
    extern int16_t sfNgLevel[] __asm__("gSysInfo");
    extern SfNgWpn sfNgWpn[] __asm__("gWeaponInfo");
    extern int32_t sfNgPathInfo[] __asm__("pathInfo");
#define SF_NG_PATH_ADDR sfNgPathInfo
#define SF_NG_OBJECTS sfNgObjects
#define SF_NG_MODELS sfNgModels[0]
#define SF_NG_PLAYER sfNgPlayer[0]
#define SF_NG_LEVEL sfNgLevel[0]
#define SF_NG_WPN sfNgWpn
#else
    extern SfLevelObjectRecord76 *gameObjectsInfo;
    extern SfLevelModelRecord20 *gameObjectsModelInfo;
    extern uint16_t gSysInfo[];
    extern uint8_t gWeaponInfo[];
#define SF_NG_OBJECTS ((SfNgRecord *)(void *)gameObjectsInfo)
#define SF_NG_MODELS ((SfNgModel *)(void *)gameObjectsModelInfo)
#define SF_NG_PLAYER gPlayerOffset
#define SF_NG_LEVEL ((int16_t)gSysInfo[0])
#define SF_NG_WPN ((SfNgWpn *)(void *)gWeaponInfo)
#define SF_NG_PATH_ADDR ((int32_t *)(void *)&pathInfo)
#endif
#define SF_NG_PATH ((SfNgPath *)pathInfo)
#define SF_NG_RECORD(i) (&SF_NG_OBJECTS[i])
#define SF_NG_TYPE(i) ((i) != 666 ? SF_NG_MODELS[SF_NG_RECORD(i)->model].type : 666)
#define SF_NG_INDEX(r) (((uint8_t *)(r))[36] != 0 ? ((uint8_t *)(r))[36] \
    : ((*(uint32_t *)((uint8_t *)(r) + 36) & 0x3000) == 0x1000 ? 19 \
    : ((*(uint32_t *)((uint8_t *)(r) + 36) & 0x3000) == 0x2000 ? 20 : 0)))
#define g ((SfNgGobj *)gobj)
    struct { int32_t x, y, z, pad; } pos;
    SfNgNpc *npc;
    SfNgGobj *ref;
    int32_t start;
    int32_t refId;
    int32_t type;
    int32_t level;
    int32_t reaction;
    int32_t w;
    uint8_t kind;

    npc = g->npc;
    g->npc_state = 2;
    npc->cur_point = 255;
    npc->byte_49 = 255;
    npc->byte_4c = 20;
    npc->half_2c = 2400;
    npc->flags = 0;
    npc->byte_44 = 0;
    npc->dir[2] = 0;
    npc->dir[1] = 0;
    npc->dir[0] = 0;
    npc->byte_46 = 5;
    LevelGetPathInfo(g->id, &start, SF_NG_PATH_ADDR);
    if (pathInfo == 0) {
        start = 99;
    } else if (start < 0) {
        start = 2;
    } else if (start >= 99) {
        start = 98;
    }
    npc->kind = start;
    npc->awareness = 0;
    npc->half_34 = 100;
    npc->half_36 = 0;
    npc->byte_4a = 0;
    npc->byte_53 = 0;
    npc->byte_54 = 0;
    if (SF_NG_LEVEL < 7) {
        npc->voice = 0;
    } else {
        npc->voice = 1;
    }
    w = SF_NG_INDEX(SF_NG_RECORD(g->id));
    reaction = SF_NG_WPN[w].reaction;
    npc->byte_41 = 0;
    npc->word_24 = 0;
    npc->reaction = reaction;
    if (g->id == SF_NG_PLAYER || (SF_NG_RECORD(g->id)->flags & 0x4000)) {
        if (SF_NG_TYPE(g->id) != 2) {
            g->health->armor = 600;
        } else {
            g->health->armor = 2400;
        }
    }
    npc->byte_45 = 0;
    npc->half_30 = 0;
    npc->byte_42 = 0;
    npc->flags |= 0x800;
    NPCUninitSlot(gobj);
    pos.x = SF_NG_PATH->x;
    pos.y = SF_NG_PATH->y;
    pos.z = SF_NG_PATH->z;
    SF_NG_RECORD(g->id)->t[0] = pos.x;
    SF_NG_RECORD(g->id)->t[1] = -pos.y;
    SF_NG_RECORD(g->id)->t[2] = pos.z;
    if (g->anim->frame->relative == 0) {
        g->anim->frame->x = pos.x;
        g->anim->frame->y = -pos.y;
        g->anim->frame->z = pos.z;
    } else {
        EGSFrameSetPosition((SfFrame *)(void *)g->anim->frame, 0, (const SfVector3 *)(void *)&pos);
    }
    EGSFrameUpdateHierarchy(g->anim->frame);
    npc->floor_y = pos.y;
    npc->path_flags = SF_NG_PATH->flags >> 4;
    g->anim->flags &= ~0x20;
    if ((SF_NG_RECORD(g->id)->flags & 0x8000) && SF_NG_TYPE(g->id) != 92) {
        g->flags |= 2;
    } else {
        g->flags &= ~2;
    }
    npc->xa_timer = rand() | 0xC0;
    if (SF_NG_TYPE(g->id) != 60) {
        PlayerCASInit(gobj, (SF_NG_WPN[SF_NG_INDEX(SF_NG_RECORD(g->id))].flags >> 3) & 7);
    }
    npc->cas_action = 0;
    refId = SF_NG_RECORD(g->id)->ref;
    if (refId >= 0 && (ref = SF_NG_RECORD(refId)->runtime) != 0) {
        type = SF_NG_TYPE(ref->id);
        if (type == 46) {
            npc->kind = 0;
            npc->voice = 12;
            npc->flags |= 8;
        } else if (g->npc->kind != 2 && (type == 55 || type == 44 || type == 61 || type == 33)) {
            npc->flags |= 0x1000000;
        }
    }
    kind = npc->kind;
    if (kind < 2) {
        npc->kind = kind + 98;
        npc->flags |= 1;
        NPCSetAwarenessLevel(gobj, 2, 1, 0);
        if (!(g->npc->kind & 1) && SF_NG_LEVEL == 0 && !(npc->flags & 8)) {
            npc->voice = 2;
        }
    } else {
        if (kind == 3) {
            npc->kind = 90;
            LevelSetLevelSpecificNpcID(g->id);
        }
        if (npc->kind == 4) {
            npc->kind = 91;
            LevelSetLevelSpecificNpcID2(g->id);
        }
        level = (SF_NG_RECORD(g->id)->flags & 0x300) >> 8;
        if (level >= 2) {
            NPCSetAwarenessLevel(gobj, level - 1, 1, 0);
        }
    }
    if ((SF_NG_LEVEL == 11 || SF_NG_LEVEL == 12) && SF_NG_TYPE(g->id) == 92) {
        npc->voice = 10;
    }
    if (SF_NG_TYPE(g->id) == 101) {
        npc->voice = 11;
        if (SF_NG_LEVEL != 13) {
            npc->flags |= 0x8000000;
            npc->flags |= 0x20000000;
        }
    }
#undef g
#undef SF_NG_INDEX
#undef SF_NG_TYPE
#undef SF_NG_RECORD
#undef SF_NG_PATH
#undef SF_NG_WPN
#undef SF_NG_PATH_ADDR
#undef SF_NG_LEVEL
#undef SF_NG_PLAYER
#undef SF_NG_MODELS
#undef SF_NG_OBJECTS
}


/* SF1 unit: demo_map_matches part 7 of 270 */
/* 0x800588A8: NPCSurrender (demo SIPHON.MAP name; not in the prototype MAP, so the name rests on demo address-order alignment only). For a living NPC (animation health above 0) that has not surrendered yet (NPC flag 0x400000): requests action 86, and when its object record holds a weapon (byte 36 set or weapon kind 0x1000/0x2000) drops it (WeaponDrop mode 1), requests action 37 and clears NPC byte 65; then sets the surrendered flag. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void NPCSurrender(uint8_t *gobj)
{
    extern void CASRequestAction(int32_t id, int32_t action);
    extern void WeaponDrop(void *weapon, int32_t mode);
    uint8_t *npc = *(uint8_t **)(gobj + 28);

    if (*(int16_t *)(*(uint8_t **)(gobj + 24) + 8) > 0 && !(*(uint32_t *)(npc + 32) & 0x400000)) {
        uint8_t *info;
        uint32_t kind;

        CASRequestAction(*(int16_t *)(gobj + 2), 86);
        info = (uint8_t *)((uintptr_t)(*(int16_t *)(gobj + 2) * 76) + (uintptr_t)gameObjectsInfo);
        if (info[36] != 0 || (kind = *(uint32_t *)(info + 36) & 0x3000) == 0x1000 || kind == 0x2000) {
            WeaponDrop(gobj, 1);
            CASRequestAction(*(int16_t *)(gobj + 2), 37);
            npc[65] = 0;
        }
        *(uint32_t *)(npc + 32) |= 0x400000;
    }
}
#endif


/* SF1 unit: demo_map_matches part 42 of 270 */
/* 0x800638E4: NPCDoShootingSchedule (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). Round-robins one NPC per tick through the shooting schedule: advances the shared shoot index over the NPC list and lets the next armed, aware NPC with a live target take its shot. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void NPCDoShootingSchedule(void)
{
    typedef struct SfDssInfo { int32_t model; uint8_t pad04[48]; uint8_t *runtime; uint8_t pad38[20]; } SfDssInfo;
    typedef struct SfDssModel { int16_t type; uint8_t pad02[18]; } SfDssModel;
    extern SfDssInfo *sfDssInfos __asm__("gameObjectsInfo");
    extern SfDssModel *sfDssModels __asm__("gameObjectsModelInfo");
    extern int16_t SfNpcShootIndex;
    extern int16_t SfNpcStrafeGobjId;
    extern int32_t npcList[];
    extern void NPCTakeShot(uint8_t *obj, int32_t target);
    int32_t i;
    int32_t id;
    uint8_t *obj;
    uint8_t *npc;
    uint32_t flags;

    for (i = 5; i != -1; i--) {
        SfNpcShootIndex++;
        if (SfNpcShootIndex >= 6) {
            SfNpcShootIndex = 0;
        }
        id = npcList[SfNpcShootIndex];
        if (id < 0) {
            continue;
        }
        if (id != 666 && sfDssModels[sfDssInfos[id].model].type == 3) {
            continue;
        }
        obj = sfDssInfos[id].runtime;
        if (*(int16_t *)(*(uint8_t **)(obj + 24) + 8) == -1) {
            continue;
        }
        npc = *(uint8_t **)(obj + 28);
        flags = *(uint32_t *)(npc + 32);
        if (npc[65] && (flags & 0x2000) && (!(flags & 0x1000) || *(int16_t *)(obj + 2) == SfNpcStrafeGobjId)
            && (*(uint32_t *)(*(uint8_t **)(obj + 12) + 404) & 0x100000) && *(int32_t *)(npc + 60) == 0) {
            NPCTakeShot(obj, *(int16_t *)(npc + 44));
        }
        return;
    }
}
#endif

/* 0x8005898C: NPCPutFireOnNPCShow (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). Sets an NPC on fire: attaches the NPC fire particle show at a body bone, flags the NPC as burning and handles the taser and player-offset special cases. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void NPCPutFireOnNPCShow(int32_t id)
{
    typedef struct SfPfVec { int32_t vx; int32_t vy; int32_t vz; } SfPfVec;
    typedef struct SfPfInfo { uint8_t pad00[52]; uint8_t *runtime; uint8_t pad38[20]; } SfPfInfo;
    extern SfPfInfo *sfPfInfos __asm__("gameObjectsInfo");
    extern int32_t gPlayerOffset;
    extern uint8_t bone[][4];
    extern int16_t sfPfTaserId __asm__("gTaserGobjID");
    extern void ParticleNPCFireShow(int16_t id, SfPfVec *pos, int32_t size);
    extern void CASRequestAction(int32_t id, int32_t action);
    SfPfVec pos;
    int32_t size;
    int32_t i;
    uint8_t *obj = sfPfInfos[id].runtime;
    uint8_t *npc;

    if (*(int16_t *)(*(uint8_t **)(obj + 24) + 8) <= 0) {
        return;
    }
    if (id != gPlayerOffset && !(*(uint32_t *)(*(uint8_t **)(obj + 28) + 32) & 0x200)) {
        return;
    }
    for (i = 0; i < 4; i++) {
        size = 1024;
        if (!(i & 1)) {
            size = 512;
        }
        pos.vx = *(int32_t *)((*(uint8_t ***)(*(uint8_t **)(obj + 8) + 24))[bone[i][0]] + 20);
        pos.vy = *(int32_t *)((*(uint8_t ***)(*(uint8_t **)(obj + 8) + 24))[bone[i][0]] + 24);
        pos.vz = *(int32_t *)((*(uint8_t ***)(*(uint8_t **)(obj + 8) + 24))[bone[i][0]] + 28);
        pos.vy = -pos.vy;
        ParticleNPCFireShow(*(uint16_t *)(obj + 2) | (i << 12), &pos, size);
    }
    npc = *(uint8_t **)(obj + 28);
    if (npc != 0) {
        *(uint32_t *)(npc + 32) |= 4;
        if (*(int16_t *)(obj + 2) != sfPfTaserId) {
            CASRequestAction(*(int16_t *)(obj + 2), 80);
        }
    }
}
#endif

/* 0x80059FCC: NPCSetAwarenessLevel (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). Raises an NPC's awareness level unless the player is invisible: records the sighting, fires the combat callback, releases kneeling and plays a random alert XA line when going to full alert. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void NPCSetAwarenessLevel(uint8_t *obj, int32_t level, int32_t unused, int32_t notify)
{
    extern uint8_t npcPCInvisibleFlag;
    extern void (*sfSalCallback)(int32_t id) __asm__("sf_npc_combat_callback_word");
    extern uint8_t sfSalNumActive __asm__("SfByte_80116988");
    extern int16_t gSysInfo[];
    extern void NPCRecordPlayerSighting(uint8_t *obj);
    extern int32_t npcRequestKneelRelease(uint8_t *gobj);
    extern void npcRequestKneel(uint8_t *obj);
    extern void NPCPlayRandXA(uint8_t *obj, int32_t kind);
    extern int rand(void);
    uint8_t *npc = *(uint8_t **)(obj + 28);
    uint32_t flags = *(uint32_t *)(npc + 32);

    if ((*(int16_t *)(*(uint8_t **)(obj + 24) + 8) <= 0 || !(flags & 8)) && !npcPCInvisibleFlag) {
        if (gSysInfo[0] == 5 && npc[82] == 4) {
            level = 2;
        }
        NPCRecordPlayerSighting(obj);
        if (level != npc[72]) {
            if (notify && level == 2 && sfSalCallback != 0) {
                sfSalCallback(*(int16_t *)(obj + 2));
            }
            if (level != npc[72]) {
                if (level == 2 || (flags & 1)) {
                    npc[72] = 2;
                    npcRequestKneelRelease(obj);
                    if ((sfSalNumActive >= 2 && !(rand() & 3)) || (*(uint8_t **)(obj + 28))[82] >= 3) {
                        if (*(uint32_t *)(npc + 32) & 0x100) {
                            if (npc[82] != 9) {
                                NPCPlayRandXA(obj, 4);
                            }
                        } else {
                            NPCPlayRandXA(obj, 3);
                        }
                    }
                } else {
                    npc[72] = 1;
                    npcRequestKneel(obj);
                }
            }
        }
    }
}
#endif

/* 0x80059CF4: NPCPickNextPoint (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). Chooses the next path point for an NPC: follows the first link when unaware (or for type-2 models), otherwise picks via NPCPointIQ, or randomly when the path-flag bit is set (with the retail type-6 point distance test), then records the previous point. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
int32_t NPCPickNextPoint(uint8_t *obj, uint8_t *path, int32_t cur)
{
    extern uint8_t *sfPnpInfos __asm__("gameObjectsInfo");
    extern uint8_t *sfPnpModels __asm__("gameObjectsModelInfo");
    extern int16_t SfInt16_80116A22;
    extern int32_t sfPnpPointIQ(uint8_t *obj, uint8_t *path) __asm__("NPCPointIQ");
    extern int32_t sfPnpRandom(uint8_t *path, int32_t cur, int32_t exclude) __asm__("NPCPickRandomPoint");
    uint8_t *npc = *(uint8_t **)(obj + 28);
    int32_t next = -1;
    int32_t link;
    uint32_t kind;
    int16_t id;

    if (npc[72] == 0
        || ((id = *(int16_t *)(obj + 2)) != 666
            && *(int16_t *)(sfPnpModels + *(int32_t *)(sfPnpInfos + id * 76) * 20) == 2)) {
        link = *(int8_t *)(path + cur * 12 + 8);
        kind = (*(uint16_t *)(path + link * 12 + 6) & 0xF00) >> 8;
        if (link >= 0 && kind != 1 && kind != 7) {
            next = link;
        }
    } else if (!(*(uint32_t *)(npc + 32) & 0x20000000)) {
        next = sfPnpPointIQ(obj, path);
    } else {
        if (((*(uint16_t *)(path + cur * 12 + 6) & 0xF00) >> 8) == 6
            && (int32_t)(*(uint32_t *)(*(uint8_t **)(obj + 20) + 212) & 0xFFFF3FFF) < SfInt16_80116A22 - 409) {
            *(uint32_t *)(*(uint8_t **)(obj + 28) + 32) |= 0x80000;
            npc[65] = 0;
            next = sfPnpRandom(path, cur, -1);
        } else {
            next = sfPnpRandom(path, cur, npc[68]);
        }
    }
    if (next >= 0) {
        if (npc[67] != next) {
            npc[68] = npc[67];
            npc[67] = next;
            npc[73] = 0xFF;
            return 1;
        }
        return 0;
    }
    return 0;
}
#endif


/* SF1 unit: main_a_retail part 77 of 278 */
/* NPCPutFireOnNPCHide: retail 0x80058B28, 152 bytes; prototype 0x80059F70 (SIPHON.MAP). */
void NPCPutFireOnNPCHide(int32_t index)
{
    extern SfLevelObjectRecord76 * gameObjectsInfo;
    extern void ParticleNPCFireHide(int32_t id);
    uint8_t *npc = *(uint8_t **)((uint8_t *)&gameObjectsInfo[index] + 52);
    int32_t i;
    uint8_t *state;
    for (i = 0; i < 4; i++)
        ParticleNPCFireHide((int16_t)(*(uint16_t *)(npc + 2) | (i << 12)));
    state = *(uint8_t **)(npc + 28);
    if (state != 0)
        *(uint32_t *)(state + 32) &= ~4u;
}


/* SF1 unit: main_a_retail part 199 of 278 */
/* NPCDeadContactTheLiving: retail 0x80058E58, 360 bytes; prototype 0x8005A288 (SIPHON.MAP). */
void NPCDeadContactTheLiving(uint8_t *dead)
{
    extern int32_t npcList[];
    extern int16_t getNPCIndex;
    extern void NPCSetAwarenessLevel(uint8_t *npc, int32_t level, int32_t mode, int32_t force);
#ifdef SF_PS1_MATCHING
    extern SfLevelObjectRecord76 *sfObjectsInfoWord[] __asm__("gameObjectsInfo");
#define SF_OBJECTS_INFO sfObjectsInfoWord[0]
#else
#define SF_OBJECTS_INFO gameObjectsInfo
#endif
    int32_t *pos = *(int32_t **)(dead + 12);
    int32_t id;
    int32_t i;
    uint8_t *npc;
    uint8_t *ai;
    int32_t dist;
    getNPCIndex = 0;
    {
        int32_t k;
        for (k = 0; k < 6; k++) {
            id = npcList[k];
            if (id >= 0) {
                getNPCIndex = (int16_t)(k + 1);
                break;
            }
        }
    }
    while (id >= 0) {
        npc = *(uint8_t **)((uint8_t *)&SF_OBJECTS_INFO[id] + 52);
        if (*(int16_t *)(*(uint8_t **)(npc + 24) + 8) > 0 && (ai = *(uint8_t **)(npc + 28)) != 0) {
            EGSGeometry_GetFuzzyDistancePoint2Point((uint32_t)(uintptr_t)*(int32_t **)(npc + 12), (uint32_t)(uintptr_t)pos, (uint32_t)(uintptr_t)&dist);
            if (dist < 480 && ai[72] != 2)
                NPCSetAwarenessLevel(npc, 1, 0, 1);
        }
        id = -1;
        for (i = getNPCIndex; i < 6; i++) {
            id = npcList[i];
            if (id >= 0) {
                getNPCIndex = (int16_t)(i + 1);
                break;
            }
        }
    }
#undef SF_OBJECTS_INFO
}


/* SF1 unit: counterpart_matches part 71 of 128 */
/* 0x80058FC0: npcRequestKneel (prototype and demo MAP name). Requests CAS action 10 (kneel) for an NPC that is idle, not already kneeling, not of model type 92 and allowed to move; returns 1 when requested. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
int32_t npcRequestKneel(uint8_t *gobj)
{
#ifdef SF_PS1_MATCHING
    extern uint8_t *sfKneelObjs __asm__("gameObjectsInfo");
    extern uint8_t *sfKneelModels __asm__("gameObjectsModelInfo");
#else
    extern SfLevelObjectRecord76 *gameObjectsInfo;
    extern SfLevelModelRecord20 *gameObjectsModelInfo;
#define sfKneelObjs ((uint8_t *)gameObjectsInfo)
#define sfKneelModels ((uint8_t *)gameObjectsModelInfo)
#endif
    extern uint8_t SfByte_8011691C;
    extern void CASRequestAction(int32_t id, int32_t action);
    uint8_t *state = *(uint8_t **)(gobj + 16);
    uint8_t *npc = *(uint8_t **)(gobj + 28);
    int32_t result = 0;

    if (!(*(uint32_t *)state & 0x80) && npc[83] == 0 && npc[65] == 0 && state[8] != 2 &&
        npc[71] >= 11 &&
        (*(int16_t *)(gobj + 2) == 666 ||
         *(int16_t *)(sfKneelModels + *(int32_t *)(sfKneelObjs + *(int16_t *)(gobj + 2) * 76) * 20) != 92) &&
        SfByte_8011691C == 0 && !(*(uint32_t *)(npc + 32) & 0x10000) &&
        **(int16_t **)(gobj + 20) >= 0) {
        CASRequestAction(*(int16_t *)(gobj + 2), 10);
        result = 1;
        npc[83] = 100;
        *(uint32_t *)(npc + 32) |= 0x10000;
    }
    return result;
}

/* 0x8005A17C: npcSetLevelAlert (prototype and demo MAP name). Walks npcList with the getNPCIndex cursor, makes every conscious NPC record a player sighting at awareness level 1, then raises gNPCLevelAlertFlag. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
void npcSetLevelAlert(void)
{
#ifdef SF_PS1_MATCHING
    extern uint8_t sfLvlAlertObjs[] __asm__("gameObjectsInfo");
#define SF_LVL_ALERT_OBJS (*(uint8_t **)sfLvlAlertObjs)
#else
    extern SfLevelObjectRecord76 *gameObjectsInfo;
#define SF_LVL_ALERT_OBJS ((uint8_t *)gameObjectsInfo)
#endif
    extern uint8_t gNPCLevelAlertFlag;
    extern int32_t npcList[];
    extern int16_t getNPCIndex;
    extern void NPCRecordPlayerSighting(uint8_t *gobj);
    extern void NPCSetAwarenessLevel(uint8_t *npc, int32_t level, int32_t mode, int32_t force);
    int32_t idx;
    int32_t i;
    uint8_t *gobj;
    uint8_t *npc;

    getNPCIndex = 0;
    idx = -1;
    for (i = getNPCIndex; i < 6; i++) {
        idx = npcList[i];
        if (idx >= 0) {
            getNPCIndex = i + 1;
            break;
        }
    }
    while (idx >= 0) {
        gobj = *(uint8_t **)(SF_LVL_ALERT_OBJS + idx * 76 + 52);
        npc = *(uint8_t **)(gobj + 28);
        if (npc != 0 && npc[72] == 0) {
            NPCRecordPlayerSighting(gobj);
            NPCSetAwarenessLevel(gobj, 1, 0, 1);
        }
        idx = -1;
        for (i = getNPCIndex; i < 6; i++) {
            idx = npcList[i];
            if (idx >= 0) {
                getNPCIndex = i + 1;
                break;
            }
        }
    }
    gNPCLevelAlertFlag = 1;
}

/* 0x8005C470: NPCWalkToPoint (prototype and demo MAP name). On the first step converts the current path point delta into an action and marks the NPC as walking; otherwise resumes path navigation unless it is already moving. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
void NPCWalkToPoint(uint8_t *gobj)
{
    extern uint8_t *pathInfo;
    extern int16_t pointActionMoveMode;
    extern void NPCNavigateActionPath(uint8_t *obj);
    uint8_t *npc = *(uint8_t **)(gobj + 28);
    int32_t delta[3];

    if (*(int16_t *)(npc + 48) == 32766) {
        delta[0] = *(int16_t *)(pathInfo + npc[67] * 12 + 0);
        delta[1] = *(int16_t *)(pathInfo + npc[67] * 12 + 2);
        delta[2] = *(int16_t *)(pathInfo + npc[67] * 12 + 4);
        NPCPathDeltaToAction((uint32_t)(uintptr_t)pathInfo, (uint32_t)(uintptr_t)gobj,
                             (uint32_t)(uintptr_t)delta, (uint32_t)(uintptr_t)npc);
        *(int16_t *)(npc + 48) = 32767;
        {
            uint32_t flags = *(uint32_t *)(npc + 32);
            pointActionMoveMode = 5;
            *(uint32_t *)(npc + 32) = flags | 0x1000;
        }
    } else if (!(*(uint32_t *)(npc + 32) & 0x1000)) {
        npc[70] = 6;
        NPCNavigateActionPath(gobj);
    }
}


/* SF1 unit: demo_map_matches part 29 of 270 */
/* 0x80059108: npcRequestKneelRelease (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). Lets a kneeling NPC stand up: picks the stand-up CAS action from its current kneel state and clears the kneel flags. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
int32_t npcRequestKneelRelease(uint8_t *obj)
{
    typedef struct { int32_t definition; uint8_t pad4[72]; } SfKneelObjInfo;
    typedef struct { int16_t class_00; uint8_t pad2[18]; } SfKneelModelInfo;
    extern SfKneelObjInfo *sfKneelObjInfo __asm__("gameObjectsInfo");
    extern SfKneelModelInfo *sfKneelModelInfo __asm__("gameObjectsModelInfo");
    extern void CASRequestAction(int32_t id, int32_t action);
    uint8_t *npc = *(uint8_t **)(obj + 28);
    int32_t ok = 0;
    int32_t id;

    if ((*(uint8_t **)(obj + 16))[8] == 2 && npc[83] == 0 && npc[65] == 0) {
        id = *(int16_t *)(obj + 2);
        if ((id == 666 || sfKneelModelInfo[sfKneelObjInfo[id].definition].class_00 != 92)
            && (*(uint32_t *)(npc + 32) & 0x10000) == 0) {
            CASRequestAction(id, 11);
            ok = 1;
            npc[83] = 100;
            *(uint32_t *)(npc + 32) |= 0x10000;
        }
    }
    return ok;
}
#endif


/* SF1 unit: demo_map_matches part 217 of 270 */
/* Retail 0x800591FC, 652 bytes. npcGrenadeLanded (prototype SIPHON.MAP
 * at 0x8005A5DC, npc.c). Scans the active NPC slots after a grenade lands,
 * updates response flags and releases kneeling NPCs within the retail range.
 * Retail additionally remembers a close NPC and selects its warning voice
 * from the number of nearby NPCs, the voice class and random selection.
 * Preserve the observed last-iterated object's id parity for voice class 0,
 * even when it differs from the retained close object. The special voice-2
 * case uses the original retail constant. The first scan has its own local
 * index, following the prototype's inlined NPCGetFirstID helper.
 * The MAP also names npcGrenadeLandedCheck, npcAlertByScream and mGrenadeGobj.
 * Local record fields are authored minimum access views; state45's meaning
 * and full allocation extents remain unknown. No independent Data credit.
 * Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27,
 * used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void npcGrenadeLanded(int32_t which)
{
    typedef struct SfGrenadeNpc { uint8_t pad00[32]; uint32_t flags; uint8_t pad24[33]; uint8_t state45; uint8_t pad46[2]; uint8_t awareness; uint8_t pad49[9]; uint8_t voice; } SfGrenadeNpc;
    typedef struct SfGrenadeHealth { uint8_t pad00[8]; int16_t health; } SfGrenadeHealth;
    typedef struct SfGrenadeObject { uint16_t flags, id; uint8_t pad04[8]; void *move; uint8_t pad10[8]; SfGrenadeHealth *health; SfGrenadeNpc *npc; } SfGrenadeObject;
    typedef struct SfGrenadeInfo { uint8_t pad00[52]; SfGrenadeObject *object; uint8_t pad38[20]; } SfGrenadeInfo;
    extern uint8_t npcGrenadeLandedCheck, npcAlertByScream;
    extern SfGrenadeObject *mGrenadeGobj[];
    extern SfGrenadeInfo *sfGrenadeInfo __asm__("gameObjectsInfo");
    extern int32_t npcList[];
    extern int16_t getNPCIndex;
    extern void sfGrenadeDistance(void *, void *, int32_t *) __asm__("EGSGeometry_GetFuzzyDistancePoint2Point");
    extern int32_t sfGrenadeRelease(SfGrenadeObject *) __asm__("npcRequestKneelRelease");
    extern void sfGrenadeVoice(int32_t voice, SfGrenadeObject *object, int32_t force) __asm__("SysPlayXA");
    extern int32_t rand(void);
    SfGrenadeObject *close_object;
    int32_t safe;
    SfGrenadeObject *object;
    int32_t id, i;
    void *grenade;
    int32_t distance;
    SfGrenadeNpc *npc;
    int32_t voice;

    if (!(npcGrenadeLandedCheck & (which + 1))) {
        safe = 1;
        object = 0;
        close_object = 0;
        grenade = mGrenadeGobj[which]->move;
        getNPCIndex = 0;
        {
            int32_t first;
            for (first = 0; first < 6; first++) {
                id = npcList[first];
                if (id >= 0) {
                    getNPCIndex = first + 1;
                    break;
                }
            }
        }
        while (id >= 0) {
            object = sfGrenadeInfo[id].object;
            if (object->health->health > 0 && object->npc->awareness != 0) {
                sfGrenadeDistance(object->move, grenade, &distance);
                if (distance < 2560) {
                    npc = object->npc;
                    npc->state45 = 0;
                    npc->flags = (npc->flags | 0x200000) & ~0x40000;
                    sfGrenadeRelease(object);
                    if (distance < 640) {
                        safe--;
                        close_object = object;
                    }
                }
            }
            id = -1;
            for (i = getNPCIndex; i < 6; i++) {
                id = npcList[i];
                if (id >= 0) {
                    getNPCIndex = i + 1;
                    break;
                }
            }
        }
        npcAlertByScream = 0;
        npcGrenadeLandedCheck |= which + 1;
        if (which == 0 && close_object != 0 && !(rand() & 1)) {
            voice = -1;
            if (close_object->npc->voice == 0)
                voice = object->id & 1;
            else if (close_object->npc->voice == 1)
                voice = 2;
            if (voice >= 0) {
                if (safe < 0) {
                    switch (voice) {
                    case 2:
                        sfGrenadeVoice(433, close_object, 0);
                        break;
                    default:
                        sfGrenadeVoice(voice + 445, close_object, 0);
                        break;
                    }
                } else if (safe == 0)
                    sfGrenadeVoice((rand() & 1) ? voice + 386 : voice + 449, close_object, 0);
            }
        }
    }
}
#endif


/* SF1 unit: main_a_retail part 277 of 278 */
/* NPCPickRandomPoint: retail 0x80059488, 236 bytes. Name from SF2 SYPHON.MAP at 0x800791A0. */
int32_t NPCPickRandomPoint(uint8_t *points, int32_t current, int32_t previous)
{
    struct point {
        int16_t position[3];
        uint16_t flags;
        int8_t links[3];
        uint8_t pad;
    };
    extern int rand(void);
    int result = current;
    int start = rand() & 3;
    int i;
    for (i = 0; i < 3; i++) {
        int k = start + i;
        int next;
        int type;
        if (k >= 3)
            k -= 3;
        next = *(k + ((struct point *)points)[current].links);
#ifdef SF_HOST_TEST
        /* The PS1 reads the candidate flags before checking a negative link. */
        if (next < 0)
            continue;
#endif
        type = (((struct point *)points)[next].flags & 0xf00) >> 8;
        if (next >= 0 && next != current && next != previous && type != 1 && type != 7) {
            result = next;
            break;
        }
    }
    return result;
}


/* SF1 unit: counterpart_matches part 122 of 128 */
/* 0x80059574: NPCPointIQ (prototype MAP name). Picks the NPC's next path point by
   ranking each linked point, and its own links, against the goal range. Grenade and
   scream alerts override the goal. */
int32_t NPCPointIQ(uint8_t *obj, uint8_t *path)
{
    typedef struct SfNpqPoint { int16_t x, y, z; uint16_t flags; int8_t links[3]; uint8_t pad; } SfNpqPoint;
    typedef struct SfNpqNpc {
        uint8_t pad0[16];
        SfGteVector goal;
        uint32_t flags;
        uint8_t pad24[31];
        uint8_t cur;
        uint8_t next;
        uint8_t pad45[2];
        uint8_t name;
        uint8_t awareness;
        uint8_t pad49;
        uint8_t alert;
    } SfNpqNpc;
    typedef struct SfNpqTarget { int16_t id; int16_t pad; uint32_t flags; } SfNpqTarget;
    typedef struct SfNpqObject { uint8_t pad[52]; uint8_t *runtime; uint8_t pad2[20]; } SfNpqObject;
    extern uint8_t SfByte_8011691C;
    extern uint8_t SfByte_80116961;
    extern uint8_t *SfNpcGrenadeGobjs[];
    extern uint16_t gSysInfo[];
#define SF_NPQ_PATH ((SfNpqPoint *)path)
#ifdef SF_PS1_MATCHING
    extern SfGteVector sfNpqMid __asm__("SfNpcIqMidGoal");
    extern SfGteVector sfNpqPc __asm__("pcPos");
    extern SfGteVector sfNpqOrigin __asm__("SfNpcViewOrigin");
    extern SfGteVector sfNpqGrenade __asm__("grenadePos");
    extern SfNpqObject *sfNpqObjects[] __asm__("gameObjectsInfo");
    extern int32_t sfNpqPlayer[] __asm__("gPlayerOffset");
#define SF_NPQ_MID sfNpqMid
#define SF_NPQ_PC sfNpqPc
#define SF_NPQ_ORIGIN sfNpqOrigin
#define SF_NPQ_GRENADE sfNpqGrenade
#define SF_NPQ_OBJECTS sfNpqObjects[0]
#define SF_NPQ_PLAYER sfNpqPlayer[0]
#else
    extern int32_t SfNpcIqMidGoal[4];
    extern int32_t pcPos[4];
    extern int32_t grenadePos[4];
    extern int32_t *sf_host_npc_view_origin(void);
    extern SfLevelObjectRecord76 *gameObjectsInfo;
    extern int32_t gPlayerOffset;
#define SF_NPQ_MID (*(SfGteVector *)(void *)SfNpcIqMidGoal)
#define SF_NPQ_PC (*(SfGteVector *)(void *)pcPos)
#define SF_NPQ_ORIGIN (*(SfGteVector *)(void *)sf_host_npc_view_origin())
#define SF_NPQ_GRENADE (*(SfGteVector *)(void *)grenadePos)
#define SF_NPQ_OBJECTS ((SfNpqObject *)(void *)gameObjectsInfo)
#define SF_NPQ_PLAYER gPlayerOffset
#endif
    extern int32_t EGSGeometry_GetFuzzyDistancePoint2Point(uint32_t a1, uint32_t a2, uint32_t a3);
    extern void DamageGOBJ(int32_t attacker, int32_t damage, int32_t id, int32_t kind, int32_t type);
    extern void NPCSetAwarenessLevel(uint8_t *npc, int32_t level, int32_t mode, int32_t force);
    extern int32_t NPCPickRandomPoint(uint8_t *points, int32_t current, int32_t previous);
    SfGteVector pt;
    int32_t dist;
    int32_t best;
    int32_t d2;
    SfNpqNpc *npc = *(SfNpqNpc **)(obj + 28);
    SfGteVector *goal = &npc->goal;
    int32_t range = 0;
    int32_t skip = -1;
    int32_t next;
    int32_t cur;
    uint32_t kind;
    int32_t i;
    int32_t j;
    int32_t link;
    int32_t link2;
    uint8_t name;

    if (SfByte_8011691C) {
        if (SfByte_8011691C & 1) {
            EGSGeometry_GetFuzzyDistancePoint2Point((uint32_t)(uintptr_t)*(SfGteVector **)(SfNpcGrenadeGobjs[0] + 12),
                                                    (uint32_t)(uintptr_t)&SF_NPQ_ORIGIN, (uint32_t)(uintptr_t)&dist);
            if (dist < 2560) {
                goal = *(SfGteVector **)(SfNpcGrenadeGobjs[0] + 12);
                range = 1920;
            }
        } else if (SfByte_8011691C & 2) {
            EGSGeometry_GetFuzzyDistancePoint2Point((uint32_t)(uintptr_t)*(SfGteVector **)(SfNpcGrenadeGobjs[1] + 12),
                                                    (uint32_t)(uintptr_t)&SF_NPQ_ORIGIN, (uint32_t)(uintptr_t)&dist);
            if (dist < 1280) {
                goal = *(SfGteVector **)(SfNpcGrenadeGobjs[1] + 12);
                range = 960;
            }
        }
    } else if (SfByte_80116961) {
        EGSGeometry_GetFuzzyDistancePoint2Point((uint32_t)(uintptr_t)&SF_NPQ_GRENADE, (uint32_t)(uintptr_t)&SF_NPQ_ORIGIN,
                                                (uint32_t)(uintptr_t)&dist);
        if (dist < 960) {
            range = 32000;
            goal = &SF_NPQ_GRENADE;
        }
    }
    if (range == 0) {
        name = npc->name;
        if (name < 10) {
            range = 32000;
        } else if (npc->flags & 1) {
            if ((int16_t)gSysInfo[0] == 13) {
                return SF_NPQ_PATH[npc->cur].links[0];
            }
            if ((*(SfNpqTarget **)(obj + 20))->id >= 0) {
                goal = *(SfGteVector **)(SF_NPQ_OBJECTS[(*(SfNpqTarget **)(obj + 20))->id].runtime + 12);
                range = 32;
            } else {
                range = 32000;
            }
        } else {
            range = 32;
            if (npc->awareness != 1
                && *(int16_t *)(*(uint8_t **)(SF_NPQ_OBJECTS[SF_NPQ_PLAYER].runtime + 24) + 8) > 0) {
                range = (100 - name) << 5;
            }
        }
    } else {
        SF_NPQ_MID.vx = (goal->vx + SF_NPQ_PC.vx) >> 1;
        SF_NPQ_MID.vy = goal->vy;
        SF_NPQ_MID.vz = (goal->vz + SF_NPQ_PC.vz) >> 1;
        goal = &SF_NPQ_MID;
    }
    next = npc->cur;
    pt.vx = SF_NPQ_PATH[next].x;
    pt.vy = SF_NPQ_PATH[next].y;
    pt.vz = SF_NPQ_PATH[next].z;
    EGSGeometry_GetFuzzyDistancePoint2Point((uint32_t)(uintptr_t)&pt, (uint32_t)(uintptr_t)goal, (uint32_t)(uintptr_t)&best);
    best = abs(best - range);
    cur = next;
    if (((SF_NPQ_PATH[next].flags & 0xF00) >> 8) == 7) {
        skip = 7;
    }
    for (i = 0; i < 3; i++) {
        link = *(SF_NPQ_PATH[cur].links + i);
        kind = (SF_NPQ_PATH[link].flags & 0xF00) >> 8;
        if (link >= 0 && link != cur && kind != 1 && kind != (uint32_t)skip) {
            pt.vx = SF_NPQ_PATH[link].x;
            pt.vy = SF_NPQ_PATH[link].y;
            pt.vz = SF_NPQ_PATH[link].z;
            EGSGeometry_GetFuzzyDistancePoint2Point((uint32_t)(uintptr_t)&pt, (uint32_t)(uintptr_t)goal, (uint32_t)(uintptr_t)&dist);
            dist = abs(dist - range);
            for (j = 0; j < 3; j++) {
                link2 = *(SF_NPQ_PATH[link].links + j);
                if (link2 >= 0 && link2 != cur && link2 != link && link2 != 1 && link2 != skip) {
                    pt.vx = SF_NPQ_PATH[link2].x;
                    pt.vy = SF_NPQ_PATH[link2].y;
                    pt.vz = SF_NPQ_PATH[link2].z;
                    EGSGeometry_GetFuzzyDistancePoint2Point((uint32_t)(uintptr_t)&pt, (uint32_t)(uintptr_t)goal, (uint32_t)(uintptr_t)&d2);
                    d2 = abs(d2 - range);
                    if (d2 < dist) {
                        dist = d2;
                    }
                }
            }
            if (dist < best) {
                next = link;
                best = dist;
                npc->flags &= ~0x4000;
            }
        }
    }
    if (next == cur || next == npc->next) {
        if (npc->flags & 2) {
            DamageGOBJ(-1, -1, *(int16_t *)(obj + 2), 0x7FFF, 77);
            return next;
        }
        if (npc->awareness == 1
            || ((npc->flags & 1) && (*(SfNpqTarget **)(obj + 20))->id >= 0 && !((*(SfNpqTarget **)(obj + 20))->flags & 2)
                && npc->alert >= 41 && ((int16_t)gSysInfo[0] == 0 || (int16_t)gSysInfo[0] == 3))) {
            next = NPCPickRandomPoint(path, cur, -1);
            if (npc->awareness != 1) {
                npc->alert = 0;
            }
            NPCSetAwarenessLevel(obj, 2, 1, 0);
            npc->flags |= 0x4000;
        } else if (npc->awareness == 2 && range <= 960 && !((*(SfNpqTarget **)(obj + 20))->flags & 2)) {
            SfGteVector away;
            SfGteVector to;

            away.vx = goal->vx - SF_NPQ_ORIGIN.vx;
            away.vy = goal->vy - SF_NPQ_ORIGIN.vy;
            away.vz = goal->vz - SF_NPQ_ORIGIN.vz;
            for (i = 0; i < 3; i++) {
                link = *(SF_NPQ_PATH[cur].links + i);
                kind = (SF_NPQ_PATH[link].flags & 0xF00) >> 8;
                if (link >= 0 && link != cur && kind != 1 && kind != (uint32_t)skip) {
                    pt.vx = SF_NPQ_PATH[link].x;
                    pt.vy = SF_NPQ_PATH[link].y;
                    pt.vz = SF_NPQ_PATH[link].z;
                    to.vx = goal->vx - pt.vx;
                    to.vy = goal->vy - pt.vy;
                    to.vz = goal->vz - pt.vz;
                    if (to.vx * away.vx + to.vz * away.vz < 0) {
                        next = link;
                        npc->flags |= 0x4000;
                        break;
                    }
                }
            }
        }
    }
    return next;
#undef SF_NPQ_PATH
#undef SF_NPQ_MID
#undef SF_NPQ_PC
#undef SF_NPQ_ORIGIN
#undef SF_NPQ_GRENADE
#undef SF_NPQ_OBJECTS
#undef SF_NPQ_PLAYER
}


/* SF1 unit: main_a_retail part 56 of 278 */
/* NPCRethinkNextPoint: retail 0x80059EC0, 140 bytes; prototype 0x8005B1E8 (SIPHON.MAP). */
void NPCRethinkNextPoint(uint8_t * npc)
{
    extern int32_t NPCPointIQ(void *npc);
    uint8_t *state = *(uint8_t **)(npc + 28);
    uint32_t flags = *(uint32_t *)(state + 32);
    if (flags & 0x408)
        return;
    if (!(flags & 0x800)) {
        int32_t point = NPCPointIQ(npc);
        uint8_t current = state[68];
        if (point == current) {
            uint8_t previous = state[67];
            state[73] = 255;
            state[67] = current;
            state[68] = previous;
            ((int32_t *)state)[0] = -((int32_t *)state)[0];
            ((int32_t *)state)[2] = -((int32_t *)state)[2];
        }
    } else {
        state[69] = 0;
    }
}


/* SF1 unit: main_a_retail part 157 of 278 */
/* NPCRecordPlayerSighting: retail 0x80059F4C, 128 bytes; prototype 0x8005B274 (SIPHON.MAP). */
void NPCRecordPlayerSighting(uint8_t *gobj)
{
    typedef struct { int32_t w[4]; } SfPosition16;
    extern int32_t pcPos[4];
    uint8_t *npc = *(uint8_t **)(gobj + 28);
    if (*(int16_t *)(*(uint8_t **)(gobj + 24) + 8) <= 0)
        return;
    if (npc[72] == 1 && (*(uint32_t *)(*(uint8_t **)(gobj + 20) + 4) & 2) == 0)
        return;
    *(SfPosition16 *)(npc + 16) = *(SfPosition16 *)pcPos;
    *(int16_t *)(npc + 52) = 100;
}


/* SF1 unit: counterpart_matches part 53 of 128 */
/* 0x8005F834: NPCCheckGenerators (prototype and demo MAP name). Walks the player
   sector and its neighbours, alternating direction each spawn, and
   fires the first eligible generator. */
int32_t NPCCheckGenerators(void)
{
    typedef struct SfGenBits {
        uint16_t count : 11;
        uint16_t pad : 3;
        uint16_t enabled : 1;
        uint16_t perm : 1;
    } SfGenBits;
    typedef struct SfGenLevel { uint8_t pad_00[144]; uint8_t adj[1][15]; } SfGenLevel;
    typedef struct SfGenActivation { int32_t count; uint8_t *gens; } SfGenActivation;
#ifdef SF_PS1_MATCHING
    extern uint32_t sfGenExeTick[] __asm__("gExeTick");
    extern int32_t sfGenSectorCount[] __asm__("gTerrSectorCount");
    extern int16_t sfGenGabeSector[] __asm__("gGabeSector");
    extern uint8_t *sfGenTerrSector[] __asm__("gTerrSector");
    extern uint8_t *sfGenLevData[] __asm__("gLevData");
    extern SfGenActivation *sfGenActivation[] __asm__("generatorActivationList");
    extern uint8_t *sfGenInfo[] __asm__("generatorInfo");
    extern uint8_t sfGenAlertFlag[] __asm__("gNPCLevelAlertFlag");
#define SF_GEN_TICK sfGenExeTick[0]
#define SF_GEN_SECTOR_COUNT sfGenSectorCount[0]
#define SF_GEN_GABE sfGenGabeSector[0]
#define SF_GEN_TERR sfGenTerrSector[0]
#define SF_GEN_LEVDATA sfGenLevData[0]
#define SF_GEN_ACTIVATION sfGenActivation[0]
#define SF_GEN_INFO sfGenInfo[0]
#define SF_GEN_ALERT sfGenAlertFlag[0]
#else
    extern uint32_t gExeTick;
    extern int32_t gTerrSectorCount;
    extern int16_t gGabeSector;
    extern uint8_t *gTerrSector;
    extern uint8_t *gLevData;
    extern uint8_t *generatorActivationList;
    extern uint8_t gNPCLevelAlertFlag;
#define SF_GEN_TICK gExeTick
#define SF_GEN_SECTOR_COUNT gTerrSectorCount
#define SF_GEN_GABE gGabeSector
#define SF_GEN_TERR gTerrSector
#define SF_GEN_LEVDATA gLevData
#define SF_GEN_ACTIVATION ((SfGenActivation *)(void *)generatorActivationList)
#define SF_GEN_INFO ((uint8_t *)(uintptr_t)generatorInfo[0])
#define SF_GEN_ALERT gNPCLevelAlertFlag
#endif
#define SF_GEN_GET_SECTOR(id) ((id) < SF_GEN_SECTOR_COUNT && (id) >= 0 ? SF_GEN_TERR + (id) * 60 : 0)
    extern int16_t SfNpcGenLastId;
    extern uint32_t SfNpcGenLastTick;
    extern uint8_t direction;
    extern uint8_t NPCLevelAlertGenDelay;
    extern int32_t NPCGenerate(int32_t generator);
    int32_t tried;
    int32_t n;
    uint8_t *adj;
    int32_t i;
    int32_t end;
    int32_t step;
    uint8_t *sector;
    uint8_t *terr;
    int32_t cnt;
    int32_t sectorId;
    SfGenActivation *act;
    int32_t j;
    int32_t g;
    int32_t bit;
    SfGenBits *gen;
    uint16_t w;

    if (SfNpcGenLastId >= 0 && SF_GEN_TICK - SfNpcGenLastTick < 21)
        return 0;
    tried = 0;
    i = 0;
    adj = ((SfGenLevel *)SF_GEN_LEVDATA)->adj[SF_GEN_GABE];
    cnt = SF_GEN_SECTOR_COUNT;
    terr = SF_GEN_TERR;
    for (;;) {
        int32_t id = adj[i];
        if (id >= cnt || id < 0 || (uintptr_t)(terr + id * 60) == 0)
            break;
        i++;
    }
    if (!(direction & 1)) {
        n = -1;
        end = i;
        step = 1;
    } else {
        n = i - 1;
        end = -2;
        step = -1;
    }
    for (i = n; i != end; i += step) {
        if (i == -1) {
            sector = SF_GEN_GET_SECTOR(SF_GEN_GABE);
            sectorId = SF_GEN_GABE;
        } else {
            int32_t s = adj[i];
            sector = SF_GEN_GET_SECTOR(s);
            sectorId = adj[i];
        }
        if (sector == 0)
            break;
        act = &SF_GEN_ACTIVATION[sectorId];
        for (j = 0; j < act->count; j++) {
            if (!(direction & 1))
                g = act->gens[j];
            else
                g = act->gens[act->count - j - 1];
            bit = 1 << (g & 0x1F);
            if (!(tried & bit)) {
                gen = (SfGenBits *)(SF_GEN_INFO + g * 16);
                tried |= bit;
                if (gen->perm) {
                    if (gen->enabled && NPCGenerate(g)) {
                                                w = (*(uint16_t *)gen & 0xF800) | (((*(uint16_t *)gen & 0x7FF) - 1) & 0x7FF);
                        *(uint16_t *)gen = w;
                        if ((w & 0x7FF) == 0) {
                            if (!(w & 0x8000))
                                *(uint16_t *)gen = w & 0xBFFF;
                            else
                                NPCDisableGenerator(g);
                        }
                        direction++;
                        return 1;
                    }
                } else if (SF_GEN_ALERT && gen->count && !NPCLevelAlertGenDelay && NPCGenerate(g)) {
                                        w = (*(uint16_t *)gen & 0xF800) | (((*(uint16_t *)gen & 0x7FF) - 1) & 0x7FF);
                    *(uint16_t *)gen = w;
                    if ((w & 0x7FF) == 0) {
                        if (!(w & 0x8000))
                            *(uint16_t *)gen = w & 0xBFFF;
                        else
                            NPCDisableGenerator(g);
                    }
                    direction++;
                    return 1;
                }
            }
        }
    }
    return 0;
}

/* 0x8005A2B0: NPCViewConeCheck (prototype and demo MAP name). Chooses the NPC view
   cone and range from its awareness state, then checks whether the
   player is visible from the NPC eye position. */
int32_t NPCViewConeCheck(uint8_t *obj)
{
    typedef struct SfVccTarget { int16_t id; int16_t pad02; uint32_t flags; } SfVccTarget;
    typedef struct SfVccNpc {
        uint8_t pad_00[16];
        int32_t seen_x, seen_y, seen_z;
        uint8_t pad_1c[4];
        uint32_t flags;
        uint8_t pad_24[8];
        int16_t dist;
        uint8_t pad_2e[26];
        uint8_t awareness;
    } SfVccNpc;
    typedef struct SfVccInfo { uint8_t pad_00[52]; uint8_t *runtime; uint8_t pad_38[20]; } SfVccInfo;
    typedef struct SfVccAnim { uint8_t pad_00[12]; int16_t *frame; uint8_t pad_10[8]; int16_t **frames; } SfVccAnim;
#ifdef SF_PS1_MATCHING
    extern int32_t sfVccPlayer[] __asm__("gPlayerOffset");
    extern uint8_t *sfVccInfo[] __asm__("gameObjectsInfo");
    extern int16_t sfVccLevel[] __asm__("gSysInfo");
    extern int32_t sfVccFlashlight[] __asm__("gPlayerFlashlight");
    extern SfGteVector sfVccEye[] __asm__("pcPos");
#define SF_VCC_PLAYER sfVccPlayer[0]
#define SF_VCC_INFO sfVccInfo[0]
#define SF_VCC_LEVEL sfVccLevel[0]
#define SF_VCC_FLASHLIGHT sfVccFlashlight[0]
#define SF_VCC_EYE sfVccEye
#else
    extern int32_t gPlayerOffset;
    extern SfLevelObjectRecord76 *gameObjectsInfo;
    extern uint16_t gSysInfo[];
    extern int32_t gPlayerFlashlight;
    extern int32_t pcPos[4];
#define SF_VCC_PLAYER gPlayerOffset
#define SF_VCC_INFO ((uint8_t *)(void *)gameObjectsInfo)
#define SF_VCC_LEVEL ((int16_t)gSysInfo[0])
#define SF_VCC_FLASHLIGHT gPlayerFlashlight
#define SF_VCC_EYE ((SfGteVector *)(void *)pcPos)
#endif
    extern int32_t npcVisibilityDistance;
    extern SfGteVector SfNpcViewOrigin;
    extern void TargetAcquire(uint8_t *gobj, int32_t mode);
    extern int32_t TargetViewConeCheck(int32_t id, SfFixVector3 *origin, SfFixVector3 *dir, int32_t range, int32_t cone, SfFixVector3 *eye);
    extern void NPCRecordPlayerSighting(uint8_t *gobj);
    int32_t seen = 0;
    SfGteVector *eye = SF_VCC_EYE;
    SfVccNpc *npc = *(SfVccNpc **)(obj + 28);
    SfVccTarget *target;
    SfGteVector dir;
    SfGteVector tpos;
    int32_t dist;
    int32_t range;
    int32_t cone;
    int32_t tid;
    int32_t near;

    TargetAcquire(obj, 0);
    dist = npc->dist;
    if ((dist < npcVisibilityDistance - 160 || ((npc->flags & 1) && (*(SfVccTarget **)(obj + 20))->id != SF_VCC_PLAYER))
        && ((target = *(SfVccTarget **)(obj + 20))->id != SF_VCC_PLAYER || !SF_VCC_FLASHLIGHT || dist >= 2560
            || (seen = 1, !(target->flags & 2)))) {
        if (npc->awareness == 0) {
            cone = 682;
            if (SF_VCC_LEVEL != 18) {
                near = (((npcVisibilityDistance - 160) * 6) >> 4) + 160;
                range = npcVisibilityDistance - near;
            } else {
                range = 1184;
            }
        } else {
            cone = 1934;
            range = npcVisibilityDistance - 160;
        }
        if (npc->awareness == 2) {
            tid = (*(SfVccTarget **)(obj + 20))->id;
            if (tid == SF_VCC_PLAYER) {
                dir.vx = npc->seen_x - SfNpcViewOrigin.vx;
                dir.vy = npc->seen_y - SfNpcViewOrigin.vy;
                dir.vz = npc->seen_z - SfNpcViewOrigin.vz;
            } else if (tid >= 0) {
                dir.vx = (*(SfGteVector **)(((SfVccInfo *)SF_VCC_INFO)[tid].runtime + 12))->vx - SfNpcViewOrigin.vx;
                dir.vy = (*(SfGteVector **)(((SfVccInfo *)SF_VCC_INFO)[tid].runtime + 12))->vy - SfNpcViewOrigin.vy;
                dir.vz = (*(SfGteVector **)(((SfVccInfo *)SF_VCC_INFO)[tid].runtime + 12))->vz - SfNpcViewOrigin.vz;
                tpos = **(SfGteVector **)(((SfVccInfo *)SF_VCC_INFO)[tid].runtime + 12);
                eye = &tpos;
            } else {
                dir.vx = (*(*(SfVccAnim **)(obj + 8))->frames)[2];
                dir.vy = (*(*(SfVccAnim **)(obj + 8))->frames)[5];
                dir.vz = (*(*(SfVccAnim **)(obj + 8))->frames)[8];
                dir.vy = -dir.vy;
                dir.vx = -dir.vx;
                dir.vz = -dir.vz;
            }
        } else {
            dir.vx = (*(SfVccAnim **)(obj + 8))->frame[2];
            dir.vy = (*(SfVccAnim **)(obj + 8))->frame[5];
            dir.vz = (*(SfVccAnim **)(obj + 8))->frame[8];
            dir.vy = 0;
        }
        GTEMath_VectorNormal((uint32_t)(uintptr_t)&dir, (uint32_t)(uintptr_t)&dir);
        seen = TargetViewConeCheck(*(int16_t *)(obj + 2), (SfFixVector3 *)&SfNpcViewOrigin, (SfFixVector3 *)&dir, range, cone, (SfFixVector3 *)eye);
    }
    if (seen) {
        if ((*(SfVccTarget **)(obj + 20))->flags & 2)
            NPCRecordPlayerSighting(obj);
        else
            seen = 0;
    }
    return seen;
}


/* SF1 unit: claude_main_r3 part 2 of 35 */
/* 0x8005A67C: NPCSetDebugNoDamage (inventory boundary unidentified_code_8005A67C). Sets SfNpcDebugNoDamageFlag. Match-main round 3, reconstructed from the US retail executable. */
void NPCSetDebugNoDamage(int32_t value)
{
    extern int32_t SfNpcDebugNoDamageFlag;

    SfNpcDebugNoDamageFlag = value;
}


/* SF1 unit: main_a_retail part 5 of 278 */
/* NPCDebugGetNoDamageFlag: retail 0x8005A688, 12 bytes; prototype 0x8005B914 (SIPHON.MAP). */
int32_t NPCDebugGetNoDamageFlag(void)
{
    extern int32_t SfNpcDebugNoDamageFlag;
    return SfNpcDebugNoDamageFlag == 0;
}


/* SF1 unit: demo_map_matches part 60 of 270 */
/* 0x8005A694: NPCGetMoveMode (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). Chooses an NPC's movement mode (5 run, 6 walk, 7 stand/kneel) from its flags, awareness, target range and the level-13 retreat logic, requesting kneel or kneel-release as needed, and stores it in the NPC record. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
uint8_t NPCGetMoveMode(void *obj_view)
{
    typedef struct SfGmTarget { int16_t targetId; int16_t pad2[105]; int32_t threat; } SfGmTarget;
    typedef struct SfGmNpc { int32_t dirX; int32_t dirY; int32_t dirZ; int32_t dirW; uint8_t pad16[16]; uint32_t flags; uint8_t pad36[8]; int16_t range; uint8_t pad46[24]; uint8_t moveMode; uint8_t nameMsgId; uint8_t awareness; } SfGmNpc;
    typedef struct SfGmCas { uint8_t pad0[8]; uint8_t active; } SfGmCas;
    typedef struct SfGmGobj { int16_t h0; int16_t id; int32_t w4; int32_t w8; void *pos; SfGmCas *cas; SfGmTarget *target; int32_t w24; SfGmNpc *npc; } SfGmGobj;
    typedef struct SfGmVec { int32_t x; int32_t y; int32_t z; } SfGmVec;
    extern uint8_t *sfGmInfos __asm__("gameObjectsInfo");
    extern SfGmGobj *sfGmPlayer __asm__("gObjPlayer");
    extern int16_t sfGmLevel __asm__("gSysInfo");
    extern SfGmVec sfGmView __asm__("SfNpcViewOrigin");
    extern SfGmVec sfGmPc __asm__("pcPos");
    extern SfGmVec D_8011CEB8;
    extern int32_t D_80115FF8;
    extern uint8_t SfByte_801167C8;
    extern uint8_t SfByte_8011691C;
    extern int32_t sfGmFuzzy(void *a, void *b, int32_t *dist) __asm__("EGSGeometry_GetFuzzyDistancePoint2Point");
    extern int32_t sfGmNormal(void *in, void *out) __asm__("GTEMath_VectorNormal");
    extern int32_t npcRequestKneelRelease(uint8_t *obj);
    extern void SysPlayXA(int32_t xa, void *obj, int32_t arg);
    extern void CASRequestAction(int32_t id, int32_t action);
    extern int rand(void);
    auto inline void sfGmFlatNorm(SfGmVec *out, SfGmVec *a, SfGmVec *b);
    auto inline void sfGmFlatNorm(SfGmVec *out, SfGmVec *a, SfGmVec *b)
    {
        out->x = a->x - b->x;
        out->y = a->y - b->y;
        out->z = a->z - b->z;
        out->y = 0;
        sfGmNormal(out, out);
    }
#define obj ((SfGmGobj *)obj_view)
#define SF_GM_REC(i) (sfGmInfos + (i) * 76)
#define SF_GM_NEUTRAL(r) ((r)[36] == 0 && (*(uint32_t *)((r) + 36) & 0x3000) != 0x1000 && (*(uint32_t *)((r) + 36) & 0x3000) != 0x2000)
    SfGmNpc *npc = obj->npc;
    uint8_t mode;
    int32_t dist;
    int32_t r;
    int32_t flags;

    flags = npc->flags;
    if ((flags & 0x4000) && obj->target->targetId >= 0) {
        mode = 6;
    } else if ((flags & 3) || ((flags & 0x8000000) && npc->awareness != 0) || (flags & 8)) {
        mode = 7;
        if (sfGmLevel != 13) {
            goto done;
        }
        dist = 3200;
        if (obj->target->targetId >= 0) {
            sfGmFuzzy(&sfGmView, (*(SfGmGobj **)(SF_GM_REC(obj->target->targetId) + 52))->pos, &dist);
        }
        if (SF_GM_NEUTRAL(SF_GM_REC(obj->id))
            && (dist < 480 || (sfGmPlayer->target->threat & ~0xC000) >= 2744)) {
            if (obj->target->targetId < 0) {
                goto retreat;
            }
            D_80115FF8 = 1;
            mode = 5;
            if (SfByte_801167C8 == 0) {
                r = rand();
                if ((r & 0xF) < 13) {
                    SysPlayXA((r & 1) | 0x120, obj, 0);
                }
                SfByte_801167C8 = 1;
            }
        } else if (obj->target->targetId < 0 || dist > 1600) {
        retreat:
            sfGmFlatNorm(&D_8011CEB8, &sfGmView, &sfGmPc);

            if (D_8011CEB8.x * npc->dirX + D_8011CEB8.z * npc->dirZ < 0 || npc->range < 320) {
                D_80115FF8 = -1;
                mode = 7;
            } else {
                goto range;
            }
        } else {
        range:
            if (npc->range > 1600) {
                mode = 5;
            } else if (npc->range > 640) {
                D_80115FF8 = 1;
                mode = 6;
            } else {
                mode = 7;
            }
        }
        if (SF_GM_NEUTRAL(SF_GM_REC(obj->id)) || D_80115FF8 < 0) {
            if (D_80115FF8 > 0) {
                if (obj->cas->active != 2 && !(npc->flags & 0x10000)) {
                    CASRequestAction(obj->id, 10);
                    npc->flags |= 0x10000;
                }
            } else if (D_80115FF8 < 0) {
                npcRequestKneelRelease((uint8_t *)obj);
            }
        }
    } else {
        mode = 6;
        if (npc->awareness != 0) {
            mode = 7;
            if (npc->range < 800 && (npc->flags & 0x2000) && npc->nameMsgId >= 80 && (obj->id & 1) && !SfByte_8011691C) {
                mode = 6;
            }
        }
    }
done:
    npc->moveMode = mode;
    return mode;
#undef SF_GM_NEUTRAL
#undef SF_GM_REC
#undef obj
}
#endif

/* 0x80061410: NPCDoDamage (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). Applies a hit to an NPC: scales damage by armour and hit location, raises awareness and sightings, plays the hurt XA or sound, and triggers the damaged or death handling. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void NPCDoDamage(void *obj_view)
{
    typedef struct SfNdHealth { int16_t h0; int16_t h2; int16_t from; int16_t armor; int16_t health; int16_t h10; int16_t h12; int16_t type; } SfNdHealth;
    typedef struct SfNdNpc { uint8_t pad0[32]; uint32_t flags; uint8_t pad36[35]; uint8_t nameMsgId; uint8_t pad72[6]; uint8_t hitDelay; uint8_t pad79; uint8_t xaTimer; uint8_t b81; uint8_t xaState; uint8_t b83; } SfNdNpc;
    typedef struct SfNdFrame { uint8_t pad0[20]; int32_t x; int32_t y; int32_t z; } SfNdFrame;
    typedef struct SfNdAnim { uint8_t pad0[12]; SfNdFrame *frame; } SfNdAnim;
    typedef struct SfNdCas { uint32_t flags; } SfNdCas;
    typedef struct SfNdGobj { int16_t h0; int16_t id; int32_t w4; SfNdAnim *anim; int32_t w12; SfNdCas *cas; int32_t w20; SfNdHealth *health; SfNdNpc *npc; } SfNdGobj;
    extern uint8_t *sfNdInfos __asm__("gameObjectsInfo");
    extern int16_t *sfNdModels __asm__("gameObjectsModelInfo");
    extern int32_t gPlayerOffset;
    extern SfNdGobj *sfNdPlayer __asm__("gObjPlayer");
    extern uint16_t sfNdLevel __asm__("gSysInfo");
    extern int32_t gLevelGameObjCount;
    extern int16_t D_8011690C;
    extern SfTransformVector4 SfNpcViewOrigin;
    extern void NPCSoundGobj(int32_t type, int32_t id, void *position, int32_t value);
    extern void NPCDamaged(int32_t npc, int32_t attacker);
    extern void NPCRecordPlayerSighting(uint8_t *gobj);
    extern void NPCSetAwarenessLevel(uint8_t *npc, int32_t level, int32_t mode, int32_t force);
    extern void PickupRemoveUseMsg(int32_t id);
    extern int32_t SysSoundIsXAPlaying(void);
    extern void NPCPlayRandXA(void *obj, int32_t kind);
    extern void SysPlayXA(int32_t xa, void *obj, int32_t arg);
    extern void SysStopXA(void);
    extern void SysSoundStopXAInRange(int32_t state);
    extern void SysPlaySong(int32_t type, int32_t song, void *source, int32_t variant);
    extern int rand(void);
#define obj ((SfNdGobj *)obj_view)
    SfNdHealth *health = obj->health;
    int32_t id = obj->id;
    SfNdNpc *npc = obj->npc;
    int32_t amount = health->health * 64000;
    int32_t armor = health->armor;
    int16_t slot;
    int32_t xa;

    if (armor < 100) {
        armor = 100;
    }
    NPCSoundGobj(4, id, 0, amount / armor + 640);
    if (obj->health->health > 0) {
        if (sfNdLevel == 13 || sfNdLevel == 14) {
            slot = D_8011690C;
            if (slot >= 0 && slot < gLevelGameObjCount) {
                NPCDamaged(obj->id, slot);
            }
        }
        SfNpcViewOrigin.x = obj->anim->frame->x;
        SfNpcViewOrigin.y = obj->anim->frame->y;
        SfNpcViewOrigin.z = obj->anim->frame->z;
        SfNpcViewOrigin.y = -SfNpcViewOrigin.y;
        NPCRecordPlayerSighting((uint8_t *)obj);
        NPCSetAwarenessLevel((uint8_t *)obj, 2, 1, 0);
        if (npc->hitDelay == 0 && obj->health->h12 != 0) {
            if (obj->id != 666 && sfNdModels[*(int32_t *)(sfNdInfos + obj->id * 76) * 10] == 92) {
                PickupRemoveUseMsg(obj->id);
            }
            if (npc->nameMsgId > 40 && !(npc->flags & 2)) {
                npc->nameMsgId -= 20;
            }
        }
        if (!(uint8_t)SysSoundIsXAPlaying()) {
            if (npc->xaState == 9) {
                NPCPlayRandXA(obj, 4);
            } else if (npc->xaTimer == 0 && npc->xaState == 2
                && obj->health->from != gPlayerOffset && (sfNdPlayer->cas->flags & 2)) {
                xa = !(rand() & 1) ? 326 : 338;
                SysPlayXA(xa + (obj->id & 3), obj, 0);
                npc->xaTimer = 255;
            }
        }
        if (obj->npc->xaState >= 3 && (uint32_t)(npc->xaState - 10) >= 2) {
            NPCPlayRandXA(obj, 0);
        } else {
            SysPlaySong(2, rand() % 5 + 37, obj, 0);
        }
    } else if ((uint8_t)SysSoundIsXAPlaying()) {
        if ((npc->flags & 2) && npc->xaState == 12) {
            SysStopXA();
        } else {
            SysSoundStopXAInRange(npc->xaState);
        }
    } else if (npc->xaState != 3) {
        if (obj->health->type == 18) {
            if (npc->xaState != 9) {
                SysPlayXA((rand() & 3) ? 151 : 150, obj, 0);
            }
        } else if (obj->health->type != 89) {
            NPCPlayRandXA(obj, 1);
        }
    }
#undef obj
}
#endif


/* SF1 unit: main_a_retail part 143 of 278 */
/* NPCDoNoDamage: retail 0x8005ABC0, 8 bytes; prototype 0x8005BDF0 (SIPHON.MAP). */
int32_t NPCDoNoDamage(void)
{
    return 0;
}


/* SF1 unit: main_a_retail part 218 of 278 */
/* NPCPutAllOnRadar: retail 0x8005ABC8, 316 bytes; prototype 0x8005BDF8 (SIPHON.MAP). */
void NPCPutAllOnRadar(int32_t on)
{
    extern int32_t npcList[];
    extern int16_t getNPCIndex;
    extern int32_t gNpcAllOnRadarFlag;
    extern void InterfaceAddNPC(int32_t index);
    int32_t id;
    int32_t i;
    uint8_t *gobj;
    if (on == gNpcAllOnRadarFlag)
        return;
    gNpcAllOnRadarFlag = on;
    getNPCIndex = 0;
    {
        int32_t k;
        for (k = 0; k < 6; k++) {
            id = npcList[k];
            if (id >= 0) {
                getNPCIndex = (int16_t)(k + 1);
                break;
            }
        }
    }
    while (id >= 0) {
        gobj = *(uint8_t **)((uint8_t *)&gameObjectsInfo[id] + 52);
        if (!(*(uint32_t *)(*(uint8_t **)(gobj + 20) + 4) & 8)) {
            if (on)
                InterfaceAddNPC(*(int16_t *)(gobj + 2));
            else
                InterfaceRemoveNPC(*(int16_t *)(gobj + 2));
        }
        id = -1;
        for (i = getNPCIndex; i < 6; i++) {
            id = npcList[i];
            if (id >= 0) {
                getNPCIndex = (int16_t)(i + 1);
                break;
            }
        }
    }
}


/* SF1 unit: main_a_retail part 257 of 278 */
/* NPCSetLOSFirstSeen: retail 0x8005AD04, 284 bytes; prototype 0x8005BF34 (SIPHON.MAP). */
void NPCSetLOSFirstSeen(uint8_t *gobj, int32_t seen, int32_t arg)
{
    typedef struct { uint32_t word_00; uint32_t pad : 3; uint32_t first_seen : 1; } SfNpcSeenFlags;
    extern SfLevelModelRecord20 *gameObjectsModelInfo;
    extern int32_t gNpcAllOnRadarFlag;
    extern void InterfaceAddNPC(int32_t index);
    int32_t id;

    (void)arg;
    if ((int32_t)(*(SfNpcSeenFlags **)(gobj + 20))->first_seen == seen)
        return;
    id = *(int16_t *)(gobj + 2);
    if (id != 666 && gameObjectsModelInfo[gameObjectsInfo[id].definition_00].class_00 == 3)
        return;
    if (!gNpcAllOnRadarFlag) {
        if (seen) {
            if (*(int16_t *)(*(uint8_t **)(gobj + 24) + 8) > 0) {
                InterfaceAddNPC(*(int16_t *)(gobj + 2));
                NPCRecordPlayerSighting(gobj);
            }
        } else {
            InterfaceRemoveNPC(*(int16_t *)(gobj + 2));
        }
    }
    (*(SfNpcSeenFlags **)(gobj + 20))->first_seen = seen;
}


/* SF1 unit: counterpart_matches part 110 of 128 */
/* 0x8005AE20: doShootingLogic (prototype MAP name). Decides whether an armed NPC (or the armed player object) fires this frame: it bails for dead targets, pending shot timers, kneel mode 1, level state 4, dead shooters and the stand-down timer; mode 2 always fires, a flagged NPC fires on a live player, and otherwise it fires when the target's victim is more than 640 units from the shared NPC view origin. A firing shooter leaves kneel, requests CAS action 43 and arms its shot timer with a burst multiplier (3 for burst weapons, else 1) times 1-4. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
void doShootingLogic(uint8_t *obj, int32_t dist)
{
    typedef struct SfDslWeapon { uint8_t pad_00[12]; uint32_t flags; uint8_t pad_10[16]; } SfDslWeapon;
#ifdef SF_PS1_MATCHING
    extern uint8_t *sfDslObjects[] __asm__("gameObjectsInfo");
    extern int32_t sfDslPlayer[] __asm__("gPlayerOffset");
    extern int32_t sfDslWeapon[] __asm__("gCurrentWeapon");
    extern int16_t sfDslLevel[] __asm__("gSysInfo");
    extern SfDslWeapon sfDslWeapons[] __asm__("gWeaponInfo");
    extern SfGteVector sfDslOrigin[] __asm__("SfNpcViewOrigin");
#define SF_DSL_OBJECTS sfDslObjects[0]
#define SF_DSL_PLAYER sfDslPlayer[0]
#define SF_DSL_WEAPON sfDslWeapon[0]
#define SF_DSL_LEVEL sfDslLevel[0]
#define SF_DSL_WEAPONS sfDslWeapons
#define SF_DSL_ORIGIN sfDslOrigin
#else
    extern SfLevelObjectRecord76 *gameObjectsInfo;
    extern int32_t gPlayerOffset;
    extern int32_t gCurrentWeapon[];
    extern uint16_t gSysInfo[];
    extern uint8_t gWeaponInfo[];
    extern int32_t *sf_host_npc_view_origin(void);
#define SF_DSL_OBJECTS ((uint8_t *)gameObjectsInfo)
#define SF_DSL_PLAYER gPlayerOffset
#define SF_DSL_WEAPON gCurrentWeapon[0]
#define SF_DSL_LEVEL ((int16_t)gSysInfo[0])
#define SF_DSL_WEAPONS ((SfDslWeapon *)(void *)gWeaponInfo)
#define SF_DSL_ORIGIN ((SfGteVector *)(void *)sf_host_npc_view_origin())
#endif
#define SF_DSL_REC(i) ((uint8_t *)((uintptr_t)((i) * 76) + (uintptr_t)SF_DSL_OBJECTS))
#define SF_DSL_INDEX(r) ((r)[36] != 0 ? (r)[36] \
    : ((*(uint32_t *)((r) + 36) & 0x3000) == 0x1000 ? 19 \
    : ((*(uint32_t *)((r) + 36) & 0x3000) == 0x2000 ? 20 : 0)))
#define SF_DSL_RUNTIME(i) (*(uint8_t **)(SF_DSL_REC(i) + 52))
#define SF_DSL_HEALTH(o) (*(int16_t *)(*(uint8_t **)((o) + 24) + 8))
#define SF_DSL_FRAME(o) (*(uint8_t **)(*(uint8_t **)((o) + 8) + 12))
    extern int32_t EGSGeometry_GetFuzzyDistancePoint2Point(uint32_t a1, uint32_t a2, uint32_t a3);
    extern int32_t npcRequestKneelRelease(uint8_t *gobj);
    extern void CASRequestAction(int32_t id, int32_t action);
    extern int rand(void);
    uint8_t *npc;
    int32_t shoot;
    uint8_t *rec;
    uint8_t *target;
    uint8_t *victim;
    uint8_t *cas;
    uint8_t mode;
    SfGteVector pos;
    int32_t d;

    (void)dist;
    npc = *(uint8_t **)(obj + 28);
    shoot = 0;
    if (**(int16_t **)(obj + 20) < 0 || npc[65] != 0) {
        return;
    }
    if (*(int16_t *)(obj + 2) != SF_DSL_PLAYER) {
        rec = SF_DSL_REC(*(int16_t *)(obj + 2));
        if (rec[36] == 0 && (*(uint32_t *)(rec + 36) & 0x3000) != 0x1000
            && (*(uint32_t *)(rec + 36) & 0x3000) != 0x2000) {
            return;
        }
    } else if (SF_DSL_WEAPON == 0) {
        return;
    }
    mode = npc[75];
    if (mode == 1 || SF_DSL_LEVEL == 4 || SF_DSL_HEALTH(obj) <= 0 || npc[76] != 0) {
        return;
    }
    if (mode == 2) {
        shoot = 1;
    }
    if ((*(uint32_t *)(npc + 32) & 0x100) && *(int16_t *)(*(uint8_t **)(obj + 20) + 88) > 0) {
        if (SF_DSL_HEALTH(SF_DSL_RUNTIME(SF_DSL_PLAYER)) > 0) {
            shoot = 1;
        }
    } else {
        target = *(uint8_t **)(obj + 20);
        if (*(int16_t *)target >= 0 && *(int16_t *)(target + 92) >= 0 && (*(uint32_t *)(target + 4) & 8)) {
            victim = SF_DSL_RUNTIME(*(int16_t *)(target + 92));
            if (SF_DSL_HEALTH(victim) > 0 && *(uint8_t **)(victim + 28) == 0) {
                pos.vx = *(int32_t *)(SF_DSL_FRAME(victim) + 20);
                pos.vy = *(int32_t *)(SF_DSL_FRAME(victim) + 24);
                pos.vz = *(int32_t *)(SF_DSL_FRAME(victim) + 28);
                pos.vy = -pos.vy;
                EGSGeometry_GetFuzzyDistancePoint2Point((uint32_t)(uintptr_t)SF_DSL_ORIGIN, (uint32_t)(uintptr_t)&pos,
                                                        (uint32_t)(uintptr_t)&d);
                if (d > 640) {
                    shoot = 1;
                }
            }
        }
    }
    if (!shoot) {
        return;
    }
    shoot = !((SF_DSL_WEAPONS[*(int16_t *)(obj + 2) != SF_DSL_PLAYER
                              ? SF_DSL_INDEX(SF_DSL_REC(*(int16_t *)(obj + 2)))
                              : SF_DSL_WEAPON].flags >> 8) & 7) ? 1 : 3;
    if (!(**(uint32_t **)(obj + 16) & 0x20)) {
        npcRequestKneelRelease(obj);
    }
    cas = *(uint8_t **)(obj + 16);
    if (!(*(uint32_t *)cas & 0x100) && cas != 0) {
        CASRequestAction(*(int16_t *)(obj + 2), 43);
        npc[76] = 10;
    }
    npc[65] = (uint8_t)(shoot * ((rand() & 3) + 1));
#undef SF_DSL_OBJECTS
#undef SF_DSL_PLAYER
#undef SF_DSL_WEAPON
#undef SF_DSL_LEVEL
#undef SF_DSL_WEAPONS
#undef SF_DSL_ORIGIN
#undef SF_DSL_REC
#undef SF_DSL_INDEX
#undef SF_DSL_RUNTIME
#undef SF_DSL_HEALTH
#undef SF_DSL_FRAME
}


/* SF1 unit: main_a_retail part 41 of 278 */
/* NPCShoot: retail 0x8005B1FC, 60 bytes; prototype 0x8005C3C8 (SIPHON.MAP). */
void NPCShoot(uint8_t * npc)
{
    extern void doShootingLogic(void *npc, int32_t flag);
    if ((*(uint32_t **)(npc + 28))[8] & 0x100)
        doShootingLogic(npc, 0);
}


/* SF1 unit: demo_map_matches part 4 of 270 */
/* US retail 0x8005B238: selects an action neighbor or the first link. */
#ifdef SF_PS1_MATCHING
int32_t *NPCGetRouteDestination(void *points, void *object)
{
    typedef struct {
        int16_t x, y, z;
        uint16_t flags;
        int8_t edges[4];
    } SfRoutePoint;
    typedef struct {
        uint8_t pad00[67];
        uint8_t current;
    } SfRouteState;
    extern int32_t SfRouteDestination_8011CED8[3];
    SfRoutePoint *table = points;
    int32_t *result = 0;
    SfRouteState *state = *(SfRouteState **)((uint8_t *)object + 28);
    int32_t i = 0;
    int32_t preferred = 1;
    int32_t *destination = SfRouteDestination_8011CED8;

    for (; i < 3; i++) {
        int32_t index = *(i + table[state->current].edges);
        if (index >= 0) {
            SfRoutePoint *point = (SfRoutePoint *)((uintptr_t)(index * sizeof(*table)) + (uintptr_t)table);
            if (((point->flags & 0xf00) >> 8) == preferred) {
                destination[0] = point->x;
                destination[1] = point->y;
                result = destination;
                result[2] = point->z;
                break;
            }
        }
    }
    if (!result) {
        SfRouteDestination_8011CED8[0] = table[table[state->current].edges[0]].x;
        SfRouteDestination_8011CED8[1] = table[table[state->current].edges[0]].y;
        SfRouteDestination_8011CED8[2] = table[table[state->current].edges[0]].z;
        result = SfRouteDestination_8011CED8;
    }
    return result;
}
#endif


/* SF1 unit: main_a_retail part 81 of 278 */
/* getPointActionLink: retail 0x8005B3A4, 148 bytes; prototype 0x8005C570 (SIPHON.MAP). */
int32_t getPointActionLink(uint8_t * points, uint8_t * npc)
{
    uint8_t *point = (uint8_t *)((uintptr_t)((*(uint8_t **)(npc + 28))[67] * 12) + (uintptr_t)points);
    int32_t i, link, found = -1, last = -1;
    for (i = 0; i < 3; i++) {
        link = (int8_t)point[8 + i];
        if (link >= 0) {
            last = link;
            if (((*(uint16_t *)(points + link * 12 + 6) & 0xf00) >> 8) == 1) {
                found = link;
                break;
            }
        }
    }
    if (found < 0)
        found = last;
    return found;
}


/* SF1 unit: npc_path_delta */
/* Authored NPC wrapper grouping; original translation unit/formal types unknown. */
#include "sf/recovered.h"
#include "sf/upstream_reuse_context.h"

#if defined(_MSC_VER)
#pragma warning(push)
#pragma warning(disable:4100)
#elif defined(__GNUC__)
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-parameter"
#endif
sint32 NPCPathDeltaToAction(uint32 unused, uint32 context, uint32 point, uint32 output)
{
    uint32 reference, point_x, reference_x, point_z, reference_z;
    uint32 direction[3];
    reference = *SF_DRAFT_PTR(uint32, context + 12u);
    point_x = *SF_DRAFT_PTR(uint32, point);
    reference_x = *SF_DRAFT_PTR(uint32, reference);
    direction[1] = 0u;
    direction[0] = point_x - reference_x;
    point_z = *SF_DRAFT_PTR(uint32, point + 8u);
    reference_z = *SF_DRAFT_PTR(uint32, reference + 8u);
    direction[2] = point_z - reference_z;
    return GTEMath_VectorNormal(SF_UPSTREAM_GUEST_ADDRESS(direction), output);
}
#if defined(_MSC_VER)
#pragma warning(pop)
#elif defined(__GNUC__)
#pragma GCC diagnostic pop
#endif

/* SF1 unit: main_a_retail part 147 of 278 */
/* NPCInitHotBoxGenerator: retail 0x8005FCC8, 8 bytes; prototype 0x80060A3C (SIPHON.MAP). */
void NPCInitHotBoxGenerator(int32_t generator)
{
    (void)generator;
}

/* NPCKneel: retail 0x8005B484, 56 bytes; prototype 0x8005C650 (SIPHON.MAP). */
void NPCKneel(uint8_t *gobj)
{
    extern int32_t npcRequestKneel(uint8_t *gobj);
    uint8_t *npc = *(uint8_t **)(gobj + 28);
    if (!npcRequestKneel(gobj))
        *(int16_t *)(npc + 48) = 0;
}

/* NPCStand: retail 0x8005B4BC, 56 bytes; prototype 0x8005C688 (SIPHON.MAP). */
void NPCStand(uint8_t *gobj)
{
    extern int32_t npcRequestKneelRelease(uint8_t *gobj);
    uint8_t *npc = *(uint8_t **)(gobj + 28);
    if (!npcRequestKneelRelease(gobj))
        *(int16_t *)(npc + 48) = 0;
}

/* NPCListDelete: retail 0x80065978, 64 bytes; prototype 0x800652A8 (SIPHON.MAP). */
void NPCListDelete(uint8_t *gobj)
{
    extern int32_t npcList[];
    npcList[(*(int8_t **)(gobj + 28))[77]] = -1;
    NPCUninitSlot(gobj);
}


/* SF1 unit: main_a_retail part 116 of 278 */
/* NPCSwitch: retail 0x8005B4F4, 332 bytes; prototype 0x8005C6C0 (SIPHON.MAP). */
void NPCSwitch(uint8_t * npc)
{
    extern SfLevelObjectRecord76 * gameObjectsInfo;
    extern int16_t gSysInfo;
    extern void CASRequestAction(int32_t id, int32_t action);
    extern void SysPostMessage(int32_t a, int32_t b, int32_t c, int32_t d, int32_t e, int32_t f, int32_t g, int32_t h);
    uint8_t *record = (uint8_t *)((uintptr_t)(*(int16_t *)(npc + 2) * 76) + (uintptr_t)gameObjectsInfo);
    int32_t target = *(int32_t *)(record + 48);
    uint8_t *gobj = *(uint8_t **)((uint8_t *)&gameObjectsInfo[target] + 52);
    if (gobj != 0 && !(gobj[1] & 0x80)) {
        int32_t *vector = *(int32_t **)(npc + 28);
        EGSGeometryFIX_VectorGetAngleFromXZPlane((SfOffset4 *)vector, (uint32_t *)(*(uint8_t **)(npc + 12) + 192));
        *(int32_t *)(*(uint8_t **)(npc + 12) + 196) = ratan2((*(int32_t **)(npc + 28))[0], (*(int32_t **)(npc + 28))[2]);
        *(int32_t *)(*(uint8_t **)(npc + 12) + 200) = 0;
        CASRequestAction(*(int16_t *)(npc + 2), 47);
        SysPostMessage(20, 3, *(int16_t *)(npc + 2), target, 0, 0, 0, 0);
        if (gSysInfo == 13 && (*(uint32_t *)(*(uint8_t **)(npc + 28) + 32) & 1)) {
            *(uint32_t *)(*(uint8_t **)(npc + 28) + 32) &= ~1u;
            (*(uint8_t **)(npc + 28))[71] = 9;
        }
    }
}


/* SF1 unit: main_a_retail part 106 of 278 */
/* NPCOpenDoor: retail 0x8005B640, 216 bytes; prototype 0x8005C80C (SIPHON.MAP). */
void NPCOpenDoor(uint8_t * npc)
{
    extern SfLevelObjectRecord76 * gameObjectsInfo;
    extern void CASRequestAction(int32_t id, int32_t action);
    uint8_t *record = (uint8_t *)((uintptr_t)(*(int16_t *)(npc + 2) * 76) + (uintptr_t)gameObjectsInfo);
    uint8_t *door = *(uint8_t **)((uint8_t *)&gameObjectsInfo[*(int32_t *)(record + 48)] + 52);
    if (door != 0 && !(door[0] & 0x20)) {
        int32_t *vector = *(int32_t **)(npc + 28);
        EGSGeometryFIX_VectorGetAngleFromXZPlane((SfOffset4 *)vector, (uint32_t *)(*(uint8_t **)(npc + 12) + 192));
        *(int32_t *)(*(uint8_t **)(npc + 12) + 196) = ratan2((*(int32_t **)(npc + 28))[0], (*(int32_t **)(npc + 28))[2]);
        *(int32_t *)(*(uint8_t **)(npc + 12) + 200) = 0;
        CASRequestAction(*(int16_t *)(npc + 2), 48);
    }
}


/* SF1 unit: main_a_retail part 111 of 278 */
/* NPCOpenDoorMessage: retail 0x8005B718, 152 bytes; prototype 0x8005C8E4 (SIPHON.MAP). */
void NPCOpenDoorMessage(int16_t * npc)
{
    extern SfLevelObjectRecord76 * gameObjectsInfo;
    extern void SysPostMessage(int32_t a, int32_t b, int32_t c, int32_t d, int32_t e, int32_t f, int32_t g, int32_t h);
    int32_t door = *(int32_t *)((uint8_t *)&gameObjectsInfo[npc[1]] + 48);
    uint8_t *gobj = *(uint8_t **)((uint8_t *)&gameObjectsInfo[door] + 52);
    if (gobj != 0 && !(gobj[0] & 0x20))
        SysPostMessage(24, 3, npc[1], door, 0, 0, 0, 0);
}


/* SF1 unit: demo_map_matches part 53 of 270 */
/* 0x80062918: NPCDropPickupStuff (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). Makes a dying NPC drop what it carries: friendly or flagged NPCs with an attitude of 19 or 20 have it reset and their weapon replaced, the weapon is dropped, and an NPC holding a key drops it. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void NPCDropPickupStuff(int32_t id)
{
    extern uint8_t *sfDpsInfos __asm__("gameObjectsInfo");
    extern uint8_t *sfDpsModels __asm__("gameObjectsModelInfo");
    extern int32_t sfDpsPlayer __asm__("gPlayerOffset");
    extern uint16_t SfHalf_80116926;
    extern void sfDpsReplace(uint8_t *gobj) __asm__("WeaponReplace");
    extern void sfDpsDrop(uint8_t *gobj, int32_t flag) __asm__("WeaponDrop");
    extern void sfDpsKeyDrop(uint8_t *gobj) __asm__("KeyDroppedByNPC");
#define SF_DPS_REC(g) (sfDpsInfos + *(int16_t *)((g) + 2) * 76)
#define SF_DPS_ATT(r) ((r)[36] != 0 ? (r)[36] \
    : ((*(uint32_t *)((r) + 36) & 0x3000) == 0x1000 ? 19 \
    : ((*(uint32_t *)((r) + 36) & 0x3000) == 0x2000 ? 20 : 0)))
    uint8_t *obj;
    uint32_t flags;
    auto inline uint8_t sfDpsHasKey(uint8_t *g);
    inline uint8_t sfDpsHasKey(uint8_t *g)
    {
        int32_t key = *(int32_t *)(SF_DPS_REC(g) + 48);
        int32_t has = 0;
        if (key != -1 && key != 666) {
            has = *(int16_t *)(sfDpsModels + *(int32_t *)(sfDpsInfos + key * 76) * 20) == 28;
        }
        return has;
    }

    obj = *(uint8_t **)(sfDpsInfos + id * 76 + 52);
    if (SF_DPS_REC(obj)[36] != 0
        || ((flags = *(uint32_t *)(SF_DPS_REC(obj) + 36)) & 0x3000) == 0x1000 || (flags & 0x3000) == 0x2000
        || *(int16_t *)(obj + 2) == sfDpsPlayer || (flags & 0x4000)) {
        if (SF_DPS_ATT(SF_DPS_REC(obj)) == 19 || SF_DPS_ATT(SF_DPS_REC(obj)) == 20) {
            *(uint32_t *)(SF_DPS_REC(obj) + 36) &= ~0x3000;
            SF_DPS_REC(obj)[36] = SfHalf_80116926;
            sfDpsReplace(obj);
        }
        sfDpsDrop(obj, 1);
        *(*(uint8_t **)(obj + 28) + 65) = 0;
    }
    if (sfDpsHasKey(obj)) {
        sfDpsKeyDrop(obj);
    }
#undef SF_DPS_REC
#undef SF_DPS_ATT
}
#endif

/* 0x8005B7B0: NPCHazmatDone (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). Hazmat NPC state handler: runs the shared countdown, and when it expires near a live generator path posts the hazmat message, sets the NPC's flags and plays a random XA line; when the animation reports done it sets the level attitude, requests the done action and resets awareness. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void NPCHazmatDone(uint8_t *obj)
{
    typedef struct SfHzdNpc { uint8_t pad00[32]; uint32_t flags; uint8_t pad24[12]; int16_t timer; uint8_t pad32[21]; uint8_t flags71; } SfHzdNpc;
    extern uint8_t *sfHzdInfos __asm__("gameObjectsInfo");
    extern uint8_t *sfHzdGen __asm__("generatorInfo");
    extern int16_t sfHzdSys __asm__("gSysInfo");
    extern int16_t SfHalf_8011677C;
    extern int16_t SfHalf_80116ACC;
    extern void sfHzdCAS(int32_t id, int32_t action) __asm__("CASRequestAction");
    extern void sfHzdPost(int32_t a, int32_t b, int32_t c, int32_t d, int32_t e, int32_t f, int32_t g, int32_t h) __asm__("SysPostMessage");
    extern int32_t sfHzdRand(void) __asm__("rand");
    extern void sfHzdXA(int32_t track, uint8_t *obj, int32_t flag) __asm__("SysPlayXA");
    extern void sfHzdAware(uint8_t *obj, int32_t level, int32_t a, int32_t b) __asm__("NPCSetAwarenessLevel");
    SfHzdNpc *npc;
    int16_t t;
    int32_t k;
    uint16_t *gen;

    npc = *(SfHzdNpc **)(obj + 28);
    if (npc->timer == 32766) {
        SfHalf_8011677C = 800;
        npc->timer = 32767;
        return;
    }
    if (*(*(uint8_t **)(obj + 16) + 8) != 1) {
        t = --SfHalf_8011677C;
        if (t > 0 && npc->timer != 32767) {
            return;
        }
        k = *(int32_t *)(sfHzdInfos + *(int16_t *)(obj + 2) * 76 + 48);
        if (k < 0) {
            return;
        }
        gen = (uint16_t *)(sfHzdGen + *(int32_t *)(sfHzdInfos + *(int16_t *)(*(uint8_t **)(sfHzdInfos + k * 76 + 52) + 2) * 76 + 48) * 16);
        if (gen == NULL) {
            return;
        }
        if (t <= 0) {
            sfHzdCAS(*(int16_t *)(obj + 2), 64);
            obj[35] = (obj[35] & ~1) | 8;
            sfHzdPost(36, 3, *(int16_t *)(obj + 2), *(int32_t *)(sfHzdInfos + *(int16_t *)(obj + 2) * 76 + 48), 0, 0, 0, 0);
            (*(SfHzdNpc **)(obj + 28))->flags |= 0x80000;
            sfHzdXA((sfHzdRand() & 4) + 370 + (*(int16_t *)(obj + 2) & 3), obj, 0);
        } else {
            if ((*gen & 0x7FF) == 0 && t >= 101) {
                SfHalf_8011677C = 100;
            }
        }
    } else {
        if (sfHzdSys == 3) {
            sfHzdInfos[*(int16_t *)(obj + 2) * 76 + 36] = 4;
        } else {
            sfHzdInfos[*(int16_t *)(obj + 2) * 76 + 36] = 2;
        }
        sfHzdCAS(*(int16_t *)(obj + 2), 37);
        npc->flags71 &= ~1;
        npc->flags = (npc->flags & ~8) | 1;
        sfHzdAware(obj, 2, 1, 0);
        npc->timer = 0;
        SfHalf_80116ACC = *(int16_t *)(obj + 2);
    }
}
#endif


/* SF1 unit: main_a_retail part 97 of 278 */
/* NPCGetGrenadeLink: retail 0x8005BA6C, 264 bytes; prototype 0x8005CA3C (SIPHON.MAP). */
int32_t NPCGetGrenadeLink(uint8_t * npc)
{
    extern uint8_t * pathInfo;
    extern int32_t pcPos[4];
    extern int32_t grenadePos[4];
    typedef struct PathPoint { int16_t x, y, z; uint16_t flags; int8_t links[3]; uint8_t pad; } PathPoint;
    uint8_t *ai = *(uint8_t **)(npc + 28);
    int32_t result = -1;
    int32_t i;
    for (i = 0; i < 3; i++) {
        int32_t link = i[((PathPoint *)pathInfo)[ai[67]].links];
        if (link >= 0 && ((((PathPoint *)pathInfo)[link].flags & 0xf00) >> 8) == 1) {
            int32_t dist;
            grenadePos[0] = ((PathPoint *)pathInfo)[link].x;
            grenadePos[1] = ((PathPoint *)pathInfo)[link].y;
            grenadePos[2] = ((PathPoint *)pathInfo)[link].z;
            EGSGeometry_GetFuzzyDistancePoint2Point((uint32_t)(uintptr_t)pcPos, (uint32_t)(uintptr_t)grenadePos, (uint32_t)(uintptr_t)&dist);
            if (dist < 768) {
                result = link;
                break;
            }
        }
    }
    return result;
}


/* SF1 unit: demo_map_matches part 56 of 270 */
/* 0x8005BB74: NPCThrowGrenade (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). Lets an NPC throw a grenade at the player: checks the grenade slot and range, records the thrower, aims from the NPC's view origin and sets the throw timer from the weapon's fuse and a random spread. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void NPCThrowGrenade(uint8_t *obj)
{
    extern uint8_t *sfNtgInfos __asm__("gameObjectsInfo");
    extern int32_t sfNtgPlayer __asm__("gPlayerOffset");
    extern int32_t sfNtgWeapon __asm__("gCurrentWeapon");
    struct sfNtgGs { uint8_t ready, b1, b2, b3; int32_t weapon; };
    extern struct sfNtgGs *sfNtgGrenade[] __asm__("SfNpcGrenadeGobjs");
    extern int32_t sfNtgPos[] __asm__("grenadePos");
    extern int32_t sfNtgPc[] __asm__("pcPos");
    extern int32_t sfNtgView[] __asm__("SfNpcViewOrigin");
    extern int32_t sfNtgTick __asm__("gExeTick");
    struct sfNtgWi { int32_t w0, w4, w8, w12, w16; uint32_t w20; int32_t w24, w28; };
    extern struct sfNtgWi sfNtgWeaponInfo[] __asm__("gWeaponInfo");
    extern void *sfNtgPath __asm__("pathInfo");
    extern int16_t npcGrenadeThrowerID;
    extern uint16_t SfHalf_80116926;
    extern int32_t sfNtgLink(uint8_t *obj) __asm__("NPCGetGrenadeLink");
    extern void sfNtgDelta(void *path, uint8_t *obj, int32_t *pos, uint8_t *npc) __asm__("NPCPathDeltaToAction");
    extern void sfNtgRequest(int32_t id, int32_t action) __asm__("CASRequestAction");
    extern void sfNtgSeen(uint8_t *obj, int32_t a, int32_t b) __asm__("NPCSetLOSFirstSeen");
    extern int32_t sfNtgRand(void) __asm__("rand");
#define SF_NTG_REC(g) (sfNtgInfos + *(int16_t *)((g) + 2) * 76)
#define SF_NTG_ATT(r) ((r)[36] != 0 ? (r)[36] \
    : ((*(uint32_t *)((r) + 36) & 0x3000) == 0x1000 ? 19 \
    : ((*(uint32_t *)((r) + 36) & 0x3000) == 0x2000 ? 20 : 0)))
    uint8_t *npc;
    int32_t r;
    uint32_t w;

    npc = *(uint8_t **)(obj + 28);
    if (sfNtgGrenade[1]->ready != 0 && npc[76] == 0 && !(**(uint32_t **)(obj + 16) & 0x1000000)) {
        if (sfNtgLink(obj) >= 0) {
            npcGrenadeThrowerID = *(int16_t *)(obj + 2);
            npc[65] = 0;
            if (sfNtgPos[1] - sfNtgView[1] < 640) {
                sfNtgPos[0] = sfNtgPc[0] + (sfNtgRand() & 63) - 31;
                sfNtgPos[2] = sfNtgPc[2] + (sfNtgRand() & 63) - 31;
            } else {
                sfNtgPos[1] += 128;
            }
            sfNtgGrenade[1]->weapon = (*(uint32_t *)(SF_NTG_REC(obj) + 36) & 0x3000) != 0x2000 ? 19 : 20;
            sfNtgDelta(sfNtgPath, obj, sfNtgPos, npc);
            sfNtgRequest(*(int16_t *)(obj + 2), 59);
            *(int32_t *)(npc + 36) = sfNtgTick;
            sfNtgSeen(obj, 1, 0);
            r = sfNtgRand();
            w = sfNtgWeaponInfo[*(int16_t *)(obj + 2) != sfNtgPlayer ? SF_NTG_ATT(SF_NTG_REC(obj)) : sfNtgWeapon].w20;
            npc[65] = 0;
            npc[76] = ((w >> 26) & 31)
                + 20 + (r & 31);
        } else {
            if (SF_NTG_ATT(SF_NTG_REC(obj)) == 19 || SF_NTG_ATT(SF_NTG_REC(obj)) == 20) {
                SF_NTG_REC(obj)[36] = SfHalf_80116926;
            }
            *(int16_t *)(npc + 48) = 0;
        }
    }
#undef SF_NTG_REC
#undef SF_NTG_ATT
}
#endif


/* SF1 unit: main_a_retail part 249 of 278 */
/* NPCRollTowardPath: retail 0x8005BEB4, 488 bytes; prototype 0x8005CE84 (SIPHON.MAP). */
void NPCRollTowardPath(uint8_t *obj)
{
    typedef struct { int16_t x, y, z; int16_t pad[3]; } PathPt;
    extern uint8_t *pathInfo;
    extern int16_t pointActionMoveMode;
    extern void CASRequestAction(int32_t id, int32_t action);
    uint8_t *npc = *(uint8_t **)(obj + 28);
    SfOffset4 delta;
    SfOffset4 end;
    int32_t link;

    if (*(int16_t *)(npc + 48) == 32766) {
        link = getPointActionLink(pathInfo, obj);
        delta.word[0] = ((PathPt *)pathInfo)[link].x;
        delta.word[1] = ((PathPt *)pathInfo)[link].y;
        delta.word[2] = ((PathPt *)pathInfo)[link].z;
        NPCPathDeltaToAction((uint32_t)(uintptr_t)pathInfo, (uint32_t)(uintptr_t)obj, (uint32_t)(uintptr_t)&delta, (uint32_t)(uintptr_t)npc);
        end.word[0] = ((PathPt *)pathInfo)[npc[67]].x;
        end.word[1] = ((PathPt *)pathInfo)[npc[67]].y;
        end.word[2] = ((PathPt *)pathInfo)[npc[67]].z;
        (*(uint8_t **)(*(uint8_t **)(obj + 12) + 408))[68] = 1;
        *(SfOffset4 *)(*(uint8_t **)(*(uint8_t **)(obj + 12) + 408) + 72) = end;
        *(SfOffset4 *)(*(uint8_t **)(*(uint8_t **)(obj + 12) + 408) + 88) = delta;
        {
            uint32_t flags = *(uint32_t *)(npc + 32);
            *(int16_t *)(npc + 48) = 32767;
            npc[73] = (uint8_t)(link | 0x80);
            pointActionMoveMode = 5;
            npc[65] = 0;
            *(uint32_t *)(npc + 32) = flags | 0x1000;
        }
    } else if (!(*(uint32_t *)(npc + 32) & 0x1000)) {
        if (npc[73] & 0x80) {
            CASRequestAction(*(int16_t *)(obj + 2), 46);
            npc[73] &= 0x7f;
        } else {
            *(int16_t *)(npc + 48) = 0;
        }
    }
}

/* NPCRollAwayFromPath: retail 0x8005C09C, 528 bytes; prototype 0x8005D070 (SIPHON.MAP). */
void NPCRollAwayFromPath(uint8_t *obj)
{
    typedef struct { int16_t x, y, z; int16_t pad[3]; } PathPt;
    extern uint8_t *pathInfo;
    extern int16_t pointActionMoveMode;
    extern void CASRequestAction(int32_t id, int32_t action);
    uint8_t *npc = *(uint8_t **)(obj + 28);
    SfOffset4 delta;
    SfOffset4 end;

    if (*(int16_t *)(npc + 48) == 32766) {
        delta.word[0] = ((PathPt *)pathInfo)[npc[67]].x;
        delta.word[1] = ((PathPt *)pathInfo)[npc[67]].y;
        delta.word[2] = ((PathPt *)pathInfo)[npc[67]].z;
        NPCPathDeltaToAction((uint32_t)(uintptr_t)pathInfo, (uint32_t)(uintptr_t)obj, (uint32_t)(uintptr_t)&delta, (uint32_t)(uintptr_t)npc);
        end.word[0] = ((PathPt *)pathInfo)[npc[73]].x;
        end.word[1] = ((PathPt *)pathInfo)[npc[73]].y;
        end.word[2] = ((PathPt *)pathInfo)[npc[73]].z;
        (*(uint8_t **)(*(uint8_t **)(obj + 12) + 408))[68] = 1;
        *(SfOffset4 *)(*(uint8_t **)(*(uint8_t **)(obj + 12) + 408) + 72) = end;
        *(SfOffset4 *)(*(uint8_t **)(*(uint8_t **)(obj + 12) + 408) + 88) = delta;
        {
            uint32_t flags = *(uint32_t *)(npc + 32);
            *(int16_t *)(npc + 48) = 32767;
            pointActionMoveMode = 5;
            npc[65] = 0;
            *(uint32_t *)(npc + 32) = flags | 0x1000;
        }
    } else if (!(*(uint32_t *)(npc + 32) & 0x1000)) {
        uint32_t bits = (*(uint32_t **)(obj + 16))[0];
        pointActionMoveMode = 5;
        if (!(bits & 0x400)) {
            if (npc[73] != npc[67]) {
                npc[73] = npc[67];
                CASRequestAction(*(int16_t *)(obj + 2), 46);
            } else {
                *(int16_t *)(npc + 48) = 0;
            }
        }
    }
}


/* SF1 unit: counterpart_matches part 28 of 128 */
/* 0x8005C2AC: NPCNavigateActionPath (prototype MAP name). Stops the NPC's
   forward drive once its facing no longer points toward its current action
   path point. */
void NPCNavigateActionPath(uint8_t *gobj)
{
    extern uint8_t *pathInfo;
#ifdef SF_PS1_MATCHING
    extern void sfNavigateNormal(SfTransformVector4 *in, SfTransformVector4 *out) __asm__("GTEMath_VectorNormal");
#define SF_NAV_NORMAL(v) sfNavigateNormal((v), (v))
#else
#define SF_NAV_NORMAL(v) GTEMath_VectorNormal((uint32_t)(uintptr_t)(v), (uint32_t)(uintptr_t)(v))
#endif
    uint8_t *npc = (uint8_t *)(uintptr_t)*(uint32_t *)(gobj + 28);
    SfTransformVector4 target;
    SfTransformVector4 pos;
    SfTransformVector4 dir;
    SfTransformVector4 offset;
#define SF_NAV_FIX_TO_INT(v) ((v) >= 0 ? (v) >> 12 : -(-(v) >> 12))

    target.x = *(int16_t *)(pathInfo + npc[73] * 12);
    target.y = *(int16_t *)(pathInfo + npc[73] * 12 + 2);
    target.z = *(int16_t *)(pathInfo + npc[73] * 12 + 4);
    offset.x = SF_NAV_FIX_TO_INT(*(int32_t *)((uintptr_t)*(uint32_t *)(gobj + 12) + 80));
    offset.y = SF_NAV_FIX_TO_INT(*(int32_t *)((uintptr_t)*(uint32_t *)(gobj + 12) + 84));
    offset.z = SF_NAV_FIX_TO_INT(*(int32_t *)((uintptr_t)*(uint32_t *)(gobj + 12) + 88));
    pos.x = *(int32_t *)((uintptr_t)*(uint32_t *)(gobj + 12) + 64) + offset.x;
    pos.y = *(int32_t *)((uintptr_t)*(uint32_t *)(gobj + 12) + 68) + offset.y;
    pos.z = *(int32_t *)((uintptr_t)*(uint32_t *)(gobj + 12) + 72) + offset.z;
    dir.x = target.x - pos.x;
    dir.y = 0;
    dir.z = target.z - pos.z;
    SF_NAV_NORMAL(&dir);
    if (*(int32_t *)npc * dir.x + *(int32_t *)(npc + 8) * dir.z <= 0) {
        *(int16_t *)(npc + 48) = 0;
    }
#undef SF_NAV_FIX_TO_INT
#undef SF_NAV_NORMAL
}


/* SF1 unit: main_a_retail part 241 of 278 */
/* NPCStrafeTowardPath: retail 0x8005C55C, 460 bytes; prototype 0x8005D538 (SIPHON.MAP). */
void NPCStrafeTowardPath(uint8_t *obj)
{
    typedef struct { int16_t x, y, z; int16_t pad[3]; } PathPt;
    extern uint8_t *pathInfo;
    extern int16_t pointActionMoveMode;
    extern int16_t SfNpcStrafeGobjId;
    extern void NPCNavigateActionPath(uint8_t *obj);
    uint8_t *npc = *(uint8_t **)(obj + 28);
    SfOffset4 delta;
    SfOffset4 end;
    int32_t link;

    if (*(int16_t *)(npc + 48) == 32766) {
        link = getPointActionLink(pathInfo, obj);
        delta.word[0] = ((PathPt *)pathInfo)[link].x;
        delta.word[1] = ((PathPt *)pathInfo)[link].y;
        delta.word[2] = ((PathPt *)pathInfo)[link].z;
        NPCPathDeltaToAction((uint32_t)(uintptr_t)pathInfo, (uint32_t)(uintptr_t)obj, (uint32_t)(uintptr_t)&delta, (uint32_t)(uintptr_t)npc);
        end.word[0] = ((PathPt *)pathInfo)[npc[67]].x;
        end.word[1] = ((PathPt *)pathInfo)[npc[67]].y;
        end.word[2] = ((PathPt *)pathInfo)[npc[67]].z;
        (*(uint8_t **)(*(uint8_t **)(obj + 12) + 408))[68] = 1;
        *(SfOffset4 *)(*(uint8_t **)(*(uint8_t **)(obj + 12) + 408) + 72) = end;
        *(SfOffset4 *)(*(uint8_t **)(*(uint8_t **)(obj + 12) + 408) + 88) = delta;
        *(int16_t *)(npc + 48) = 32767;
        {
            uint32_t flags = *(uint32_t *)(npc + 32);
            npc[73] = (uint8_t)link;
            pointActionMoveMode = 5;
            *(uint32_t *)(npc + 32) = flags | 0x1000;
        }
    } else if (!(*(uint32_t *)(npc + 32) & 0x1000)) {
        pointActionMoveMode = 7;
        NPCNavigateActionPath(obj);
    }
    SfNpcStrafeGobjId = *(int16_t *)(obj + 2);
    npc[65] = 127;
    npc[76] = 0;
}


/* SF1 unit: demo_map_matches part 49 of 270 */
/* 0x8005C728: NPCStrafeAwayFromPath (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). Steers an NPC sideways off its path when another object blocks it: picks the strafe side from the relative position, records the strafing object and starts the strafe move. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void NPCStrafeAwayFromPath(void *obj)
{
    typedef struct SfSapVec { int32_t x; int32_t y; int32_t z; int32_t w; } SfSapVec;
    typedef struct SfSapPoint { int16_t x; int16_t y; int16_t z; int16_t pad; int32_t flags; } SfSapPoint;
    typedef struct SfSapNpc { int32_t dirX; int32_t dirY; int32_t dirZ; uint8_t pad0C[20]; uint32_t flags; uint8_t pad24[12]; int16_t count; uint8_t pad32[15]; uint8_t speed; uint8_t pad42; uint8_t cur; uint8_t pad44[5]; uint8_t prev; uint8_t pad4A[2]; uint8_t mode; uint8_t pad4D[3]; } SfSapNpc;
    extern SfSapPoint *sfSapPath __asm__("pathInfo");
    extern int16_t sfSapGobj __asm__("SfNpcStrafeGobjId");
    extern int16_t sfSapPoint __asm__("SfInt16_801167A0");
    extern int16_t sfSapMoveMode __asm__("pointActionMoveMode");
    extern void sfSapDelta(SfSapPoint *path, void *obj, SfSapVec *target, void *dir) __asm__("NPCPathDeltaToAction");
    extern void sfSapNavigate(void *obj) __asm__("NPCNavigateActionPath");
    SfSapNpc *npc = *(SfSapNpc **)((uint8_t *)obj + 28);
    SfSapVec target;
    SfSapVec from;

    if (npc->count == 0x7FFE) {
        target.x = sfSapPath[npc->cur].x;
        target.y = sfSapPath[npc->cur].y;
        target.z = sfSapPath[npc->cur].z;
        sfSapDelta(sfSapPath, obj, &target, npc);
        from.x = sfSapPath[npc->prev].x;
        from.y = sfSapPath[npc->prev].y;
        from.z = sfSapPath[npc->prev].z;
        *(uint8_t *)(*(uint8_t **)(*(uint8_t **)((uint8_t *)obj + 12) + 408) + 68) = 1;
        *(SfSapVec *)(*(uint8_t **)(*(uint8_t **)((uint8_t *)obj + 12) + 408) + 72) = from;
        *(SfSapVec *)(*(uint8_t **)(*(uint8_t **)((uint8_t *)obj + 12) + 408) + 88) = target;
        npc->count = 0x7FFF;
        npc->prev = npc->cur;
        npc->flags |= 0x1000;
        sfSapMoveMode = 7;
        npc->speed = 0x7F;
        npc->mode = 0;
        sfSapGobj = *(int16_t *)((uint8_t *)obj + 2);
        return;
    }
    if (!(npc->flags & 0x1000)) {
        npc->speed = 0x7F;
        npc->mode = 0;
        sfSapGobj = *(int16_t *)((uint8_t *)obj + 2);
        sfSapMoveMode = 7;
        sfSapNavigate(obj);
        if (npc->count <= 0) {
            npc->speed = 0;
            sfSapPoint = -1;
            npc->dirX = -npc->dirX;
            npc->dirZ = -npc->dirZ;
            npc->flags |= 0x1000;
        }
    }
}
#endif


/* SF1 unit: main_a_retail part 86 of 278 */
/* doPointAction: retail 0x8005C96C, 120 bytes; prototype 0x8005D960 (SIPHON.MAP). */
void doPointAction(int16_t * npc, int32_t index)
{
    typedef struct NPCAction { int16_t action; int16_t pad; void (*callback)(int16_t *npc); int32_t unused; } NPCAction;
    extern NPCAction NPCActionData[];
    extern void CASRequestAction(int32_t id, int32_t action);
    if (NPCActionData[index].action)
        CASRequestAction(npc[1], NPCActionData[index].action);
    if (NPCActionData[index].callback)
        NPCActionData[index].callback(npc);
}


/* SF1 unit: demo_map_matches part 63 of 270 */
/* 0x8005D088: NPCRandomActions (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). Chooses idle random actions for non-player characters: surrender, kneel and kneel-release requests and random XA voice lines, gated by the NPC's info record, the player's current weapon class and whether the NPC is in the active display sector. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void NPCRandomActions(uint8_t *obj_view)
{
    typedef struct SfRaRec { int32_t model; uint8_t pad4[32]; uint32_t flags36; uint8_t pad40[12]; struct SfRaGobj *runtime; uint8_t pad56[20]; } SfRaRec;
    typedef struct SfRaModel { int16_t type; int16_t pad2; int32_t w4, w8, w12, w16; } SfRaModel;
    typedef struct SfRaWeapon { int32_t w0, w4, w8; uint32_t w12; int32_t w16, w20, w24, w28; } SfRaWeapon;
    typedef struct SfRaTarget { int16_t id; int16_t pad2; uint32_t flags; uint8_t pad8[80]; int16_t threat; } SfRaTarget;
    typedef struct SfRaNpc { uint8_t pad0[32]; uint32_t flags; uint8_t pad36[29]; uint8_t mode; uint8_t pad66[5]; uint8_t nameMsgId; uint8_t pad72[2]; uint8_t count; uint8_t b75; uint8_t b76; uint8_t pad77[5]; uint8_t b82; } SfRaNpc;
    typedef struct SfRaCas { uint8_t pad0[8]; uint8_t active; } SfRaCas;
    typedef struct SfRaGobj { int16_t h0; int16_t id; int32_t w4; void *anim; int32_t w12; void *cas; SfRaTarget *target; int32_t w24; SfRaNpc *npc; } SfRaGobj;
    extern uint8_t *sfRaInfoBytes __asm__("gameObjectsInfo");
#define SF_RA_REC(i) ((SfRaRec *)((uintptr_t)((i) * 76) + (uintptr_t)sfRaInfoBytes))
    extern SfRaModel *sfRaModels __asm__("gameObjectsModelInfo");
    extern SfRaGobj *sfRaPlayer __asm__("gObjPlayer");
    extern int32_t gPlayerOffset;
    extern int16_t sfRaLevel __asm__("gSysInfo");
    extern int32_t sfRaWeapon __asm__("gCurrentWeapon");
    extern SfRaWeapon sfRaWeaponInfo[] __asm__("gWeaponInfo");
    extern uint8_t sfRaInSector(void *anim) __asm__("EGSDisplayHMDInActiveSector");
    extern void NPCSurrender(uint8_t *gobj);
    extern int32_t npcRequestKneelRelease(uint8_t *obj);
    extern void npcRequestKneel(uint8_t *obj);
    extern void NPCPlayRandXA(uint8_t *obj, int32_t kind);
    extern int rand(void);
#define obj ((SfRaGobj *)obj_view)
#define SF_RA_TYPE(id) ((id) != 666 ? sfRaModels[SF_RA_REC(id)->model].type : 666)
#define SF_RA_WB(r) (*(uint8_t *)&(r)->flags36)
#define SF_RA_ARMED(r) (SF_RA_WB(r) != 0 || ((r)->flags36 & 0x3000) == 0x1000 || ((r)->flags36 & 0x3000) == 0x2000)
#define SF_RA_NPC_WEAPON(r) (SF_RA_WB(r) != 0 ? SF_RA_WB(r) : ((r)->flags36 & 0x3000) != 0x1000 ? (((r)->flags36 & 0x3000) == 0x2000 ? 0x14 : 0) : 0x13)
    SfRaNpc *npc = obj->npc;
    SfRaRec *rec;
    SfRaRec *info;
    int32_t r;
    int32_t id;

    if (SF_RA_TYPE(obj->id) == 0x5C) {
        return;
    }
    if (!sfRaInSector(obj->anim)) {
        return;
    }
    if (!(obj->target->flags & 8)) {
        return;
    }
    if (sfRaLevel == 13 && obj->npc->b82 >= 3) {
        return;
    }
    if (++npc->count <= 20) {
        return;
    }
    if (obj->id != 666 && sfRaModels[(rec = SF_RA_REC(obj->id))->model].type == 101) {
        if (!(npc->flags & 0x100)) {
            return;
        }
        if (SF_RA_ARMED(rec)) {
            return;
        }
        if (sfRaPlayer->target->id != obj->id) {
            return;
        }
        if (sfRaPlayer->target->threat < 51) {
            return;
        }
        NPCSurrender(obj_view);
        return;
    }
    info = SF_RA_REC(obj->id);
    if (!SF_RA_ARMED(info) && npc->nameMsgId < 2) {
        if (obj->npc->flags & 0x80000) {
            return;
        }
        obj->npc->flags |= 0x80000;
        NPCSurrender(obj_view);
        return;
    }
    if (npc->count <= 60) {
        return;
    }
    if (obj->npc->flags & 0x80000) {
        return;
    }
    if (npc->flags & 0x400) {
        return;
    }
    if (npc->mode) {
        return;
    }
    r = rand() & 7;
    if (r < 4) {
        if (((SfRaCas *)obj->cas)->active == 2) {
            npcRequestKneelRelease(obj_view);
        } else {
            npcRequestKneel(obj_view);
        }
    }
    if (r < 6) {
        if (sfRaLevel == 14) {
            SfRaTarget *target = obj->target;

            if (target->id != gPlayerOffset && target->threat <= 0 && !(*(uint32_t *)sfRaPlayer->cas & 0x200000)) {
                target->id = gPlayerOffset;
                npc->flags |= 0x100000;
            }
        }
        NPCPlayRandXA(obj_view, 5);
        npc->count = 0;
        return;
    }
    info = SF_RA_REC(obj->id);
    if (SF_RA_ARMED(info) && (obj->target->flags & 8) && npc->b75 != 1 && (npc->flags & 0x2001) == 0x2000) {
        id = obj->id;
        npc->mode = !((sfRaWeaponInfo[id != gPlayerOffset ? SF_RA_NPC_WEAPON(SF_RA_REC(id)) : sfRaWeapon].w12 >> 8) & 7) ? 1 : 3;
        npc->b76 = 0;
        npc->flags |= 0x10000000;
    }
    npc->count = 0;
#undef obj
#undef SF_RA_REC
#undef SF_RA_TYPE
#undef SF_RA_WB
#undef SF_RA_ARMED
#undef SF_RA_NPC_WEAPON
}
#endif

/* 0x8005FD4C: NPCTryToDeactivate (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). Picks the least important active NPC to deactivate (generated NPCs first, then ones outside the active display sector, dead or idle ones), skipping the player's target, level-specific NPCs and NPCs attached to a type-28 parent; when none qualifies it flags the requested object instead. Rate-limited against the last deactivation and the last NPC generator spawn. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void NPCTryToDeactivate(int32_t force, int32_t id2)
{
    typedef struct SfTdRec { int32_t model; uint8_t pad4[44]; int32_t parent; struct SfTdGobj *runtime; uint8_t pad56[20]; } SfTdRec;
    typedef struct SfTdModel { int16_t type; int16_t pad2; int32_t w4, w8, w12, w16; } SfTdModel;
    typedef struct SfTdNpc { uint8_t pad0[32]; uint32_t flags; uint8_t pad36[8]; int16_t base; uint8_t pad46[19]; uint8_t b65; } SfTdNpc;
    typedef struct SfTdAnim { uint8_t pad0[8]; uint8_t flags; } SfTdAnim;
    typedef struct SfTdHealth { uint8_t pad0[8]; int16_t health; } SfTdHealth;
    typedef struct SfTdGobj { int16_t h0; int16_t id; int32_t w4; SfTdAnim *anim; int32_t w12; void *cas; int16_t *target; SfTdHealth *hp; SfTdNpc *npc; int16_t pad32; uint8_t state; uint8_t flags23; } SfTdGobj;
    extern SfTdRec *sfTdInfo __asm__("gameObjectsInfo");
    extern SfTdModel *sfTdModels __asm__("gameObjectsModelInfo");
    extern SfTdGobj *sfTdPlayer __asm__("gObjPlayer");
    extern uint32_t gExeTick;
    extern int32_t npcList[];
    extern int16_t getNPCIndex;
    extern uint32_t SfWord_801167AC;
    extern int16_t SfHalf_80116B44;
    extern int16_t NPCPopRemoveID;
    extern int16_t SfNpcGenLastId;
    extern uint32_t SfNpcGenLastTick;
    extern int16_t gLevelSpecificNpcID;
    extern int16_t gLevelSpecificNpcID2;
    extern uint8_t sfTdInSector(SfTdAnim *anim) __asm__("EGSDisplayHMDInActiveSector");
    extern int32_t NPCDeactivateGenerated(SfTdGobj *obj);
#define SF_TD_TYPE(i) ((i) != 666 ? sfTdModels[sfTdInfo[i].model].type : 666)
    auto inline uint8_t sfTdParentIs(SfTdGobj *o, int32_t t)
    {
        int32_t p = sfTdInfo[o->id].parent;

        return p != -1 && p != 666 && sfTdModels[sfTdInfo[p].model].type == t;
    }
    int32_t best = 0;
    int32_t target = *sfTdPlayer->target;
    SfTdGobj *victim = NULL;
    int32_t id;
    int32_t i;
    int32_t type;
    int32_t score;
    SfTdGobj *obj;
    SfTdNpc *npc;

    if (gExeTick - SfWord_801167AC < 6) {
        return;
    }
    if (SfNpcGenLastId >= 0 && gExeTick - SfNpcGenLastTick < 21) {
        return;
    }
    getNPCIndex = 0;
    {
        int32_t j;

        for (j = 0; j < 6; j++) {
            id = npcList[j];
            if (id >= 0) {
                getNPCIndex = j + 1;
                break;
            }
        }
    }
    while (id >= 0) {
        type = SF_TD_TYPE(id);
        obj = sfTdInfo[id].runtime;
        npc = obj->npc;
        if (type != 0x65 && type != 0x5C && type != 3 && !sfTdParentIs(obj, 0x1C) && !(obj->flags23 & 1)
            && id != gLevelSpecificNpcID && id != gLevelSpecificNpcID2
            && (force || (npc->flags & 0x20)
                || (obj->hp->health == -1 && obj->state != 8 && !(obj->anim->flags & 0x40))
                || !sfTdInSector(obj->anim))
            && id != target) {
            score = npc->base;
            if (npc->flags & 0x20) {
                score += 100;
            }
            if (!sfTdInSector(obj->anim)) {
                score += 1000000;
            } else {
                if (obj->state != 8 && !(obj->anim->flags & 0x40)) {
                    score += 100000;
                }
                if (obj->hp->health == -1) {
                    score += 10000;
                }
                if (!(npc->flags & 0x100)) {
                    score += 1000;
                }
            }
            if (best < score) {
                best = score;
                victim = obj;
            }
        }
        id = -1;
        for (i = getNPCIndex; i < 6; i++) {
            id = npcList[i];
            if (id >= 0) {
                getNPCIndex = i + 1;
                break;
            }
        }
    }
    if (victim != NULL) {
        victim->npc->b65 = 0;
        if (victim->npc->flags & 0x20) {
            if (!NPCDeactivateGenerated(victim)) {
                return;
            }
        } else {
            victim->flags23 |= 2;
        }
        SfHalf_80116B44 = id2;
        NPCPopRemoveID = victim->id;
        SfWord_801167AC = gExeTick;
        return;
    }
    {
        int32_t type2 = SF_TD_TYPE(id2);
        SfTdGobj *gobj = sfTdInfo[id2].runtime;

        if (type2 != 0x65 && type2 != 0x5C && type2 != 3 && !sfTdParentIs(gobj, 0x1C) && !(gobj->npc->flags & 8)
            && !(gobj->flags23 & 1) && id2 != gLevelSpecificNpcID && id2 != gLevelSpecificNpcID2) {
            gobj->flags23 |= 2;
        }
    }
}
#endif

/* 0x8005D5B0: NPCIQ (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). Per-frame NPC awareness update: refreshes move mode, handles player sightings and the invisibility cheat, steps the awareness level (unaware, suspicious, alert) with its countdown, releases kneeling NPCs that should stand, runs the shooting logic, and arms the 40-frame reaction to a nearby or audible player when the NPC can act on it. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void NPCIQ(struct SfIqGobj *obj)
{
    typedef struct SfIqHealth { uint8_t pad0[8]; int16_t health; } SfIqHealth;
    typedef struct SfIqRt { uint8_t pad0[24]; SfIqHealth *hp; } SfIqRt;
    typedef struct SfIqRec { int32_t model; uint8_t pad4[32]; union { uint32_t w; uint8_t b; } u36; uint8_t pad40[8]; int32_t parent; SfIqRt *runtime; uint8_t pad56[20]; } SfIqRec;
    typedef struct SfIqModel { int16_t type; int16_t pad2; int32_t w4, w8, w12, w16; } SfIqModel;
    typedef struct SfIqNpc { uint8_t pad0[32]; uint32_t flags; uint8_t pad36[8]; int16_t s44; uint8_t pad46[6]; int16_t s52; int16_t s54; uint8_t pad56[4]; int32_t w60; uint8_t pad64; uint8_t b65; uint8_t pad66; uint8_t b67; uint8_t b68; uint8_t pad69[2]; uint8_t b71; uint8_t b72; uint8_t pad73[2]; uint8_t b75; uint8_t b76; uint8_t pad77[7]; uint8_t b84; } SfIqNpc;
    typedef struct SfIqAnim { uint8_t pad0[8]; uint8_t flags; } SfIqAnim;
    typedef struct SfIqCas { uint8_t pad0[4]; uint32_t flags; uint8_t pad8[80]; int16_t s88; uint8_t pad90[122]; int32_t w212; } SfIqCas;
    typedef struct SfIqW16 { uint32_t flags; } SfIqW16;
    typedef struct SfIqGobj { int16_t h0; int16_t id; int32_t w4; SfIqAnim *anim; int32_t w12; SfIqW16 *w16; SfIqCas *cas; SfIqRt *hp; SfIqNpc *npc; } SfIqGobj;
    extern SfIqRec *sfIqInfo __asm__("gameObjectsInfo");
    extern SfIqModel *sfIqModels __asm__("gameObjectsModelInfo");
    extern int32_t gPlayerOffset;
    extern int16_t SfNpcStrafeGobjId;
    extern uint8_t npcPCInvisibleFlag;
    extern int16_t SfInt16_80116A22;
    extern uint8_t SfByte_8011691C;
    extern int32_t sfIqPcPos[] __asm__("pcPos");
    extern int32_t sfIqViewOrigin[] __asm__("SfNpcViewOrigin");
    extern void sfIqMoveMode(SfIqGobj *obj) __asm__("NPCGetMoveMode");
    extern void sfIqSetAware(SfIqGobj *obj, int32_t level, int32_t mode, int32_t force) __asm__("NPCSetAwarenessLevel");
    extern void sfIqSighting(SfIqGobj *obj) __asm__("NPCRecordPlayerSighting");
    extern void sfIqKneelRelease(SfIqGobj *obj) __asm__("npcRequestKneelRelease");
    extern void sfIqSetLOS(SfIqGobj *obj, int32_t seen, int32_t arg) __asm__("NPCSetLOSFirstSeen");
    extern void sfIqShoot(SfIqGobj *obj, int32_t arg) __asm__("doShootingLogic");
    extern int32_t sfIqFuzzy(int32_t *a, int32_t *b, int32_t *out) __asm__("EGSGeometry_GetFuzzyDistancePoint2Point");
    extern void sfIqCas(int32_t id, int32_t action) __asm__("CASRequestAction");
#define SF_IQ_ALERT() \
    if (npc->b67 != npc->b68 && !(npc->flags & 0x08000000)) npc->flags |= 0x200000
    SfIqNpc *npc = obj->npc;
    uint32_t flags = npc->flags;
    int32_t sawPlayer;
    SfIqRec *rec;
    uint8_t b71;
    int32_t dist;

    if (!(flags & 0x400))
        sfIqMoveMode(obj);
    if (obj->id != 666 && sfIqModels[sfIqInfo[obj->id].model].type == 2) {
        sfIqSetAware(obj, 2, 0, 0);
        SfNpcStrafeGobjId = obj->id;
    }
    sawPlayer = flags & 0x100;
    if (npcPCInvisibleFlag) {
        sawPlayer = 0;
        npc->s54 = 0;
        npc->flags &= ~0x100;
    }
    if (npc->s54 > 0) {
        if (npc->b72 == 0) {
            sfIqSetAware(obj, 2, 0, 1);
            SF_IQ_ALERT();
        } else if (npc->b72 == 1) {
            sfIqSetAware(obj, 2, 0, 0);
        } else {
            sfIqSighting(obj);
        }
    }
    if (npc->b72 == 0 && sawPlayer) {
        sfIqSetAware(obj, 2, 0, 1);
        SF_IQ_ALERT();
    }
    if (npc->b72 == 1) {
        if (sawPlayer) {
            sfIqSetAware(obj, 2, 0, 1);
            SF_IQ_ALERT();
        } else if (--npc->s52 <= 0 && !(flags & 0x400)) {
            sfIqSighting(obj);
            if (flags & 0x4000) {
                sfIqSetAware(obj, 2, 1, 0);
                npc->flags &= ~0x4000;
            }
        }
    }
    if (npc->b72 == 2) {
        if (npc->flags & 0x20000000) {
            if (obj->npc->flags & 0x80000) {
                int32_t t = obj->cas->w212;

                if (SfInt16_80116A22 < (t & ~0xC000) || (t & 0x8000)) {
                    obj->npc->flags &= ~0x80000;
                    npc->b65 = 0;
                    sfIqKneelRelease(obj);
                    npc->b65 = 127;
                    npc->b76 = 0;
                }
            }
        } else if (obj->cas->flags & 8) {
            if (--npc->s52 <= 0 && !(flags & 0x400))
                sfIqSetAware(obj, 1, 0, 0);
        } else if (sawPlayer && (obj->anim->flags & 0x40)) {
            sfIqSetLOS(obj, 1, 1);
        }
        if (!(flags & 0x8000))
            sfIqShoot(obj, obj->cas->s88);
    }
    npc->s54 = 0;
    if (npc->b84)
        return;
    npc->flags &= ~0x40000;
    if (flags & 0x40000000) {
        if (npc->b72 == 0)
            sfIqSetAware(obj, 2, 0, 1);
        sfIqFuzzy(sfIqPcPos, sfIqViewOrigin, &dist);
        if (dist < 512) {
            npc->b84 = 40;
            npc->flags |= 0x40000;
        }
    }
    npc->flags &= ~0x40000000;
    if (npc->flags & 0x40000)
        return;
    if (npc->b72 == 0 || (npc->flags & 0x400) || (flags & 0x800) || (npc->flags & 0x08000000))
        return;
    if (SfByte_8011691C || !(flags & 0x100))
        return;
    if (!sfIqInfo[obj->id].u36.b && (sfIqInfo[obj->id].u36.w & 0x3000) != 0x1000 && (sfIqInfo[obj->id].u36.w & 0x3000) != 0x2000)
        return;
    b71 = npc->b71;
    if (b71 <= 50 || npc->b75 == 1)
        return;
    if (obj->cas->s88 < 80 && (npc->flags & 0x2000) && npc->s44 >= (100 - b71) * 32)
        return;
    if (sfIqInfo[gPlayerOffset].runtime->hp->health <= 0)
        return;
    if (!(npc->flags & 0x40000) && (obj->w16->flags & 8) && obj->npc->w60 == 0) {
        sfIqCas(obj->id, 76);
        npc->w60 = 76;
    }
    npc->b84 = 40;
    npc->flags |= 0x40000;
#undef SF_IQ_ALERT
}
#endif

/* 0x8005C9E4: initPointAction (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). Starts the scripted action for an NPC's current path point (kneel-and-shoot, roll, strafe, grenade, flip switch, open door, look, disarm bomb), including the surrender check, grenade weapon swap and bomb-disarm message, then primes the NPC from the chosen action script and calls doPointAction. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void initPointAction(struct SfPaPath *path, struct SfPaGobj *obj, int32_t kind)
{
    typedef struct SfPaPath { uint8_t pad0[6]; uint16_t flags; uint8_t pad8[4]; } SfPaPath;
    typedef struct SfPaScript { int16_t kind; uint16_t duration; uint8_t pad4[2]; uint16_t moveMode; int16_t shoot; } SfPaScript;
    typedef struct SfPaHealth { uint8_t pad0[8]; int16_t health; } SfPaHealth;
    typedef struct SfPaRt { uint8_t pad0; uint8_t flags1; uint8_t pad2[22]; SfPaHealth *hp; } SfPaRt;
    typedef struct SfPaRec { int32_t model; uint8_t pad4[32]; union { uint32_t w; uint8_t b; } u36; uint8_t pad40[8]; int32_t parent; SfPaRt *runtime; uint8_t pad56[20]; } SfPaRec;
    typedef struct SfPaModel { int16_t type; int16_t pad2; int32_t w4, w8, w12, w16; } SfPaModel;
    typedef struct SfPaNpc { uint8_t pad0[32]; uint32_t flags; uint8_t pad36[4]; SfPaScript *script; uint8_t pad44[4]; int16_t s48; uint8_t pad50[15]; uint8_t b65; uint8_t b66; uint8_t b67; uint8_t pad68[2]; uint8_t b70; uint8_t pad71; uint8_t b72; uint8_t b73; } SfPaNpc;
    typedef struct SfPaCas { int16_t id; uint8_t pad2[86]; int16_t s88; } SfPaCas;
    typedef struct SfPaGobj { int16_t h0; int16_t id; uint8_t pad4[16]; SfPaCas *cas; void *hp; SfPaNpc *npc; uint8_t pad32[3]; uint8_t flags23; } SfPaGobj;
    extern SfPaRec *sfPaInfo __asm__("gameObjectsInfo");
    extern SfPaModel *sfPaModels __asm__("gameObjectsModelInfo");
    extern SfPaGobj *sfPaPlayer __asm__("gObjPlayer");
    extern int32_t gPlayerOffset;
    extern uint8_t *SfNpcGrenadeGobjs[];
    extern int16_t SfNpcStrafeGobjId;
    extern int16_t SfInt16_801167A0;
    extern int16_t npcGrenadeThrowerID;
    extern uint16_t SfHalf_80116926;
    extern int16_t gSysInfo[];
    extern SfPaScript kneelStandShoot[], kneelRollShootRoll[], strafeOutStrafeBack[], look[], openDoor[], flipSwitch[], disarmBomb[], grenade[];
    extern void sfPaPost(int32_t a, int32_t b, int32_t c, int32_t d, int32_t e, int32_t f, int32_t g, int32_t h) __asm__("SysPostMessage");
    extern void sfPaXA(int32_t id, SfPaGobj *obj, int32_t c) __asm__("SysPlayXA");
    extern void sfPaBox(SfPaGobj *obj, int32_t a, int32_t b, int32_t c, int32_t d) __asm__("CobjAddCollisionBoxGobj");
    extern void sfPaSurrender(SfPaGobj *obj) __asm__("NPCSurrender");
    extern int32_t sfPaGrenadeLink(SfPaGobj *obj) __asm__("NPCGetGrenadeLink");
    extern void sfPaKneelRelease(SfPaGobj *obj) __asm__("npcRequestKneelRelease");
    extern void sfPaDo(SfPaGobj *obj, int32_t kind) __asm__("doPointAction");
#define SF_PA_TYPE(i) sfPaModels[sfPaInfo[i].model].type
    SfPaNpc *npc = obj->npc;
    uint32_t flags = npc->flags;
    int32_t action;
    int32_t ref;
    SfPaRt *bomb;

    npc->flags = flags | 0x800;
    action = path[npc->b67].flags & 0xF;
    if ((action == 0 && (action = kind) == 0) || sfPaInfo[gPlayerOffset].runtime->hp->health <= 0)
        goto none;
    npc->flags = flags | 0xC00;
    if (npc->b72 == 0 || action == kind) {
        if (action != 4) {
            if (action != 6) {
                npc->flags &= ~0x400;
                return;
            }
            npc->script = look;
        } else {
            if (!(npc->flags & 8))
                goto flip;
            ref = sfPaInfo[obj->id].parent;
            bomb = sfPaInfo[ref].runtime;
            if (bomb == NULL || (bomb->flags1 & 0x80))
                goto skip;
            npc->script = disarmBomb;
            sfPaPost(20, 3, obj->id, ref, 0, 0, 0, 0);
            obj->flags23 &= ~1;
            npc->flags &= ~8;
            sfPaXA((obj->id & 3) + 378, obj, 0);
            if (!(npc->flags & 0x20000)) {
                sfPaBox(obj, 1, 0, 1, 1);
                npc->flags |= 0x20000;
            }
        }
    } else {
        switch (action) {
        case 1:
            if (obj->id != 666 && SF_PA_TYPE(obj->id) == 101 && !sfPaInfo[obj->id].u36.b
                && (sfPaInfo[obj->id].u36.w & 0x3000) != 0x1000 && (sfPaInfo[obj->id].u36.w & 0x3000) != 0x2000
                && sfPaPlayer->cas->id == obj->id && sfPaPlayer->cas->s88 > 50) {
                sfPaSurrender(obj);
                goto skip;
            }
            npc->script = kneelStandShoot;
            break;
        case 2:
            if (npc->b72 == 0 || (npc->flags & 0x100))
                goto skip;
            npc->script = kneelRollShootRoll;
            npc->b73 = npc->b67;
            break;
        case 7:
            if (npc->b72 == 0 || (npc->flags & 0x100) || SfInt16_801167A0 >= 0)
                goto skip;
            npc->script = strafeOutStrafeBack;
            npc->b73 = npc->b67;
            sfPaKneelRelease(obj);
            SfNpcStrafeGobjId = obj->id;
            SfInt16_801167A0 = obj->id;
            break;
        case 3:
            if (npc->b72 != 2 || !*SfNpcGrenadeGobjs[1] || sfPaGrenadeLink(obj) < 0)
                goto skip;
            npcGrenadeThrowerID = obj->id;
            npc->b65 = 0;
            if (!(sfPaInfo[obj->id].u36.b ? sfPaInfo[obj->id].u36.b == 19 : (sfPaInfo[obj->id].u36.w & 0x3000) == 0x1000)
                && !(sfPaInfo[obj->id].u36.b ? sfPaInfo[obj->id].u36.b == 20 : (sfPaInfo[obj->id].u36.w & 0x3000) != 0x1000 && (sfPaInfo[obj->id].u36.w & 0x3000) == 0x2000)) {
                SfHalf_80116926 = sfPaInfo[obj->id].u36.b;
                sfPaInfo[obj->id].u36.b = (sfPaInfo[obj->id].u36.w & 0x3000) != 0x2000 ? 19 : 20;
            }
            npc->script = grenade;
            break;
        skip:
            npc->flags &= ~0x400;
            break;
        case 4:
            if (gSysInfo[0] == 13 && obj->id != 666 && SF_PA_TYPE(obj->id) == 101) {
                npc->flags &= ~0x400;
                obj->npc->flags |= 0x80000;
                break;
            }
        flip:
            npc->script = flipSwitch;
            break;
        case 5:
            npc->script = openDoor;
            break;
        default:
        none:
            npc->flags &= ~0x400;
            return;
        }
    }
    if (npc->flags & 0x400) {
        npc->flags &= ~0x800;
        npc->b66 = 0;
        npc->s48 = npc->script->duration;
        npc->b70 = npc->script->moveMode;
        if (npc->script->shoot)
            npc->flags |= 0x8000;
        else
            npc->flags &= ~0x8000;
        sfPaDo(obj, npc->script->kind);
    }
#undef SF_PA_TYPE
}
#endif

/* 0x80062220: NPCAimAll (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). Per-frame NPC aim update: drops back to the default CAS action when the NPC has gone idle or holds a weapon that cannot aim; otherwise, for the strafe leader (optionally retargeting a hostage) or an alerted NPC, checks that it is armed and its target is visible, then aims at the target's frame or the line-of-sight override position. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void NPCAimAll(struct SfNaGobj *obj)
{
    typedef struct SfNaVec { int32_t x, y, z; } SfNaVec;
    typedef struct SfNaFrame { uint8_t pad0[20]; int32_t x, y, z; } SfNaFrame;
    typedef struct SfNaAnim { uint8_t pad0[12]; SfNaFrame *frame; uint8_t pad16[8]; SfNaFrame **frames; } SfNaAnim;
    typedef struct SfNaNpc { uint8_t pad0[16]; SfNaVec lastSeen; uint8_t pad28[4]; uint32_t flags; uint8_t pad36[36]; uint8_t b72; } SfNaNpc;
    typedef struct SfNaCas { int16_t id; int16_t pad2; uint32_t flags; uint8_t pad8[80]; int16_t s88; uint8_t pad90[74]; uint32_t w164; } SfNaCas;
    typedef struct SfNaW16 { uint32_t flags; } SfNaW16;
    typedef struct SfNaGobj { int16_t h0; int16_t id; int32_t w4; SfNaAnim *anim; int32_t w12; SfNaW16 *w16; SfNaCas *cas; void *hp; SfNaNpc *npc; uint8_t pad32[2]; uint8_t state; } SfNaGobj;
    typedef struct SfNaRec { int32_t model; uint8_t pad4[32]; union { uint32_t w; uint8_t b; } u36; uint8_t pad40[12]; SfNaGobj *runtime; uint8_t pad56[20]; } SfNaRec;
    typedef struct SfNaWeapon { uint8_t pad0[12]; uint32_t w12; uint8_t pad16[16]; } SfNaWeapon;
    typedef struct SfNaLos { SfNaVec pos; int32_t active; } SfNaLos;
    extern SfNaRec *sfNaInfo __asm__("gameObjectsInfo");
    extern int32_t gPlayerOffset;
    extern uint32_t gExeTick;
    extern int32_t gCurrentWeapon;
    extern int16_t SfNpcStrafeGobjId;
    extern SfNaLos mLosOverride;
    extern SfNaWeapon sfNaWeapons[] __asm__("gWeaponInfo");
    extern int32_t sfNaHostage(int32_t id, int32_t arg) __asm__("NPCPickHostageTarget");
    extern void sfNaAim(SfNaGobj *obj, SfNaVec *pos, int32_t a, int32_t b) __asm__("AnimateGobjRequestAim");
    extern void sfNaCas(int32_t id, int32_t action) __asm__("CASRequestAction");
#define SF_NA_WEAPON(r) ((r).u36.b ? (r).u36.b : ((r).u36.w & 0x3000) == 0x1000 ? 19 : ((r).u36.w & 0x3000) == 0x2000 ? 20 : 0)
#define SF_NA_UNARMED(i) (!sfNaInfo[i].u36.b && (sfNaInfo[i].u36.w & 0x3000) != 0x1000 && (sfNaInfo[i].u36.w & 0x3000) != 0x2000)
#define SF_NA_POS() \
    if (tid == gPlayerOffset && mLosOverride.active) { \
        pos.x = mLosOverride.pos.x; \
        pos.y = mLosOverride.pos.y; \
        pos.z = mLosOverride.pos.z; \
    } else if (t->state == 1 || t->state == 2) { \
        pos.x = (*t->anim->frames)->x; \
        pos.y = (*t->anim->frames)->y; \
        pos.z = (*t->anim->frames)->z; \
        pos.y = -pos.y - 8; \
    } else { \
        pos.x = t->anim->frame->x; \
        pos.y = t->anim->frame->y; \
        pos.z = t->anim->frame->z; \
        pos.y = -pos.y; \
    }
    int32_t tid = obj->cas->id;
    SfNaVec pos;
    SfNaGobj *t;

    if (!(obj->w16->flags & 0x100) || obj->w16 == NULL)
        return;
    if (!(obj->npc->flags & 0x10)) {
        if (obj->cas->s88 <= 0 && !(obj->npc->flags & 0x10000000) && gExeTick - obj->cas->w164 >= 40)
            goto refuse;
        if (((sfNaWeapons[SF_NA_WEAPON(sfNaInfo[obj->id])].w12 >> 3) & 7) == 2 && !(obj->npc->flags & 0x2000))
            goto refuse;
    }
    if (SfNpcStrafeGobjId == obj->id) {
        if (obj->w16->flags & 0x400)
            return;
        if (obj->id != gPlayerOffset) {
            if (SF_NA_UNARMED(obj->id))
                return;
        } else if (!gCurrentWeapon) {
            return;
        }
        if (obj->npc->flags & 0x10) {
            int32_t h = sfNaHostage(SfNpcStrafeGobjId, 0);

            if (h >= 0) {
                tid = h;
                obj->cas->id = h;
            }
        }
        if (tid < 0)
            return;
        t = sfNaInfo[tid].runtime;
        if (!t->anim || (t->npc && !(t->npc->flags & 0x200)))
            return;
        SF_NA_POS();
        sfNaAim(obj, &pos, 1, 0);
    } else if (obj->npc->b72 == 2 && tid >= 0) {
        if (obj->id != gPlayerOffset) {
            if (!SF_NA_UNARMED(obj->id))
                goto armed;
            return;
        }
        if (!gCurrentWeapon)
            return;
    armed:
        t = sfNaInfo[tid].runtime;
        if (!t->anim || (t->npc && !(t->npc->flags & 0x200)))
            return;
        SF_NA_POS();
        if ((obj->cas->flags & 2) || tid != gPlayerOffset)
            sfNaAim(obj, &pos, 1, 1);
        else
            sfNaAim(obj, &obj->npc->lastSeen, 1, 1);
    }
    return;
refuse:
    if (!(obj->npc->flags & 0x20000000) && (!(obj->npc->flags & 1) || obj->cas->id < 0))
        sfNaCas(obj->id, 45);
#undef SF_NA_POS
#undef SF_NA_UNARMED
#undef SF_NA_WEAPON
}
#endif

/* 0x80061874: NPCObjDispatch (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). NPC object message handler: creates the NPC record on spawn, runs scripted actions and damage on the scratchpad stack, handles surrender requests from the player, activation and deactivation, bomb-hostage rearming, interaction use, and saving and restoring NPC state (generator, path and awareness). Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void NPCObjDispatch(struct SfNoMsg *msg)
{
    typedef struct SfNoMsg { uint16_t id; int16_t pad2; int32_t from; int32_t to; int32_t *save; uint8_t *state; } SfNoMsg;
    typedef struct SfNoFrame { uint8_t pad0[12]; void *frame; } SfNoFrame;
    typedef struct SfNoState { uint8_t pad0[8]; uint8_t mode; } SfNoState;
    typedef struct SfNoHealth { uint8_t pad0[8]; int16_t health; } SfNoHealth;
    typedef struct SfNoNpc { uint8_t pad0[32]; uint32_t flags; uint8_t pad36[14]; int16_t baseY; uint8_t pad52[15]; uint8_t curPoint; uint8_t pad68[4]; uint8_t awareness; uint8_t pad73[15]; } SfNoNpc;
    typedef struct SfNoGobj { uint8_t flags0; uint8_t flags1; int16_t id; int32_t w4; SfNoFrame *anim; int32_t w12; SfNoState *state; void *cas; SfNoHealth *health; SfNoNpc *npc; uint8_t b32; uint8_t b33; uint8_t b34; uint8_t b35; } SfNoGobj;
    typedef struct SfNoRec { int32_t model; uint8_t pad4[32]; union { uint32_t w; uint8_t b; } u36; uint8_t pad40[8]; int32_t refId; SfNoGobj *runtime; uint8_t pad56[20]; } SfNoRec;
    typedef struct SfNoModel { int16_t type; uint8_t pad2[18]; } SfNoModel;
    typedef struct SfNoGen { uint8_t gen, path, variant; } SfNoGen;
    extern SfNoRec *sfNoInfo __asm__("gameObjectsInfo");
    extern SfNoModel *sfNoModels __asm__("gameObjectsModelInfo");
    extern int32_t gPlayerOffset;
    extern void (*sfNoInteract)(int32_t id) __asm__("gObjectInteractionCallback");
    extern uint16_t sfNoLevel __asm__("gSysInfo");
    extern int16_t sfNoDamageFrom __asm__("D_8011690C");
    extern int16_t sfNoGenBase __asm__("SfHalf_801168C4");
    extern SfNoGen sfNoGen[] __asm__("SfData_8012D688");
    extern uint8_t iAnimationArray[];
    extern char SfNpcSourceFile[];
    extern void sfNoAnimInit(int32_t id, void *anims) __asm__("SfOvlEntry_8014C94C");
    extern void *EGSMemMalloc(int32_t size);
    extern void sfNoMatrix(int32_t id, SfGteMatrix *m) __asm__("LevelGetGameObjectMatrix");
    extern void sfNoSetMatrix(void *frame, int32_t a, SfGteMatrix *m) __asm__("EGSFrameSetMatrix");
    extern void sfNoInit(SfNoGobj *obj) __asm__("NPCGobjInit");
    extern void sfNoSurrender(SfNoGobj *obj) __asm__("NPCSurrender");
    extern void sfNoCas(int32_t id, int32_t action) __asm__("CASRequestAction");
    extern void sfNoUse(int32_t id) __asm__("UseObject");
    extern void sfNoRestore(int32_t id, int32_t point, int32_t save, int32_t awareness) __asm__("NPCRestore");
#define SF_NO_TYPE(i) ((i) == 666 ? 666 : sfNoModels[sfNoInfo[i].model].type)
    SfNoGobj *obj = sfNoInfo[msg->to].runtime;
    SfNoNpc *npc;
    SfNoHealth *health;
    SfNoGobj *ref;
    SfGteMatrix m;
    int32_t save;
    int32_t refId;
    int32_t type;

    switch (msg->id) {
    case 2:
        if (obj->npc == NULL) {
            sfNoAnimInit(obj->id, iAnimationArray);
            npc = EGSMemMalloc(88);
            if (npc == NULL)
                EGSDebugAssert(1, 0, SfNpcSourceFile, SF_NPC_DISPATCH_LINE);
            obj->npc = npc;
            sfNoMatrix(obj->id, &m);
            npc->baseY = m.t[1];
            sfNoSetMatrix(obj->anim->frame, 0, &m);
            obj->b32 |= 0x40;
            sfNoInit(obj);
            obj->b33 = 0;
        }
        obj->w4 = -1;
        break;
    case 10:
        if (!(obj->b35 & 2))
            SF_SPAD_CALL1(NPCDoAction, obj);
        obj->npc->flags &= ~0x10000;
        break;
    case 13:
        sfNoDamageFrom = msg->from;
        SF_SPAD_CALL1(NPCDoDamage, obj);
        break;
    case 26:
        if (msg->from == gPlayerOffset) {
            if (obj->id == 666 || sfNoModels[sfNoInfo[obj->id].model].type != 101 || sfNoInfo[obj->id].u36.b
                || (sfNoInfo[obj->id].u36.w & 0x3000) == 0x1000 || (sfNoInfo[obj->id].u36.w & 0x3000) == 0x2000) {
                if (!(obj->npc->flags & 2))
                    obj->npc->flags |= 0x40000000;
            } else {
                sfNoSurrender(obj);
            }
        }
        break;
    case 5:
        SF_SPAD_CALL1(NPCDeactivate, (uint16_t)obj->id);
        break;
    case 6:
        SF_SPAD_CALL1(NPCActivate, (uint16_t)obj->id);
        if (obj->state->mode == 10)
            sfNoCas(obj->id, 63);
        sfNoCas(obj->id, 5);
        break;
    case 18:
        if (obj->health->health > 0 && SF_NO_TYPE(obj->id) != 92) {
            refId = sfNoInfo[obj->id].refId;
            if (refId >= 0 && (ref = sfNoInfo[refId].runtime) != NULL) {
                type = SF_NO_TYPE(ref->id);
                if (type == 46 && (ref->flags1 & 0x80))
                    break;
            }
            obj->b35 &= ~2;
        }
        break;
    case 20:
    case 39:
        if (!(obj->flags0 & 0x20)) {
            obj->flags0 |= 0x20;
            sfNoInteract(obj->id);
            sfNoUse(obj->id);
        }
        break;
    case 41:
        save = 0;
        if (SF_NO_TYPE(obj->id) == 92 && (uint16_t)(sfNoLevel - 11) < 2 && (obj->flags0 & 0x20)) {
            obj->health->health = -1;
            save = 128;
            *msg->save = save;
            *(int16_t *)msg->state = 0;
            break;
        }
        health = obj->health;
        if (health->health <= 0 || obj->npc->curPoint == 255)
            break;
        if (obj->b35 & 2) {
            health->health = -1;
        } else {
            save = obj->npc->flags;
            save |= 0x40;
            if (obj->flags0 & 0x20)
                save |= 0x80;
            else
                save &= ~0x80;
            if (save & 0x20) {
                if (save & 0x200) {
                    int32_t slot = obj->id - sfNoGenBase;

                    save = (save & 0xFF) | (sfNoGen[slot].gen << 8) | (sfNoGen[slot].path << 16) | (sfNoGen[slot].variant << 24);
                } else {
                    save = 0;
                }
            }
            *msg->save = save;
            *(int16_t *)msg->state = obj->npc->awareness | (obj->npc->curPoint << 8);
        }
        if ((obj->npc->flags & 0x20) && save == 0)
            obj->health->health = -1;
        break;
    case 42: {
        int32_t saved = *msg->save;

        if (saved != 0) {
            sfNoRestore(obj->id, msg->state[0], saved, msg->state[1]);
        } else if (obj->health->health <= 0) {
            obj->health->health = -1;
            obj->b35 |= 2;
        }
        break;
    }
    }
#undef SF_NO_TYPE
}
#endif

/* 0x8006090C: NPCKill (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). NPC death handler: plays the death sound, clears line-of-sight state and requests the death CAS action, ends any burst; then, when the NPC stands on a path, either drops it to a linked ledge point (kind 7) or picks the linked cover point farthest along the killer's push direction, sets up the fall/move path and damages a carried hostage. Removes the NPC's collision box and returns the resulting state (0, 15 or 17). Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
int32_t NPCKill(int32_t id, int32_t killer, int32_t arg)
{
    typedef struct SfNkVec { int32_t x, y, z, w; } SfNkVec;
    typedef struct SfNkPoint { int16_t x, y, z; uint16_t flags; int8_t links[3]; uint8_t pad11; } SfNkPoint;
    typedef struct SfNkPath { uint8_t pad0[68]; uint8_t active; uint8_t pad69[3]; SfNkVec from; SfNkVec to; } SfNkPath;
    typedef struct SfNkMove { uint8_t pad0[300]; int32_t y; uint8_t pad304[100]; uint32_t flags; SfNkPath *path; } SfNkMove;
    typedef struct SfNkMat { uint8_t pad0[20]; int32_t t[3]; } SfNkMat;
    typedef struct SfNkAnim { uint8_t pad0[12]; SfNkMat *mat; } SfNkAnim;
    typedef struct SfNkCas { int16_t tid; } SfNkCas;
    typedef struct SfNkNpc { uint8_t pad0[32]; uint32_t flags; uint8_t pad36[14]; int16_t y; uint8_t pad52[13]; uint8_t burst; uint8_t pad66; uint8_t curPoint; } SfNkNpc;
    typedef struct SfNkGobj { int16_t h0; int16_t id; int32_t w4; SfNkAnim *anim; SfNkMove *move; void *state; SfNkCas *cas; void *health; SfNkNpc *npc; uint8_t pad32[3]; uint8_t b35; } SfNkGobj;
    typedef struct SfNkRec { int32_t model; uint8_t pad4[32]; union { uint32_t w; uint8_t b; } u36; uint8_t pad40[8]; int32_t ref; SfNkGobj *runtime; uint8_t pad56[20]; } SfNkRec;
    typedef struct SfNkModel { int16_t type; uint8_t pad2[18]; } SfNkModel;
    typedef struct SfNkWeapon { uint8_t pad0[12]; uint32_t flags; uint8_t pad16[4]; uint32_t low : 6, nearDamage : 10, farDamage : 10, rate : 5, high : 1; uint8_t pad24[8]; } SfNkWeapon;
    extern SfNkRec *sfNkInfo __asm__("gameObjectsInfo");
    extern SfNkModel *sfNkModels __asm__("gameObjectsModelInfo");
    extern SfNkPoint *sfNkPath __asm__("pathInfo");
    extern int16_t sfNkTaser __asm__("gTaserGobjID");
    extern SfNkWeapon sfNkWeapons[] __asm__("gWeaponInfo");
    extern void sfNkPathInfo(int32_t id, int32_t *start, SfNkPoint **path) __asm__("LevelGetPathInfo");
    extern void sfNkSound(int32_t kind, int32_t id, void *pos, int32_t volume) __asm__("NPCSoundGobj");
    extern void sfNkSeen(SfNkGobj *obj, int32_t a, int32_t b) __asm__("NPCSetLOSFirstSeen");
    extern void sfNkCasAction(int32_t id, int32_t action) __asm__("CASRequestAction");
    extern int32_t sfNkRand(void) __asm__("rand");
    extern void sfNkMoveTo(SfNkMove *move, SfNkVec *to, int32_t a, int32_t b, int32_t c) __asm__("WeaponCalcGrenadeArc");
    extern void sfNkDamage(int32_t from, int32_t by, int32_t to, int16_t damage, int16_t action) __asm__("DamageGOBJ");
    extern void sfNkFall(int32_t id) __asm__("NPCPlayNextQuipXA");
    extern void sfNkNormal(SfNkVec *in, SfNkVec *out) __asm__("GTEMath_VectorNormal");
    extern void sfNkDist(SfNkVec *from, SfNkVec *to, int32_t *out) __asm__("EGSGeometry_GetFuzzyDistancePoint2Point");
    extern void sfNkRemoveBox(SfNkGobj *obj) __asm__("CobjRemoveCollisionBoxGobj");
#define SF_NK_WEAPON(i) (sfNkInfo[i].u36.b ? sfNkInfo[i].u36.b : (sfNkInfo[i].u36.w & 0x3000) == 0x1000 ? 19 : (sfNkInfo[i].u36.w & 0x3000) == 0x2000 ? 20 : 0)
#define SF_NK_TYPE(i) ((i) == 666 ? 666 : sfNkModels[sfNkInfo[i].model].type)
#define SF_NK_KIND(p) (((p)->flags & 0xF00) >> 8)
    SfNkGobj *obj = sfNkInfo[id].runtime;
    SfNkNpc *npc = obj->npc;
    int32_t start;
    int32_t dist;
    int32_t ret;
    int32_t k;
    int32_t i;
    int32_t link;
    int32_t best;
    int32_t found;
    int32_t refId;
    SfNkPoint *cur;
    SfNkPoint *p;
    SfNkGobj *ref;
    SfNkGobj *kobj;
    int32_t type;

    sfNkPathInfo(obj->id, &start, &sfNkPath);
    sfNkSound(4, id, NULL, 640);
    sfNkSeen(obj, 0, 0);
    obj->b35 &= ~1;
    sfNkCasAction(obj->id, 45);
    ret = 0;
    if (npc->burst) {
        if (!((sfNkWeapons[SF_NK_WEAPON(obj->id)].flags >> 8) & 7) || (sfNkRand() & 1))
            npc->burst = 0;
        else
            obj->cas->tid = -1;
    }
    if (obj->move->flags & 0x100000) {
        SfNkVec a;
        SfNkVec b;

        cur = (SfNkPoint *)(npc->curPoint * sizeof(SfNkPoint) + (uint32_t)sfNkPath);
        if (SF_NK_KIND(cur) == 7) {
            link = -1;
            for (k = 0; k < 3; k++) {
                if (k[cur->links] != k && k[cur->links] >= 0 && SF_NK_KIND(&sfNkPath[k[cur->links]]) == 7) {
                    link = k[cur->links];
                    break;
                }
            }
            if (link >= 0) {
                b.x = sfNkPath[link].x;
                b.y = sfNkPath[link].y;
                b.z = sfNkPath[link].z;
                a.x = sfNkPath[npc->curPoint].x;
                a.y = sfNkPath[npc->curPoint].y;
                a.z = sfNkPath[npc->curPoint].z;
                obj->move->path->active = 1;
                obj->move->path->from = a;
                obj->move->path->to = b;
                b.y += 64;
                sfNkMoveTo(obj->move, &b, 1351, 170, arg);
                b.y -= 64;
                npc->y = b.y;
                obj->move->y = b.y;
                refId = sfNkInfo[obj->id].ref;
                ret = 15;
                if (refId >= 0 && (ref = sfNkInfo[refId].runtime) != NULL && (type = SF_NK_TYPE(ref->id)) == 55
                    && !(npc->flags & 0x1000000)) {
                    sfNkDamage(obj->id, obj->id, ref->id, sfNkWeapons[SF_NK_WEAPON(obj->id)].nearDamage, 2194);
                    ret = 17;
                }
                if (ret == 15 && obj->id != sfNkTaser && a.y - b.y > 1280)
                    sfNkFall(obj->id);
            }
        } else if (killer >= 0) {
            SfNkVec d;
            SfNkVec c;

            kobj = sfNkInfo[killer].runtime;
            found = -1;
            if (kobj->anim != NULL) {
            a.x = kobj->anim->mat->t[0];
            a.y = kobj->anim->mat->t[1];
            a.z = kobj->anim->mat->t[2];
            a.y = -a.y;
            b.x = obj->anim->mat->t[0];
            b.y = obj->anim->mat->t[1];
            b.z = obj->anim->mat->t[2];
            b.y = -b.y;
            best = 0;
            d.x = a.x - b.x;
            d.y = a.y - b.y;
            d.z = a.z - b.z;
            d.y = 0;
            sfNkNormal(&d, &d);
            a.x += d.x;
            a.y += d.y;
            a.z += d.z;
            for (i = 0; i < 3; i++) {
                id = i[sfNkPath[npc->curPoint].links];
                if (id != i && id >= 0) {
                    p = (SfNkPoint *)(id * sizeof(SfNkPoint) + (uint32_t)sfNkPath);
                    if (SF_NK_KIND(p) == 1 && (p->flags & 0xF) == SF_NK_KIND(p)) {
                        c.x = p->x;
                        c.y = p->y;
                        c.z = p->z;
                        c.y = a.y;
                        sfNkDist(&a, &c, &dist);
                        if (best < dist) {
                            found = id;
                            best = dist;
                        }
                    }
                }
            }
            if (found >= 0) {
                SfNkVec f;
                SfNkVec e;

                e.x = sfNkPath[found].x;
                e.y = sfNkPath[found].y;
                e.z = sfNkPath[found].z;
                f.x = sfNkPath[npc->curPoint].x;
                f.y = sfNkPath[npc->curPoint].y;
                f.z = sfNkPath[npc->curPoint].z;
                obj->move->path->active = 1;
                obj->move->path->from = f;
                obj->move->path->to = e;
                e.y += 64;
                sfNkMoveTo(obj->move, &e, 1351, 170, arg);
                e.y -= 64;
                refId = sfNkInfo[obj->id].ref;
                ret = 17;
                if (refId >= 0 && (ref = sfNkInfo[refId].runtime) != NULL && (type = SF_NK_TYPE(ref->id)) == 55
                    && !(npc->flags & 0x1000000))
                    sfNkDamage(obj->id, obj->id, ref->id, sfNkWeapons[SF_NK_WEAPON(obj->id)].nearDamage, 2194);
            }
            }
        }
    }
    if (npc->flags & 0x20000) {
        sfNkRemoveBox(obj);
        npc->flags &= ~0x20000;
    }
    return ret;
#undef SF_NK_KIND
#undef SF_NK_TYPE
#undef SF_NK_WEAPON
}
#endif


/* SF1 unit: main_a_retail part 255 of 278 */
/* NPCFaceDirection: retail 0x8005DC08, 528 bytes; prototype 0x8005EB20 (SIPHON.MAP). */
int32_t NPCFaceDirection(uint8_t *gobj, int32_t *target)
{
    extern int32_t SfNpcFaceDelta[4];
    extern int32_t rsin(int32_t angle);
    uint8_t *npc = *(uint8_t **)(gobj + 28);
    int32_t fwd[4];
    int32_t result = 1;
    int32_t cur;
    int32_t diff;
#define SF_FACE_M (*(int16_t **)(*(uint8_t **)(gobj + 8) + 12))
#define SF_SET_ORIENTATION_XZ(dir) \
    EGSGeometryFIX_VectorGetAngleFromXZPlane((SfOffset4 *)(dir), (uint32_t *)(*(uint8_t **)(gobj + 12) + 192)); \
    *(int32_t *)(*(uint8_t **)(gobj + 12) + 196) = ratan2((dir)[0], (dir)[2]); \
    *(int32_t *)(*(uint8_t **)(gobj + 12) + 200) = 0

    fwd[0] = SF_FACE_M[2];
    fwd[1] = SF_FACE_M[5];
    fwd[2] = SF_FACE_M[8];
    fwd[1] = -fwd[1];
    cur = ratan2(fwd[2], fwd[0]);
    diff = ratan2(target[2], target[0]) - cur;
    if (diff > 2048)
        diff -= 4096;
    if (diff < -2048)
        diff += 4096;
    if ((diff >= 0 ? diff : -diff) < 819) {
        *(uint32_t *)(npc + 32) &= ~0x1000;
        SF_SET_ORIENTATION_XZ(target);
        MovementGobjRegisterCharacterMovement(gobj, 0, 5);
    } else {
        if (diff > 0)
            cur += 819;
        else
            cur -= 819;
        SfNpcFaceDelta[0] = rcos(cur);
        SfNpcFaceDelta[1] = 0;
        SfNpcFaceDelta[2] = rsin(cur);
        SF_SET_ORIENTATION_XZ(SfNpcFaceDelta);
        MovementGobjRegisterCharacterMovement(gobj, 0, 5);
        if (!(*(uint32_t *)(npc + 32) & 0x1000)) {
            *(SfOffset4 *)npc = *(SfOffset4 *)target;
            *(uint32_t *)(npc + 32) |= 0x1000;
        }
        result = 0;
    }
#undef SF_SET_ORIENTATION_XZ
#undef SF_FACE_M
    return result;
}


/* SF1 unit: claude_main_r18_forced part 1 of 14 */
/* match-main round 18: FORCED rows (one routine per commit). Reconstructed from US retail SCUS_942.40. */
#include "sf/recovered.h"

/* 0x8005DE18: NPCIQEveryFrame = NPCIQEveryFrame (SYPHON.MAP prototype name; retail successor of the reconstruction's npc.c NPCIQEveryFrame). Per-frame NPC thinking: retail-only timer bytes (0x53/0x54/0x4C, the casAction 62 hold at 0x55) and the random XA chatter (NPCPlayRandXA every other tick parity, voice 9 excepted while flag 0x100), the awareness footstep sound (skipped for model type 92), the point-action script runner (timer 0x7FFF = one-shot doPointAction, step advance, shoot flag 0x8000), the path walker (point reached -> initPointAction, NPCRethinkNextPoint on 0x200000, NPCPickNextPoint + path controller from/to, kneel/turn actions on matching point kinds), then the movement request: NPCFaceDirection (0x1000), mode 5 chase towards the target object or the last seen position (retail adds the model-53 level 0/3 fixed goals) or the facing/normalised move direction with CAS action 72 and the retail XA line when the voice byte is 2, CASRequestAction(id, 4) and the breath particles through the level overlay (level 9 uses its own entry). FORCED (1 construct, shaping_local): a single-use temporary for the model-type test in the chase block; the plain macro test is 3 words short (natural best local/proto/cand/r18n01.c, 923/926 words). Borderline (kept): single __asm__ alias names for gameObjectsInfo/pathInfo/SfNpcViewOrigin/GTEMath_VectorNormal/EGSGeometryFIX_VectorGetAngleFromXZPlane typed locally (as in rounds 11-17); the npc+0x50 word is a union of the word and its bytes because retail tests it with a 0xFF00FF mask. Structured after the reconstruction (flag bits and the NPC layout moved in retail). PS1-only. */
#ifdef SF_PS1_MATCHING
void NPCIQEveryFrame(uint8_t *gobj)
{
    typedef struct SfIqStep { int16_t kind; uint16_t duration; int16_t randMask; uint16_t moveMode; int16_t shoot; } SfIqStep;
    typedef struct SfIqPoint { int16_t x, y, z; uint16_t flags; int16_t pad[2]; } SfIqPoint;
    typedef struct SfIqPathCtrl { uint8_t pad00[68]; uint8_t active; uint8_t pad45[3]; SfGteVector from; SfGteVector to; } SfIqPathCtrl;
    typedef struct SfIqMove { SfGteVector pos; uint8_t pad10[48]; SfGteVector unk40; SfGteVector unk50; uint8_t pad60[96]; SfGteVector rot; uint8_t padD0[92]; int32_t unk12C; uint8_t pad130[104]; SfIqPathCtrl *pathCtrl; } SfIqMove;
    typedef struct SfIqMatrix { int16_t m[3][3]; } SfIqMatrix;
    typedef struct SfIqAnim { uint8_t pad00[12]; SfIqMatrix *frame; } SfIqAnim;
    typedef struct SfIqCas { uint32_t flags; } SfIqCas;
    typedef struct SfIqTarget { int16_t targetId; int16_t pad02; uint32_t flags; } SfIqTarget;
    typedef struct SfIqNpc {
        SfGteVector dir;
        SfGteVector lastSeenPos;
        uint32_t flags;
        uint32_t pad24;
        SfIqStep *script;
        uint8_t pad2C[4];
        int16_t unk2C;
        int16_t unk2E;
        uint8_t pad34[8];
        int32_t casAction;
        uint8_t pad40;
        uint8_t unk41;
        uint8_t unk42;
        uint8_t curPoint;
        uint8_t nextPoint;
        uint8_t unk45;
        uint8_t unk46;
        uint8_t pad47;
        uint8_t awareness;
        uint8_t pad49;
        uint8_t unk4A;
        uint8_t unk4B;
        uint8_t unk4C;
        uint8_t pad4D[3];
        union { uint32_t w; struct { uint8_t xaTimer, unk51, voice, unk53; } b; } x50;
        uint8_t unk54;
        uint8_t unk55;
    } SfIqNpc;
    typedef struct SfIqGobj { int16_t pad00; int16_t id; uint32_t pad04; SfIqAnim *anim; SfIqMove *move; SfIqCas *cas; SfIqTarget *target; uint32_t pad18; SfIqNpc *npc; } SfIqGobj;
    typedef struct SfIqInfo { int32_t modelIndex; uint8_t pad04[48]; SfIqGobj *runtime; uint8_t pad38[20]; } SfIqInfo;
    extern SfIqInfo *sfIqInfo_ __asm__("gameObjectsInfo");
    extern SfGteVector SfNpcIqMoveDir;
    extern SfGteVector sfIqOrigin_ __asm__("SfNpcViewOrigin");
    extern SfIqPoint *sfIqPath_ __asm__("pathInfo");
    extern int16_t pointActionMoveMode;
    extern int16_t particleBreathFlag;
    extern void sfIqVectorNormal_(SfGteVector *in, SfGteVector *out) __asm__("GTEMath_VectorNormal");
    extern void sfIqAngleXZ_(SfGteVector *in, SfGteVector *out) __asm__("EGSGeometryFIX_VectorGetAngleFromXZPlane");
    extern void NPCPlayRandXA(SfIqGobj *obj, int32_t kind);
    extern void NPCSound(int32_t type, void *pos, int32_t radius, int32_t id);
    extern void doPointAction(SfIqGobj *obj, int32_t kind);
    extern void initPointAction(SfIqPoint *path, SfIqGobj *obj, int32_t mode);
    extern void NPCRethinkNextPoint(SfIqGobj *obj, SfIqPoint *path);
    extern int32_t NPCPickNextPoint(SfIqGobj *obj, SfIqPoint *path, int32_t point);
    extern void npcRequestKneel(SfIqGobj *obj);
    extern void npcRequestKneelRelease(SfIqGobj *obj);
    extern void CASRequestAction(int32_t id, int32_t action);
    extern void MovementGobjRegisterCharacterMovement(SfIqGobj *obj, SfGteVector *dir, int32_t mode);
    extern void NPCFaceDirection(SfIqGobj *obj, SfGteVector *dir);
    extern void NPCRandomActions(SfIqGobj *obj);
    extern void SfOvlEntry_8014AB64(int32_t id);
    extern void SfOvlEntry_8014AC70(int32_t id);
    extern int rand(void);
    #define IQ_FIX_TO_INT(x) ((x) >= 0 ? (x) >> 12 : -(-(x) >> 12))
    #define IQ_MODEL_TYPE(id) ((id) != 666 ? gameObjectsModelInfo[sfIqInfo_[id].modelIndex].class_00 : 666)
    extern uint32_t gExeTick;
    extern int16_t gSysInfo;
#define obj ((SfIqGobj *)gobj)
    SfIqNpc *npc = obj->npc;
    int32_t mode = npc->unk46;
    SfGteVector pt;
    SfGteVector pos;
    SfGteVector off;
    int32_t step;
    int32_t kind;
    uint32_t k;
    int32_t action;
    SfIqGobj *t;

    if (npc->x50.b.unk53 != 0)
        npc->x50.b.unk53--;
    if (npc->unk54 != 0)
        npc->unk54--;
    if (npc->unk4C != 0)
        npc->unk4C--;
    if (npc->casAction == 62) {
        if (npc->unk55 != 0)
            npc->unk55--;
        else
            npc->casAction = 0;
    }
    if (npc->x50.b.xaTimer != 0) {
        if ((gExeTick & 1) == (obj->id & 1))
            npc->x50.b.xaTimer--;
    } else if (obj->npc->x50.b.voice >= 3 && npc->awareness == 2 && (npc->x50.b.voice != 9 || !(npc->flags & 0x100))) {
        NPCPlayRandXA(obj, 5);
    }
    if (npc->awareness != 0 && !((gExeTick + obj->id) & 0x1F) && IQ_MODEL_TYPE(obj->id) != 92) {
        NPCSound(5, obj->move, 960, obj->id);
    }
    if (npc->flags & 0x400) {
        step = npc->unk42;
        action = npc->script[step].kind;
        pointActionMoveMode = npc->script[step].moveMode;
        if (npc->unk2C == 0x7FFF) {
            doPointAction(obj, npc->script[step].kind);
        } else {
            npc->unk2C--;
        }
        if (npc->unk2C <= 0) {
            step++;
            if (action == 0) {
                npc->flags &= ~0x400;
                npc->unk2C = 0;
                npc->unk42 = 0;
                npc->flags = (npc->flags | 0x800) & ~0x8000;
            } else {
                npc->unk2C = npc->script[step].duration;
                if (npc->script[step].randMask != 0) {
                    npc->unk2C += npc->script[step].randMask & rand();
                }
                if (npc->script[step].shoot != 0) {
                    npc->flags |= 0x8000;
                } else {
                    npc->flags &= ~0x8000;
                }
                if (npc->flags & 0x8000) {
                    npc->unk41 = 0;
                }
                doPointAction(obj, npc->script[step].kind);
                npc->unk42 = step;
            }
        }
        SfNpcIqMoveDir = npc->dir;
        mode = pointActionMoveMode;
    }
    kind = npc->flags;
    if (!(kind & 0x400)) {
        if (sfIqPath_ == NULL) {
            mode = 5;
        } else {
            if ((kind & 0x40000) || (obj->npc->flags & 0x80000) || (kind & 0x1000)) {
                mode = 5;
            } else if (!(kind & 0x800)) {
                pt.vx = sfIqPath_[npc->curPoint].x;
                pt.vy = sfIqPath_[npc->curPoint].y;
                pt.vz = sfIqPath_[npc->curPoint].z;
                off.vx = IQ_FIX_TO_INT(obj->move->unk50.vx);
                off.vy = IQ_FIX_TO_INT(obj->move->unk50.vy);
                off.vz = IQ_FIX_TO_INT(obj->move->unk50.vz);
                pos.vx = obj->move->unk40.vx + off.vx;
                pos.vy = obj->move->unk40.vy + off.vy;
                pos.vz = obj->move->unk40.vz + off.vz;
                SfNpcIqMoveDir.vx = pt.vx - pos.vx;
                SfNpcIqMoveDir.vy = 0;
                SfNpcIqMoveDir.vz = pt.vz - pos.vz;
                if (npc->dir.vx * SfNpcIqMoveDir.vx + npc->dir.vz * SfNpcIqMoveDir.vz <= 0) {
                    npc->flags &= ~0x200000;
                    if (!(npc->flags & 0x4000) && npc->awareness != 1) {
                        initPointAction(sfIqPath_, obj, 0);
                    } else {
                        initPointAction(sfIqPath_, obj, 6);
                    }
                } else {
                    if (kind & 0x200000) {
                        NPCRethinkNextPoint(obj, sfIqPath_);
                        npc->flags &= ~0x200000;
                    }
                    k = (sfIqPath_[npc->curPoint].flags & 0xF00) >> 8;
                    if (k == (sfIqPath_[npc->nextPoint].flags & 0xF00) >> 8) {
                        if (npc->awareness == 0) {
                            if (k == 3) {
                                mode = 7;
                            }
                        } else if (k == 2) {
                            npcRequestKneelRelease(obj);
                            mode = 6;
                        }
                    }
                }
            }
            kind = npc->flags;
            if (mode != 5 && (kind & 0x800)) {
                if (!(npc->unk45 & 0x1F)) {
                    pt.vx = sfIqPath_[npc->curPoint].x;
                    pt.vy = sfIqPath_[npc->curPoint].y;
                    pt.vz = sfIqPath_[npc->curPoint].z;
                    npc->unk4B = (uint8_t)sfIqPath_[npc->curPoint].flags >> 4;
                    if (NPCPickNextPoint(obj, sfIqPath_, npc->curPoint)) {
                        pos.vx = sfIqPath_[npc->curPoint].x;
                        pos.vy = sfIqPath_[npc->curPoint].y;
                        pos.vz = sfIqPath_[npc->curPoint].z;
                        obj->move->pathCtrl->active = 1;
                        obj->move->pathCtrl->from = pt;
                        obj->move->pathCtrl->to = pos;
                        npc->dir.vx = pos.vx - sfIqOrigin_.vx;
                        npc->dir.vy = 0;
                        npc->dir.vz = pos.vz - sfIqOrigin_.vz;
                        npc->unk2E = pt.vy;
                        obj->move->unk12C = pt.vy;
                        sfIqVectorNormal_(&npc->dir, &npc->dir);
                        SfNpcIqMoveDir = npc->dir;
                        npc->flags &= ~0x800;
                        if (npc->awareness != 0) {
                            k = (sfIqPath_[npc->curPoint].flags & 0xF00) >> 8;
                            if (k == (sfIqPath_[npc->nextPoint].flags & 0xF00) >> 8) {
                                npc->unk41 = 0;
                                switch (k) {
                                case 4:
                                    npcRequestKneel(obj);
                                    break;
                                case 5:
                                    sfIqAngleXZ_(&npc->dir, &obj->move->rot);
                                    mode = 7;
                                    obj->move->rot.vy = ratan2(npc->dir.vx, npc->dir.vz);
                                    obj->move->rot.vz = 0;
                                    CASRequestAction(obj->id, 0x2E);
                                    break;
                                }
                            }
                        }
                    } else {
                        initPointAction(sfIqPath_, obj, 0);
                        mode = 5;
                        npc->unk45++;
                    }
                } else {
                    mode = 5;
                    npc->unk45++;
                }
            }
        }
    }
    kind = npc->flags;
    if (kind & 0x1000) {
        NPCFaceDirection(obj, &npc->dir);
    } else if (mode == 5) {
        if (npc->awareness == 2 && !(obj->cas->flags & 0x20000000) && (obj->target->flags & 8)) {
            int32_t tid;
            int32_t chase = 0;
            int32_t type; /* FORCED: shaping_local - single-use temporary for the model type; the plain IQ_MODEL_TYPE(obj->id) == 53 test lets fold() turn the 666 arm into a direct jump (3 words short, local/proto/cand/r18n01.c) */

            t = NULL;
            tid = obj->target->targetId;
            if (tid >= 0) {
                t = sfIqInfo_[tid].runtime;
            }
            if (t == NULL || !(obj->target->flags & 0xA)) {
                type = IQ_MODEL_TYPE(obj->id);
                if (type == 53) {
                    if (t->id == gPlayerOffset) {
                        chase = 1;
                    } else if (gSysInfo == 0) {
                        SfNpcIqMoveDir.vx = 0xDE7 - sfIqOrigin_.vx;
                        SfNpcIqMoveDir.vz = 0x1BE7 - sfIqOrigin_.vz;
                    } else if (gSysInfo == 3) {
                        SfNpcIqMoveDir.vx = 0x2C8 - sfIqOrigin_.vx;
                        SfNpcIqMoveDir.vz = -0x225C - sfIqOrigin_.vz;
                    } else {
                        SfNpcIqMoveDir.vx = 0;
                        SfNpcIqMoveDir.vz = 0;
                    }
                } else {
                    SfNpcIqMoveDir.vx = 0;
                    SfNpcIqMoveDir.vz = 0;
                }
            } else if (tid != gPlayerOffset) {
                SfNpcIqMoveDir.vx = t->move->pos.vx - sfIqOrigin_.vx;
                SfNpcIqMoveDir.vy = t->move->pos.vy - sfIqOrigin_.vy;
                SfNpcIqMoveDir.vz = t->move->pos.vz - sfIqOrigin_.vz;
                SfNpcIqMoveDir.vy = 0;
                sfIqVectorNormal_(&SfNpcIqMoveDir, &SfNpcIqMoveDir);
            } else {
                chase = 1;
            }
            if (chase) {
                SfNpcIqMoveDir.vx = npc->lastSeenPos.vx - sfIqOrigin_.vx;
                SfNpcIqMoveDir.vy = npc->lastSeenPos.vy - sfIqOrigin_.vy;
                SfNpcIqMoveDir.vz = npc->lastSeenPos.vz - sfIqOrigin_.vz;
                SfNpcIqMoveDir.vy = 0;
                sfIqVectorNormal_(&SfNpcIqMoveDir, &SfNpcIqMoveDir);
            }
            SfNpcIqMoveDir.vy = 0;
            MovementGobjRegisterCharacterMovement(obj, &SfNpcIqMoveDir, 5);
        } else {
            MovementGobjRegisterCharacterMovement(obj, NULL, 5);
        }
        if (npc->awareness == 2 && !(kind & 0x400) && npc->casAction == 0) {
            NPCRandomActions(obj);
        }
    } else {
        npc->unk4A = 0;
        pt.vx = obj->anim->frame->m[0][2];
        pt.vy = obj->anim->frame->m[1][2];
        pt.vz = obj->anim->frame->m[2][2];
        pt.vy = -pt.vy;
        if (mode == 7 && (obj->cas->flags & 2) && !(kind & 0x400) && obj->npc->casAction == 0) {
            CASRequestAction(obj->id, 0x48);
            npc->casAction = 0x48;
        }
        SfNpcIqMoveDir.vy = 0;
        sfIqVectorNormal_(&SfNpcIqMoveDir, &SfNpcIqMoveDir);
        if (npc->x50.b.voice == 9) {
            mode = 7;
        }
        MovementGobjRegisterCharacterMovement(obj, &SfNpcIqMoveDir, mode);
        if ((npc->x50.w & 0xFF00FF) == 0x20000 && obj->target->targetId != gPlayerOffset) {
            NPCPlayRandXA(obj, 3);
            npc->x50.b.xaTimer = 255;
        }
    }
    CASRequestAction(obj->id, 4);
    if (particleBreathFlag && !((gExeTick + obj->id * 4) & 0x1F)) {
        if (gSysInfo != 9) {
            SfOvlEntry_8014AB64(obj->id);
        } else {
            SfOvlEntry_8014AC70(obj->id);
        }
    }
#undef obj
#undef IQ_FIX_TO_INT
#undef IQ_MODEL_TYPE
}
#endif


/* SF1 unit: demo_map_matches part 14 of 270 */
/* 0x8005EC90: NPCGenDispatch (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). Generator object message handler: records the first generated id, then (when generatorInfo is set) resets the object record's path, model and 32-byte template block, creates the object through the INIT overlay entry with iAnimationArray, asserts its anim, allocates the 88-byte NPC block, initialises the CAS state and clears the enabled-NPC count. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void NPCGenDispatch(uint8_t *msg)
{
    typedef struct SfNpcGenBlock { int32_t w[8]; } SfNpcGenBlock;
    extern uint8_t *sfGenInfo __asm__("generatorInfo");
    typedef struct SfNpcGenRecord {
        int32_t model;
        SfNpcGenBlock block;
        int32_t opaque24[2];
        int32_t path;
        int32_t opaque30;
        uint8_t *runtime;
        int32_t opaque38[5];
    } SfNpcGenRecord;
    extern SfNpcGenRecord *sfObjInfo __asm__("gameObjectsInfo");
    extern int16_t SfHalf_801168C4;
    extern int32_t sfNpcEnabled __asm__("sf_npc_enabled_count");
    extern SfNpcGenBlock SfNpcGenTemplate;
    extern char SfNpcSourceFile[];
    extern void SfOvlEntry_8014C94C(int16_t id, void *anims);
    extern uint8_t iAnimationArray[];
    int32_t id = *(int32_t *)(msg + 8);
    uint8_t *obj;
    uint8_t *npc;

    if (SfHalf_801168C4 < 0) {
        SfHalf_801168C4 = id;
    }
    if (sfGenInfo != NULL) {
        sfObjInfo[id].path = 0;
        sfObjInfo[id].model = **(uint8_t **)(sfGenInfo + 12);
        sfObjInfo[id].block = SfNpcGenTemplate;
        SfOvlEntry_8014C94C(id, iAnimationArray);
        obj = sfObjInfo[id].runtime;
        if (*(int32_t *)(obj + 8) == 0) {
            EGSDebugAssert(1, 0, SfNpcSourceFile, 4443);
        }
        npc = EGSMemMalloc(88);
        if (npc == NULL) {
            EGSDebugAssert(1, 0, SfNpcSourceFile, 4445);
        }
        obj[33] = 0;
        *(uint8_t **)(obj + 28) = npc;
        obj[32] |= 0x40;
        PlayerCASInit(obj, 0);
        *(int32_t *)(npc + 32) = 32;
    }
    sfNpcEnabled = 0;
}
#endif


/* SF1 unit: counterpart_matches part 63 of 128 */
/* 0x8005EE00: NPCFindGobjIDForGenerator (prototype and demo MAP name, placed by order after the NPCIQEveryFrame slot; the retail neighbourhood is merged, so the binding is probable rather than certain). Steps a 5-slot round-robin cursor and returns the id of the first generator object whose 0x200 flag is clear, or -1. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
int32_t NPCFindGobjIDForGenerator(void)
{
#ifdef SF_PS1_MATCHING
    extern SfLevelObjectRecord76 *sfGeneratorObjects[] __asm__("gameObjectsInfo");
#define SF_GENERATOR_OBJECTS sfGeneratorObjects[0]
#else
    extern SfLevelObjectRecord76 *gameObjectsInfo;
#define SF_GENERATOR_OBJECTS gameObjectsInfo
#endif
    extern int16_t SfHalf_801168C4;
    extern int16_t SfHalf_80116A92;
    uint8_t *object;
    int32_t i;

    for (i = 0; i < 5; i++) {
        if (++SfHalf_80116A92 >= 5) {
            SfHalf_80116A92 = 0;
        }
        object = *(uint8_t **)((uint8_t *)&SF_GENERATOR_OBJECTS[SfHalf_801168C4 + SfHalf_80116A92] + 52);
        if ((*(uint32_t *)(*(uint8_t **)(object + 28) + 32) & 0x200) == 0) {
            return *(int16_t *)(object + 2);
        }
    }
    return -1;
}


/* SF1 unit: demo_map_matches part 45 of 270 */
/* 0x8005EEA4: NPCFindGeneratorPath (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). Picks a spawn path for an NPC generator: bails out if an unblocked path start is too far from the player, then walks the paths from a random start, skipping the near one and any already used by a live generated NPC. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
int32_t NPCFindGeneratorPath(int32_t idx)
{
    typedef struct SfFgpVec { int32_t x; int32_t y; int32_t z; } SfFgpVec;
    typedef struct SfFgpInfo { uint8_t pad00[44]; int16_t *path; uint8_t pad30[4]; uint8_t *runtime; uint8_t pad38[20]; } SfFgpInfo;
    extern SfFgpInfo *sfFgpInfos __asm__("gameObjectsInfo");
    extern uint8_t *sfFgpGens __asm__("generatorInfo");
    extern int16_t sfFgpFirst __asm__("SfHalf_801168C4");
    extern int32_t sfFgpPcPos[] __asm__("pcPos");
    extern void sfFgpDistance(SfFgpVec *a, void *b, int32_t *out) __asm__("EGSGeometry_GetFuzzyDistancePoint2Point");
    extern int rand(void);
    uint8_t *gen = sfFgpGens + idx * 16;
    int32_t n = gen[4];
    int32_t skip = -1;
    int32_t start;
    int32_t i;
    int32_t j;
    int32_t p;
    int16_t *path;
    SfFgpInfo *info;
    SfFgpVec pos;
    int32_t dist;

    for (i = 0; i < n; i++) {
        path = (*(int16_t ***)(gen + 8))[i];
        if (((int8_t *)path)[8] <= 0 && ((int8_t *)path)[9] <= 0 && ((int8_t *)path)[10] <= 0) {
            pos.x = path[0];
            pos.y = path[1];
            pos.z = path[2];
            sfFgpDistance(&pos, sfFgpPcPos, &dist);
            if (dist >= 2241) {
                return -1;
            }
            skip = i;
        }
    }
    start = rand() % n;
    for (i = 0; i < n; i++) {
        p = i + start;
        if (p >= n) {
            p -= n;
        }
        if (p != skip) {
            path = (*(int16_t ***)(gen + 8))[p];
            for (j = 0; j < 5; j++) {
                if (*(int16_t *)(*(uint8_t **)(sfFgpInfos[sfFgpFirst + j].runtime + 24) + 8) > 0
                    && sfFgpInfos[sfFgpFirst + j].path == path) {
                    p = -1;
                }
            }
            if (p >= 0) {
                return p;
            }
        }
    }
    return -1;
}
#endif


/* SF1 unit: demo_map_matches part 39 of 270 */
/* 0x8005F090: NPCGetNumActive (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). Counts live NPCs near the player and raises the active-NPC alert flag; retail also raises it shortly after an NPC generator spawn. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void NPCGetNumActive(void)
{
    extern uint32_t gExeTick;
    extern uint8_t *sfNgaObjs __asm__("gameObjectsInfo");
    extern int32_t gPlayerOffset;
    extern uint32_t SfWord_801168CC;
    extern int16_t SfNpcGenLastId;
    extern uint32_t SfNpcGenLastTick;
    extern uint8_t SfByte_80116988;
    extern uint8_t NPCNumEnemyAlive;
    extern int32_t npcList[];
    extern int16_t getNPCIndex;
    int32_t i;
    int32_t id;
    uint8_t *obj;
    int32_t health;

    do {
        if (gExeTick - SfWord_801168CC >= 2) {
            SfByte_80116988 = 0;
            if (SfNpcGenLastId >= 0 && gExeTick - SfNpcGenLastTick < 20) {
                SfByte_80116988 = 1;
            }
            NPCNumEnemyAlive = 0;
            getNPCIndex = 0;
            for (i = 0; i < 6; i++) {
                id = npcList[i];
                if (id >= 0) {
                    getNPCIndex = i + 1;
                    break;
                }
            }
            while (id >= 0) {
                obj = *(uint8_t **)(sfNgaObjs + id * 76 + 52);
                health = *(int16_t *)(*(uint8_t **)(obj + 24) + 8);
                SfByte_80116988++;
                if (health > 0 && **(int16_t **)(obj + 20) == gPlayerOffset) {
                    NPCNumEnemyAlive++;
                }
                id = -1;
                for (i = getNPCIndex; i < 6; i++) {
                    id = npcList[i];
                    if (id >= 0) {
                        getNPCIndex = i + 1;
                        break;
                    }
                }
            }
            SfWord_801168CC = gExeTick;
        }
    } while (0);
}
#endif


/* SF1 unit: counterpart_matches part 108 of 128 */
/* 0x8005F204: NPCCreateGenerator (prototype and demo MAP name). Spawns a generator NPC into a gameObjectsInfo slot: records the path and model, chooses the spawn kind by level (level 14 rolls rand() between 6 and 8), and for side-0/side-1 generator types caps levels 0, 14 and 15 by the live per-side NPC counts before setting the path start, with retail-only level 15 kinds 16 and 10. Type 3 spawns an elite with 500 health. It then links the model animation, applies the per-level health from D_8010C898, initialises the NPC and activates it with the sniper camera when a scope weapon is up. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
int32_t NPCCreateGenerator(uint8_t *gen, int32_t id, int32_t path, int32_t variant)
{
#ifdef SF_PS1_MATCHING
    extern uint8_t *sfNcgObjects[] __asm__("gameObjectsInfo");
    extern uint8_t *sfNcgModels[] __asm__("gameObjectsModelInfo");
    extern int16_t sfNcgLevel[] __asm__("gSysInfo");
    extern uint16_t sfNcgHealth[] __asm__("D_8010C898");
    extern int32_t sfNcgWeapon[] __asm__("gCurrentWeapon");
    extern void *sfNcgSniperCam[] __asm__("gSniperCam");
    extern void **sfNcgCamera[] __asm__("gCamera");
    extern void sfNcgActivate(uint8_t *gobj, void *camera, void *sniper) __asm__("GSActivateGameObject");
#define SF_NCG_OBJECTS sfNcgObjects[0]
#define SF_NCG_MODELS sfNcgModels[0]
#define SF_NCG_LEVEL sfNcgLevel[0]
#define SF_NCG_HEALTH sfNcgHealth
#define SF_NCG_WEAPON sfNcgWeapon[0]
#define SF_NCG_SNIPER_CAM sfNcgSniperCam[0]
#define SF_NCG_ACTIVATE(o, s) sfNcgActivate((o), sfNcgCamera[0][0], (s))
#else
    extern SfLevelObjectRecord76 *gameObjectsInfo;
    extern SfLevelModelRecord20 *gameObjectsModelInfo;
    extern uint16_t gSysInfo[];
    extern uint16_t D_8010C898[];
    extern int32_t gCurrentWeapon[];
    extern void GSActivateGameObject(const uint8_t *object);
#define SF_NCG_OBJECTS ((uint8_t *)gameObjectsInfo)
#define SF_NCG_MODELS ((uint8_t *)gameObjectsModelInfo)
#define SF_NCG_LEVEL ((int16_t)gSysInfo[0])
#define SF_NCG_HEALTH D_8010C898
#define SF_NCG_WEAPON gCurrentWeapon[0]
#define SF_NCG_SNIPER_CAM ((void *)gSniperCamHostView)
#define SF_NCG_ACTIVATE(o, s) ((void)(s), GSActivateGameObject(o))
    static const uint8_t gSniperCamHostView[1] = { 0 };
#endif
    typedef struct SfNcgNpc { uint8_t pad_00[32]; uint32_t flags; } SfNcgNpc;
    extern uint32_t gSniperMode;
    extern uint8_t SfNpcLiveCountSide0;
    extern uint8_t SfNpcLiveCountSide1;
    extern int rand(void);
    extern int32_t EGSAnimHMDLinkModel(uint8_t *anim, int32_t tmd);
    extern void NPCGobjInit(uint8_t *gobj);
    uint8_t *info;
    int32_t pathValue;
    uint8_t *obj;
    uint8_t model;
    int32_t elite;
    int32_t kind;
    uint32_t flags;
    uint8_t *health;
    uint16_t hp;
    void *sniper;

    info = (uint8_t *)(id * 76 + (uintptr_t)SF_NCG_OBJECTS);
    pathValue = (*(int32_t **)(gen + 8))[path];
    obj = *(uint8_t **)(info + 52);
    model = (*(uint8_t **)(gen + 12))[variant];
    *(int32_t *)(info + 40) = 99;
    *(int32_t *)(info + 44) = pathValue;
    *(uint32_t *)info = model;
    elite = 0;
    if (SF_NCG_LEVEL == 14) {
        kind = !(rand() & 1) ? 6 : 8;
    } else {
        kind = 9;
    }
    if ((*(uint16_t *)(gen + 2) & 0x1F) == 1) {
        if ((SF_NCG_LEVEL == 14 || SF_NCG_LEVEL == 15) && SfNpcLiveCountSide0 >= 3) {
            return 0;
        }
        if (SF_NCG_LEVEL == 0 && SfNpcLiveCountSide0 >= 2) {
            return 0;
        }
        if (SF_NCG_LEVEL == 15) {
            kind = 16;
        }
        *(int32_t *)(SF_NCG_OBJECTS + id * 76 + 40) = 0;
        flags = (*(uint16_t *)(gen + 2) & 0xFFE0) | kind;
    } else if ((*(uint16_t *)(gen + 2) & 0x1F) == 15) {
        if ((SF_NCG_LEVEL == 14 || SF_NCG_LEVEL == 15) && SfNpcLiveCountSide1 >= 3) {
            return 0;
        }
        if (SF_NCG_LEVEL == 0 && SfNpcLiveCountSide1 >= 3) {
            return 0;
        }
        *(int32_t *)(SF_NCG_OBJECTS + id * 76 + 40) = 1;
        if (SF_NCG_LEVEL == 3) {
            kind = 4;
        } else if (SF_NCG_LEVEL == 0) {
            kind = 2;
        }
        if (SF_NCG_LEVEL == 15) {
            kind = 10;
        }
        flags = (*(uint16_t *)(gen + 2) & 0xFFE0) | kind;
    } else if ((*(uint16_t *)(gen + 2) & 0x1F) == 3) {
        elite = 1;
        flags = *(uint16_t *)(gen + 2) & 0xFFE0;
    } else {
        flags = *(uint16_t *)(gen + 2);
    }
    *(uint32_t *)(SF_NCG_OBJECTS + id * 76 + 36) = flags & 0x7FFF;
    EGSAnimHMDLinkModel(*(uint8_t **)(obj + 8), *(int32_t *)(SF_NCG_MODELS + model * 20 + 8));
    health = *(uint8_t **)(obj + 24);
    hp = SF_NCG_HEALTH[SF_NCG_LEVEL];
    *(uint16_t *)(health + 6) = hp;
    *(uint16_t *)(health + 8) = hp;
    NPCGobjInit(obj);
    if (elite) {
        health = *(uint8_t **)(obj + 24);
        *(uint16_t *)(health + 6) = 500;
        *(uint16_t *)(health + 8) = 500;
        (*(SfNcgNpc **)(obj + 28))->flags |= 2;
    }
    (*(SfNcgNpc **)(obj + 28))->flags |= 0x20;
    sniper = 0;
    if (gSniperMode && (SF_NCG_WEAPON == 12 || SF_NCG_WEAPON == 13 || SF_NCG_WEAPON == 18)) {
        sniper = SF_NCG_SNIPER_CAM;
    }
    obj[35] &= ~2;
    SF_NCG_ACTIVATE(obj, sniper);
    return 1;
}


/* SF1 unit: claude_main_r5 part 14 of 17 */
/* 0x8005F58C: NPCGenerate (prototype MAP name, shape 0.994; UnfilteredSyphon npc.c). Spawns an NPC from generator genIdx when fewer than gLevData's maximum are active: picks a free generator object and path, places the start point (level 9 at the chopper height), and creates it when forced (first 100 ticks, level 9) or when the point is in range and off screen (SF1 screen width 785); records the spawn tick, last id and the generator/path/variant record. generatorInfo is read through a pointer-typed alias (the header declares an array). --expand-div for the checked modulo. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. PS1-only: the body builds only for PS1 matching (it reads retail layouts through 32-bit pointer views); host builds keep their existing stand-in, if any. */
#ifdef SF_PS1_MATCHING
int32_t NPCGenerate(int32_t genIdx)
{
    typedef struct SfNgPoint {
        int16_t x, y, z;
    } SfNgPoint;
    typedef struct SfNgGen {
        uint8_t pad00[5];
        uint8_t variants;
        uint8_t pad06[2];
        SfNgPoint **paths;
        uint8_t pad0C[4];
    } SfNgGen;
    typedef struct SfNgNpc {
        uint8_t pad00[44];
        int16_t dist;
    } SfNgNpc;
    typedef struct SfNgGobj {
        uint8_t pad00[2];
        int16_t id;
        uint8_t pad04[24];
        SfNgNpc *npc;
    } SfNgGobj;
    typedef struct SfNgInfo {
        uint8_t pad00[52];
        SfNgGobj *runtime;
        uint8_t pad38[20];
    } SfNgInfo;
    typedef struct SfNgLevel {
        uint8_t pad00[82];
        int16_t maxActiveNPCs;
    } SfNgLevel;
    typedef struct SfNgRecord {
        uint8_t gen;
        uint8_t path;
        uint8_t variant;
    } SfNgRecord;
    extern SfNgGen *sfNgGenerators __asm__("generatorInfo");
    extern SfNgLevel *gLevData;
    extern int16_t gSysInfo;
    extern SfGteVector chopperPos;
    extern SfGteVector pcPos;
    extern uint32_t gExeTick;
    extern uint8_t SfByte_80116988;
    extern int16_t SfHalf_801168C4;
    extern int32_t SfWord_801168CC;
    extern int32_t SfNpcGenLastTick;
    extern int16_t SfNpcGenLastId;
    extern SfGteVector SfData_8011CF08;
    extern SfGteVector SfData_8011CF18;
    extern SfNgRecord SfData_8012D688[];
    extern int32_t NPCFindGobjIDForGenerator(void);
    extern int32_t sub_8005EEA4(int32_t genIdx);
    extern int32_t NPCCreateGenerator(SfNgGen *gen, int32_t id, int32_t path, int32_t variant);
    extern void NPCRemoveDead(void);
    extern void EGSDisplayTransformWorldPointToScreen(SfGteVector *point, void *camera, SfGteVector *screen);
    extern int rand(void);
    int32_t ret = 0;
    int32_t dist;
    int32_t force = gExeTick < 100;
    SfNgGen *gen = &sfNgGenerators[genIdx];
    int32_t id;
    SfNgGobj *obj;
    int32_t path;
    SfNgPoint *pt;
    int32_t r;
    int32_t slot;

    if (SfByte_80116988 < gLevData->maxActiveNPCs) {
        id = NPCFindGobjIDForGenerator();
        if (id >= 0) {
            obj = ((SfNgInfo *)gameObjectsInfo)[id].runtime;
            path = sub_8005EEA4(genIdx);
            if (path >= 0) {
                pt = gen->paths[path];
                if (gSysInfo == 9) {
                    force = 1;
                    pt->y = chopperPos.vy;
                }
                SfData_8011CF08.vx = pt->x;
                SfData_8011CF08.vy = pt->y;
                SfData_8011CF08.vz = pt->z;
                EGSGeometry_GetFuzzyDistancePoint2Point((uint32_t)&SfData_8011CF08, (uint32_t)&pcPos, (uint32_t)&dist);
                if (force || (uint32_t)(dist - 0x3C1) < 0x1B7F) {
                    EGSDisplayTransformWorldPointToScreen(&SfData_8011CF08, *(void **)gCamera, &SfData_8011CF18);
                    if (force || dist > 0x640 || SfData_8011CF18.vz <= 0 || (uint32_t)(SfData_8011CF18.vx + 200) >= 0x311) {
                        r = rand() % gen->variants;
                        if (NPCCreateGenerator(gen, id, path, r)) {
                            ret = 1;
                            obj->npc->dist = dist;
                            slot = id - SfHalf_801168C4;
                            SfWord_801168CC = gExeTick;
                            SfNpcGenLastTick = gExeTick;
                            SfByte_80116988++;
                            SfNpcGenLastId = obj->id;
                            SfData_8012D688[slot].gen = genIdx;
                            SfData_8012D688[slot].path = path;
                            SfData_8012D688[slot].variant = r;
                        } else {
                            return 0;
                        }
                    }
                }
            }
        }
    } else {
        NPCRemoveDead();
    }
    return ret;
}
#endif


/* SF1 unit: demo_map_matches part 2 of 270 */
/* 0x8005FBCC: NPCDeactivateGenerated (prototype MAP name; counterpart 0x80060920). Deactivates a generated NPC's game object when it has a live model: passes the main camera display and, in sniper mode with weapon 12, 13 or 18 selected, the sniper camera display to GSDeactivateGameObject. Returns 1 when the object was deactivated. The existing retail binding sub_8005FBCC is kept as a caller alias. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
int32_t NPCDeactivateGenerated(uint8_t *obj)
{
    extern int32_t gCurrentWeapon[];
    extern void GSDeactivateGameObject(uint8_t *object, SfAddress display, SfAddress sniperDisplay);
    SfAddress display;
    SfAddress sniperDisplay;
    int32_t deactivated = 0;

    CameraGetDisplay(gCamera, &display);
    if (**(uint32_t **)(obj + 8) != 0) {
        sniperDisplay = 0;
        if (gSniperMode && (gCurrentWeapon[0] == 12 || gCurrentWeapon[0] == 13 || gCurrentWeapon[0] == 18))
            CameraGetDisplay((const SfCamera *)&gSniperCam, &sniperDisplay);
        GSDeactivateGameObject(obj, display, sniperDisplay);
        deactivated = 1;
    }
    return deactivated;
}
#endif


/* SF1 unit: npc_generators */
#include "sf/recovered.h"

uint32_t NPCInitTerrainGenerator(uint32_t index)
{
    uint32_t record=generatorInfo[0]+16u*index;
    uint32_t count,result;
    {
        uint32_t flags=SF_NPC_RECORD(record)->flags;
        if ((flags&0x7ffu)==0)
            SF_NPC_RECORD(record)->flags=(uint16_t)(flags|0x7ffu);
    }
    count=npcNumGenerators;
    result=SF_NPC_RECORD(record)->flags;
    ++count;
    result&=0xbfffu;
    SF_NPC_RECORD(record)->flags=(uint16_t)result;
    npcNumGenerators=(uint16_t)count;
    return result;
}

uint32_t NPCDisableGenerator(uint32_t index)
{
    uint32_t record=16u*index+generatorInfo[0];
    uint32_t flags=SF_NPC_RECORD(record)->flags;
    int32_t count=(int32_t)sf_npc_enabled_count;
    uint32_t result=flags&0xbfffu;
    SF_NPC_RECORD(record)->flags=(uint16_t)result;
    if (count>0) {
        result=(uint32_t)count-1u;
        sf_npc_enabled_count=result;
    }
    return result;
}

uint32_t NPCEnableGenerator(uint32_t index)
{
    uint32_t record=generatorInfo[0]+16u*index;
    uint32_t flags=SF_NPC_RECORD(record)->flags;
    if (flags&0x4000u)
        return flags&0x7ffu;
    if (flags&0x7ffu) {
        uint32_t count=sf_npc_enabled_count;
        uint32_t result=(flags&0xc7ffu)|0x4000u;
        SF_NPC_RECORD(record)->flags=(uint16_t)result;
        sf_npc_enabled_count=count+1u;
        return result;
    }
    return flags&0xc7ffu;
}

/* SF1 unit: counterpart_matches part 24 of 128 */
/* 0x80060334: NPCRemoveDead (prototype MAP name). Picks the highest-scoring dead
   NPC that is not the player's target and retires it (generated NPCs through
   sub_8005FBCC, others by flagging the object). */
void NPCRemoveDead(void)
{
    extern int32_t npcList[];
    extern int16_t getNPCIndex;
    extern void sub_8005FBCC(uint8_t *npc);
#ifdef SF_PS1_MATCHING
    extern SfLevelObjectRecord76 *sfRemoveDeadObjects[] __asm__("gameObjectsInfo");
    extern uint8_t *sfRemoveDeadPlayer[] __asm__("gObjPlayer");
#define SF_OBJECTS_INFO sfRemoveDeadObjects[0]
#define SF_PLAYER sfRemoveDeadPlayer[0]
#else
    extern SfLevelObjectRecord76 *gameObjectsInfo;
#define SF_OBJECTS_INFO gameObjectsInfo
#define SF_PLAYER gObjPlayer
#endif
    int32_t best = 0;
    uint8_t *victim = 0;
    int32_t id;
    int32_t i;
    uint8_t *obj;
    uint8_t *ai;
    int32_t score;

    getNPCIndex = 0;
    {
        int32_t k;
        for (k = 0; k < 6; k++) {
            id = npcList[k];
            if (id >= 0) {
                getNPCIndex = (int16_t)(k + 1);
                break;
            }
        }
    }
    while (id >= 0) {
        obj = *(uint8_t **)((uint8_t *)&SF_OBJECTS_INFO[id] + 52);
        if (*(int16_t *)(*(uint8_t **)(obj + 24) + 8) == -1 && obj[34] != 8
                && ((*(uint8_t **)(obj + 8))[8] & 0x40) == 0
                && id != **(int16_t **)(SF_PLAYER + 20)) {
            ai = *(uint8_t **)(obj + 28);
            score = *(int16_t *)(ai + 44);
            if (*(uint32_t *)(ai + 32) & 0x20) {
                score += 100;
            }
            if (best < score) {
                best = score;
                victim = obj;
            }
        }
        id = -1;
        for (i = getNPCIndex; i < 6; i++) {
            id = npcList[i];
            if (id >= 0) {
                getNPCIndex = (int16_t)(i + 1);
                break;
            }
        }
    }
    if (victim != 0) {
        (*(uint8_t **)(victim + 28))[65] = 0;
        if (*(uint32_t *)(*(uint8_t **)(victim + 28) + 32) & 0x20) {
            sub_8005FBCC(victim);
        } else {
            victim[35] |= 2;
        }
    }
#undef SF_OBJECTS_INFO
#undef SF_PLAYER
}


/* SF1 unit: counterpart_matches part 56 of 128 */
/* 0x8006075C: NPCDoAction (prototype MAP name). Per-frame NPC action
 * step: refreshes the shared view origin from the model matrix, runs the
 * NPC action helpers for live, non-tasered NPCs, and ages the two NPC
 * counter bytes. Reconstructed from US retail with MrSapps/UnfilteredSyphon
 * (upstream 8950f27, used with the author's permission) as orientation. */
void NPCDoAction(uint8_t *gobj)
{
#ifdef SF_PS1_MATCHING
    extern SfGteVector sfNdaOrigin[] __asm__("SfNpcViewOrigin");
#define SF_NDA_ORIGIN sfNdaOrigin[0]
    extern int16_t sfNdaTaser[] __asm__("gTaserGobjID");
    extern int32_t sfNdaPathInfo[] __asm__("pathInfo");
#define SF_NDA_TASER sfNdaTaser[0]
#define SF_NDA_PATH_INFO sfNdaPathInfo
#else
    extern int32_t gTaserGobjID;
    extern uint8_t *pathInfo;
#define SF_NDA_TASER ((int16_t)gTaserGobjID)
#define SF_NDA_PATH_INFO ((int32_t *)(void *)&pathInfo)
    extern int32_t *sf_host_npc_view_origin(void);
#define SF_NDA_ORIGIN (*(SfGteVector *)(void *)sf_host_npc_view_origin())
#endif
    extern int32_t LevelGetPathInfo(int32_t index, int32_t *first, int32_t *second);
    extern void NPCIQEveryFrame(uint8_t *gobj);
    extern void sub_80062220(uint8_t *gobj);
    extern void NPCUpdateUseMsgRange(uint8_t *gobj);
    extern void sub_80058BC0(int32_t id);
#ifndef SF_PS1_MATCHING
    extern SfLevelObjectRecord76 *gameObjectsInfo;
    extern SfLevelModelRecord20 *gameObjectsModelInfo;
#endif
    uint8_t *npc = *(uint8_t **)(gobj + 28);
    int32_t path;

    LevelGetPathInfo(*(int16_t *)(gobj + 2), &path, SF_NDA_PATH_INFO);
    SF_NDA_ORIGIN.vx = (*(SfGteMatrix **)(*(uint8_t **)(gobj + 8) + 12))->t[0];
    SF_NDA_ORIGIN.vy = (*(SfGteMatrix **)(*(uint8_t **)(gobj + 8) + 12))->t[1];
    SF_NDA_ORIGIN.vz = (*(SfGteMatrix **)(*(uint8_t **)(gobj + 8) + 12))->t[2];
    SF_NDA_ORIGIN.vy = -SF_NDA_ORIGIN.vy;
    if (npc != 0 && (*(uint32_t *)(npc + 32) & 0x200)) {
        if ((*(int16_t **)(gobj + 24))[4] > 0 && *(int16_t *)(gobj + 2) != SF_NDA_TASER) {
            NPCIQEveryFrame(gobj);
            sub_80062220(gobj);
            if (*(int16_t *)(gobj + 2) != 666
                && gameObjectsModelInfo[gameObjectsInfo[*(int16_t *)(gobj + 2)].definition_00].class_00 == 92) {
                NPCUpdateUseMsgRange(gobj);
            }
        }
        if (*(uint32_t *)(npc + 32) & 4) {
            sub_80058BC0(*(int16_t *)(gobj + 2));
        }
        if (npc[79] < 255) {
            npc[79]++;
        }
        if (npc[78] != 0) {
            npc[78]--;
        }
    }
#undef SF_NDA_TASER
#undef SF_NDA_PATH_INFO
#undef SF_NDA_ORIGIN
}


/* SF1 unit: demo_map_matches part 25 of 270 */
/* 0x80061328: NPCDropGun (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). For a live NPC, refreshes its path info, clears its move state, sets flag 0x200000 and, when it is off its current path point or flagged 0x10, drops its weapon and requests CAS action 37. Retail differs from the prototype here. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void NPCDropGun(int32_t id)
{
    typedef struct SfDropNpc {
        uint8_t opaque00[32];
        uint32_t flags;
        uint8_t opaque24[29];
        uint8_t standing;
        uint8_t opaque42;
        uint8_t curPoint;
        uint8_t opaque44;
        uint8_t unk45;
        uint8_t opaque46;
        uint8_t nameMsgId;
        uint8_t opaque48[2];
        uint8_t unk4A;
    } SfDropNpc;
    typedef struct SfDropHealth { uint8_t opaque00[8]; int16_t health; } SfDropHealth;
    typedef struct SfDropGobj {
        uint8_t opaque00[2];
        int16_t id;
        uint8_t opaque04[20];
        SfDropHealth *healthInfo;
        SfDropNpc *npc;
    } SfDropGobj;
    typedef struct SfDropObjRecord {
        int32_t opaque00[13];
        SfDropGobj *runtime;
        int32_t opaque38[5];
    } SfDropObjRecord;
    extern SfDropObjRecord *sfDropObjInfo __asm__("gameObjectsInfo");
    extern void LevelGetPathInfo(int32_t id, int32_t *start, int32_t *path);
    extern int32_t NPCPointIQ(SfDropGobj *gobj, int32_t path);
    extern void WeaponDrop(void *weapon, int32_t mode);
    extern void CASRequestAction(int16_t id, int32_t action);
    extern int32_t pathInfo;
    int32_t start;
    SfDropGobj *obj = sfDropObjInfo[id].runtime;
    SfDropNpc *npc;

    if (obj->healthInfo->health > 0) {
        npc = obj->npc;
        LevelGetPathInfo(id, &start, &pathInfo);
        npc->unk4A = 0;
        npc->unk45 = 0;
        npc->nameMsgId &= 1;
        npc->flags |= 0x200000;
        if (NPCPointIQ(obj, pathInfo) != npc->curPoint || (npc->flags & 0x10)) {
            WeaponDrop(obj, 1);
            CASRequestAction(obj->id, 37);
            npc->standing = 0;
        }
    }
}
#endif


/* SF1 unit: counterpart_matches part 51 of 128 */
/* 0x80061F78: NPCPickAimer (prototype MAP name). Chooses which NPC may aim at the
   player this frame and sets or clears the in-range flag from the
   weapon range limit. */
void NPCPickAimer(int32_t id, int32_t dist)
{
    typedef struct { uint8_t pad_00[12]; uint32_t flags; uint8_t pad_10[16]; } SfAimWeaponInfo;
#ifdef SF_PS1_MATCHING
    extern SfAimWeaponInfo sfAimWeapons[] __asm__("gWeaponInfo");
#define SF_AIM_WEAPONS sfAimWeapons
    extern int16_t sfAimSysLevel[] __asm__("gSysInfo");
    extern uint8_t *sfAimObjects[] __asm__("gameObjectsInfo");
    extern SfLevelModelRecord20 *sfAimModels[] __asm__("gameObjectsModelInfo");
    extern int32_t sfAimPlayerOffset[] __asm__("gPlayerOffset");
    extern int32_t sfAimCurrentWeapon[] __asm__("gCurrentWeapon");
#define SF_AIM_LEVEL sfAimSysLevel[0]
#define SF_AIM_OBJECTS sfAimObjects[0]
#define SF_AIM_MODELS sfAimModels[0]
#define SF_AIM_PLAYER sfAimPlayerOffset[0]
#define SF_AIM_WEAPON sfAimCurrentWeapon[0]
#else
    extern uint8_t gWeaponInfo[];
#define SF_AIM_WEAPONS ((SfAimWeaponInfo *)(void *)gWeaponInfo)
    extern uint16_t gSysInfo[];
    extern SfLevelObjectRecord76 *gameObjectsInfo;
    extern SfLevelModelRecord20 *gameObjectsModelInfo;
    extern int32_t gPlayerOffset;
    extern int32_t gCurrentWeapon[];
#define SF_AIM_LEVEL ((int16_t)gSysInfo[0])
#define SF_AIM_OBJECTS ((uint8_t *)gameObjectsInfo)
#define SF_AIM_MODELS gameObjectsModelInfo
#define SF_AIM_PLAYER gPlayerOffset
#define SF_AIM_WEAPON gCurrentWeapon[0]
#endif
#define SF_AIM_RECORD(i) (SF_AIM_OBJECTS + (i) * 76)
#define SF_AIM_INDEX(r) ((r)[36] != 0 ? (r)[36] \
    : ((*(uint32_t *)((r) + 36) & 0x3000) == 0x1000 ? 19 \
    : ((*(uint32_t *)((r) + 36) & 0x3000) == 0x2000 ? 20 : 0)))
    extern int16_t SfNpcStrafeGobjId;
    extern uint8_t NPCNumEnemyAlive;
    uint8_t *obj;
    uint8_t *npc;
    int32_t limit;

    if (SF_AIM_LEVEL != 4) {
        obj = *(uint8_t **)(SF_AIM_RECORD(id) + 52);
        npc = *(uint8_t **)(obj + 28);
        limit = 1024;
        if (*(uint32_t *)(npc + 32) & 0x10) {
            SfNpcStrafeGobjId = id;
        } else if (SfNpcStrafeGobjId < 0
                   && (!(**(uint32_t **)(obj + 16) & 2) || NPCNumEnemyAlive == 1)
                   && *(int16_t *)(*(uint8_t **)(obj + 24) + 8) > 0 && npc[72] == 2) {
            if ((*(int16_t *)(obj + 2) != SF_AIM_PLAYER
                    ? (SF_AIM_RECORD(*(int16_t *)(obj + 2))[36] != 0
                       || (*(uint32_t *)(SF_AIM_RECORD(*(int16_t *)(obj + 2)) + 36) & 0x3000) == 0x1000
                       || (*(uint32_t *)(SF_AIM_RECORD(*(int16_t *)(obj + 2)) + 36) & 0x3000) == 0x2000)
                    : SF_AIM_WEAPON != 0)
                && (id == 666 || SF_AIM_MODELS[*(uint32_t *)SF_AIM_RECORD(id)].class_00 != 76))
                SfNpcStrafeGobjId = id;
        } else if (id == SfNpcStrafeGobjId) {
            if (dist < 819 && (**(uint32_t **)(obj + 16) & 2) && NPCNumEnemyAlive >= 2)
                SfNpcStrafeGobjId = -1;
            limit = 8192;
        }
        if (((SF_AIM_WEAPONS[SF_AIM_INDEX(SF_AIM_RECORD(*(int16_t *)(obj + 2)))].flags >> 3) & 7) == 2)
            limit = 819;
        if (dist <= limit)
            *(uint32_t *)(npc + 32) |= 0x2000;
        else
            *(uint32_t *)(npc + 32) &= ~0x2000;
    }
#undef SF_AIM_LEVEL
#undef SF_AIM_OBJECTS
#undef SF_AIM_MODELS
#undef SF_AIM_PLAYER
#undef SF_AIM_WEAPON
#undef SF_AIM_RECORD
#undef SF_AIM_INDEX
#undef SF_AIM_WEAPONS
}


/* SF1 unit: main_a_retail part 83 of 278 */
/* nullsub_15: retail 0x80062218, 8 bytes; empty routine (jr ra; nop). */
void nullsub_15(void)
{
}

/* LOSOverride: retail 0x800628C8, 80 bytes; prototype 0x80062B90 (SIPHON.MAP). */
void LOSOverride(int32_t * vector)
{
    extern int32_t mLosOverride[];
    if (vector != 0) {
        int32_t z;
        mLosOverride[0] = vector[0];
        mLosOverride[1] = vector[1];
        z = vector[2];
        mLosOverride[3] = 1;
        mLosOverride[2] = z;
    } else {
        mLosOverride[3] = 0;
    }
}


/* SF1 unit: claude_main_r8 part 2 of 2 */
/* 0x80062BC0: NPCLosUpdateOtherStuff (counterpart of the prototype SIPHON.MAP NPCLosUpdateOtherStuff, npc.c; inventory name kept). Per-object NPC update: copies the player position to pcPos; for the player refreshes the fogged-out visibility and activation distances (level 3, 7 and 10 overrides), counts active NPCs, runs the generators outside level 9 and clears the strafe target when it died or stopped attacking; for an NPC copies its position to SfNpcViewOrigin and, while alive, measures the path-point and player distances, updates the view-cone bit (cleared while the player is invisible) and runs NPCIQ, otherwise contacts the living and drops its pickups when the player comes within 160 (or when its collision flag 0x100000 is set), stopping its sound loop; then TargetCalcProb, the attention refresh for aware NPCs, TargetSetThreatLevel and the level alert generator delay. The drop is written as nested tests with the drop code in both arms (the compiler cross-jumps the shared tail). Started from a Copilot draft (sol-local round203) with names fixed; reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. PS1-only: the body builds only for PS1 matching; host builds keep their existing stand-in, if any. */
#ifdef SF_PS1_MATCHING
void NPCLosUpdateOtherStuff(int32_t index)
{
    typedef struct { uint8_t reserved[8]; int16_t health; } Health;
    typedef struct {
        uint8_t reserved[32];
        uint32_t flags;
        uint8_t reserved36[8];
        int16_t player_distance, path_distance;
        uint8_t reserved48[19];
        uint8_t path_index;
        uint8_t reserved68[4];
        uint8_t mode;
        uint8_t reserved73[9];
        uint8_t sound;
    } Brain;
    typedef struct {
        SfTransformVector4 position;
        uint8_t reserved[252];
        SfTransformVector4 upper_position;
        uint8_t reserved284[120];
        uint32_t flags;
    } Transform;
    typedef struct {
        uint8_t reserved[20];
        int32_t x, y, z;
    } CollisionPosition;
    typedef struct { uint8_t reserved[12]; CollisionPosition *position; } Collision;
    typedef struct { uint8_t reserved[88]; int16_t attention; } Target;
    typedef struct {
        uint8_t reserved[2];
        int16_t id;
        uint8_t flags[4];
        Collision *collision;
        Transform *transform;
        uint8_t reserved16[4];
        Target *target;
        Health *health;
        Brain *brain;
    } Actor;
    typedef struct {
        uint8_t reserved[52];
        Actor *actor;
        uint8_t reserved56[20];
    } ActorEntry;
    typedef struct { int16_t x, y, z, reserved[3]; } Waypoint;
    extern ActorEntry *encounter_actors __asm__("gameObjectsInfo");
    extern SfTransformVector4 player_position[] __asm__("pcPos");
    extern SfTransformVector4 npc_position[] __asm__("SfNpcViewOrigin");
    extern int32_t gActivationDistance;
    extern int32_t npcVisibilityDistance;
    extern int16_t gSysInfo, SfNpcStrafeGobjId;
    extern uint8_t npcPCInvisibleFlag, NPCLevelAlertGenDelay;
    extern uint8_t gNPCLevelAlertFlag;
    extern void NPCGetNumActive(void);
    extern int32_t LevelGetPathInfo(int32_t index, int32_t *first, int32_t *second);
    extern void EGSGeometry_GetFuzzyDistancePoint2Point_(void *a, void *b, int32_t *out) __asm__("EGSGeometry_GetFuzzyDistancePoint2Point");
    extern void NPCCheckGenerators(void);
    extern void NPCDeadContactTheLiving(Actor *);
    extern int32_t NPCViewConeCheck(Actor *);
    extern void NPCIQ(Actor *);
    extern void NPCDropPickupStuff(int16_t);
    extern void SysSoundStopXAInRange(uint8_t);
    extern void TargetCalcProb(int32_t);
    extern void TargetSetThreatLevel(int32_t);

    *player_position = encounter_actors[gPlayerOffset].actor->transform->position;
    if (index == gPlayerOffset) {
        int32_t distance = EGSDisplayGetFuzzyFoggedOutDistance();
        int32_t level = gSysInfo;
        gActivationDistance = distance;
        npcVisibilityDistance = distance;
        if (level == 3) {
            npcVisibilityDistance = 2560;
            gActivationDistance = distance + 960;
        } else if (level == 7 || level == 10) {
            npcVisibilityDistance = 2560;
            gActivationDistance = distance + 256;
        }
        NPCGetNumActive();
        if (gSysInfo != 9) {
            NPCCheckGenerators();
        }
        if (SfNpcStrafeGobjId >= 0) {
            Actor *owner = encounter_actors[SfNpcStrafeGobjId].actor;
            if (owner->health->health <= 0 ||
                (owner->brain->mode != 2 && !(owner->brain->flags & 16))) {
                SfNpcStrafeGobjId = -1;
            }
        }
    } else {
        Actor *npc = encounter_actors[index].actor;
        Brain *brain = npc->brain;

        *npc_position = npc->transform->position;
        if (npc->health->health > 0) {
            SfTransformVector4 point;
            int32_t path_start, path_address;
            int32_t distance;
            const Waypoint *path;

            LevelGetPathInfo(npc->id, &path_start, &path_address);
            path = (const Waypoint *)(uintptr_t)path_address;
            point.x = path[brain->path_index].x;
            point.y = path[brain->path_index].y;
            point.z = path[brain->path_index].z;
            EGSGeometry_GetFuzzyDistancePoint2Point_(&point, player_position, &distance);
            brain->path_distance = distance;
            EGSGeometry_GetFuzzyDistancePoint2Point_(npc_position, player_position, &distance);
            brain->player_distance = distance;
            if (NPCViewConeCheck(npc)) {
                brain->flags |= 256;
            } else {
                brain->flags &= ~256u;
            }
            if (npcPCInvisibleFlag) {
                brain->flags &= ~256u;
            }
            NPCIQ(npc);
        } else {
            SfTransformVector4 body, player;
            int32_t distance;

            NPCDeadContactTheLiving(npc);
            player = encounter_actors[gPlayerOffset].actor->transform->upper_position;
            body.x = npc->collision->position->x;
            body.y = npc->collision->position->y;
            body.z = npc->collision->position->z;
            body.y = -body.y;
            EGSGeometry_GetFuzzyDistancePoint2Point_(&body, &player, &distance);
            brain->player_distance = distance;
            if (npc->health->health == 0) {
                if (distance < 160) {
                NPCDropPickupStuff(npc->id);
                if ((int32_t)npc->brain->flags < 0) {
                    SysSoundStopXAInRange(brain->sound);
                    npc->brain->flags &= 0x7fffffffu;
                }
                }
            } else if (npc->transform->flags & 0x100000) {
                NPCDropPickupStuff(npc->id);
                if ((int32_t)npc->brain->flags < 0) {
                    SysSoundStopXAInRange(brain->sound);
                    npc->brain->flags &= 0x7fffffffu;
                }
            }
        }
    }

    TargetCalcProb(index);
    if (index != gPlayerOffset) {
        Actor *npc = encounter_actors[index].actor;
        if ((npc->brain->flags & 0x8010) == 16) {
            npc->target->attention = 200;
        }
    }
    TargetSetThreatLevel(index);
    if (gNPCLevelAlertFlag && NPCLevelAlertGenDelay) {
        --NPCLevelAlertGenDelay;
    }
}
#endif

/* US 0x800630C0: NPCTakeShot (prototype SIPHON.MAP name NPCTakeShot, npc.c). Team r9b05 and game_batch11.c, with MrSapps/UnfilteredSyphon 8950f27 (src/main/npc.c:NPCTakeShot, used with the author's permission) as orientation. FORCED (asm_barrier, shaping_local): packed rate, flag and level snapshots, three empty compiler barriers, retained position copy and distance clamp. Every reachable path enters with a non-negative targetId (see docs/BYTEMATCH.md). PS1-only. */
#ifdef SF_PS1_MATCHING
void NPCTakeShot(uint8_t *input, int32_t dist)
{
    typedef struct SfTsHealth { uint8_t pad00[8]; int16_t health; } SfTsHealth;
    typedef struct SfTsTarget {
        int16_t targetId;
        uint8_t pad02[2];
        uint32_t flags;
        uint8_t pad08[80];
        int16_t unk58;
        uint8_t pad5a[74];
        uint32_t seenTick;
    } SfTsTarget;
    typedef struct SfTsNpc {
        uint8_t pad00[32];
        uint32_t flags;
        uint32_t fireTick;
        uint8_t pad28[25];
        uint8_t rounds;
        uint8_t pad42[10];
        uint8_t delay;
        int8_t slot;
        uint8_t shortRange;
        uint8_t pad4f;
        union {
            uint32_t word;
            struct { uint8_t bark, pad, voice, extra; } b;
        } speech;
    } SfTsNpc;
    typedef struct SfTsObj {
        uint8_t pad00[2];
        int16_t id;
        uint8_t pad04[4];
        SfGunFlashOwner *anim;
        SfTransformVector4 *move;
        uint32_t *cas;
        SfTsTarget *target;
        SfTsHealth *healthInfo;
        SfTsNpc *npc;
    } SfTsObj;
    typedef struct SfTsInfo {
        uint8_t pad00[36];
        union { uint32_t word; uint8_t weapon; } flags24;
        uint8_t pad28[12];
        SfTsObj *runtime;
        uint8_t pad38[20];
    } SfTsInfo;
    typedef struct SfTsWeapon {
        uint8_t pad00[20];
        union {
            uint32_t word;
            struct {
                uint32_t unk14_0 : 6;
                uint32_t nearDamage : 10;
                uint32_t farDamage : 10;
                uint32_t fireRate : 5;
                uint32_t unk14_31 : 1;
            } bits;
        } packed;
        uint32_t pad18;
        uint32_t flash;
    } SfTsWeapon;
    extern SfTsInfo *gameObjectsInfo_ __asm__("gameObjectsInfo");
    extern SfTsWeapon gWeaponInfo_[] __asm__("gWeaponInfo");
    extern int32_t gCurrentWeapon_ __asm__("gCurrentWeapon");
    extern uint32_t gExeTick_ __asm__("gExeTick");
    extern uint8_t gPlayerRadioFlag_ __asm__("gPlayerRadioFlag");
    extern int16_t gSysInfo_ __asm__("gSysInfo");
    extern uint8_t SfByte_80116B32;
    extern const uint8_t SfNpcLevelShotShift[28];
    extern SfTransformVector4 SfNpcViewOrigin_ __asm__("SfNpcViewOrigin");
    extern uint32_t SfNpcSlotTimers_[] __asm__("SfNpcSlotTimers");
    extern int32_t rand(void);
    extern void CASRequestAction_(int32_t id, int32_t action) __asm__("CASRequestAction");
    extern void NPCSoundGobj_(int32_t type, int32_t id, void *pos, int32_t value) __asm__("NPCSoundGobj");
    extern void NPCSetLOSFirstSeen_(uint8_t *obj, int32_t seen, int32_t arg) __asm__("NPCSetLOSFirstSeen");
    extern void WeaponSubRound(void *obj);
    extern void WeaponDoFiredCallback_(int32_t id, int32_t weapon) __asm__("WeaponDoFiredCallback");
    extern void EGSGeometry_GetFuzzyDistancePoint2Point_(void *a, void *b, int32_t *out) __asm__("EGSGeometry_GetFuzzyDistancePoint2Point");
    extern int32_t TargetResolveShot(void *obj, int32_t a, int32_t b);
    extern void SysPlayXA_(int32_t track, void *obj, int32_t force) __asm__("SysPlayXA");
    extern void SysSoundSetShootingExciteLevel_(void) __asm__("SysSoundSetShootingExciteLevel");
    extern int32_t WeaponGetDeathAction_(int32_t weapon) __asm__("WeaponGetDeathAction");
    extern void DamageGOBJ(int16_t from, int16_t by, int16_t to, int16_t amount, int16_t type);
    extern void NPCPlayRandXA(uint8_t *obj, int32_t kind);
#define obj ((SfTsObj *)input)
#define SF_NPC_WEAPON(id, f) \
    (gameObjectsInfo_[id].flags24.weapon != 0 ? gameObjectsInfo_[id].flags24.weapon \
     : ((f = gameObjectsInfo_[id].flags24.word & 0x3000) != 0x1000 ? (f == 0x2000 ? 20 : 0) : 19))
#define SF_WEAPON(id, f) ((id) != gPlayerOffset ? SF_NPC_WEAPON(id, f) : gCurrentWeapon_)
    SfTsNpc *npc = obj->npc;
    int32_t restore = -1;
    int32_t weapon;
    SfTsTarget *target;
    int32_t hit;
    SfTsObj *victim;
    int32_t r;
    int32_t d;
    uint32_t rate;
    int32_t f;

    weapon = SF_WEAPON(obj->id, f);
    if (obj->target->unk58 <= 0 && !(obj->npc->flags & 0x10000000) && gExeTick_ - obj->target->seenTick >= 40) {
        return;
    }
    if (npc->delay != 0) {
        return;
    }
    if ((SfByte_80116B32 || gPlayerRadioFlag_) && obj->target->targetId == gPlayerOffset) {
        return;
    }
    if (!(uint8_t)GameSysIsTime(npc->fireTick, gWeaponInfo_[weapon].packed.bits.fireRate)) {
        return;
    }
    /* Scheduled actors already have CAS. The late retail comparison is not a null guard. */
    if (!(*obj->cas & 0x100) && obj->cas != 0) {
        CASRequestAction_(obj->id, 43);
        npc->delay = 10;
        return;
    }
    target = obj->target;
    npc->fireTick = gExeTick_;
    NPCSoundGobj_(0, obj->id, 0, 32000);
    if (!(target->flags & 8) && obj->healthInfo->health > 0) {
        NPCSetLOSFirstSeen_(input, 1, 0);
    }
    if (--npc->rounds == 0) {
        /* FORCED: shaping_local, asm_barrier - snapshots and empty constraints preserve reload delay scheduling */
        int32_t level;
        uint32_t raw, flags, mask;
        r = rand();
        raw = gWeaponInfo_[SF_WEAPON(obj->id, f)].packed.word;
        mask = ~0x10000000u;
        flags = npc->flags;
        level = gSysInfo_;
        flags &= mask;
        __asm__("" : "=r"(raw), "=r"(flags), "=r"(level) : "0"(raw), "1"(flags), "2"(level));
        rate = raw >> 26;
        __asm__("" ::: "memory");
        level = SfNpcLevelShotShift[level];
        __asm__("" : "=r"(rate), "=r"(level) : "0"(rate), "1"(level));
        npc->flags = flags;
        npc->delay = (rate & 31) + (((r & 0x1F) + 20) >> level);
    }
    WeaponSubRound(obj);
    if (weapon != 19 && weapon != 20) {
        WeaponDoFiredCallback_(obj->id, weapon);
    }
    if (npc->shortRange != 0) {
        if (obj->target->targetId >= 0) {
            EGSGeometry_GetFuzzyDistancePoint2Point_(&SfNpcViewOrigin_, gameObjectsInfo_[obj->target->targetId].runtime->move, &d);
            if (d > 320) {
                restore = obj->target->targetId;
                target->targetId = -1;
            }
        }
    }
    hit = TargetResolveShot(obj, 0, 0);
    if (!(npc->flags & 0x4000000) && npc->speech.b.voice == 5 && !(rand() & 1)) {
        SysPlayXA_(!(rand() & 1) ? 259 : 267, obj, 0);
    }
    npc->flags |= 0x4000000;
    CASRequestAction_(obj->id, 21);
    {
        /* FORCED: shaping_local - retail retains a dead 16-byte stack copy of obj->move */
        SfTransformVector4 pos;
        __builtin_memcpy(&pos, obj->move, sizeof(pos));
    }
    EGSAnimGunFlash2(obj->anim, 2, gWeaponInfo_[SF_NPC_WEAPON(obj->id, f)].flash);
    SysSoundSetShootingExciteLevel_();
    if (restore < 0) {
        if (hit) {
            victim = gameObjectsInfo_[obj->target->targetId].runtime;
            /* FORCED: shaping_local - retail clamps dist at 1920 before the 960 threshold check */
            if (dist > 1920) {
                dist = 1920;
            }
            if (dist <= 960) {
                weapon = gWeaponInfo_[SF_WEAPON(obj->id, f)].packed.bits.nearDamage;
            } else {
                weapon = gWeaponInfo_[SF_WEAPON(obj->id, f)].packed.bits.farDamage;
            }
            DamageGOBJ(obj->id, obj->id, victim->id, weapon, WeaponGetDeathAction_(SF_NPC_WEAPON(obj->id, f)));
            SfNpcSlotTimers_[npc->slot] = gExeTick_ + 60;
            if (npc->speech.b.voice != 1 || gSysInfo_ == 9) {
                NPCPlayRandXA(input, 2);
            }
        } else if (obj->npc->speech.b.voice >= 3) {
            NPCPlayRandXA(input, 2);
        } else if ((npc->speech.word & 0xFF00FF) == 0x20000) {
            if (obj->target->targetId != gPlayerOffset) {
                NPCPlayRandXA(input, 4);
                npc->speech.b.bark = 255;
            } else if (*((SfTsObj *)gObjPlayer)->cas & 2) {
                SysPlayXA_((obj->id & 3) + 330, obj, 0);
                npc->speech.b.bark = 255;
            }
        }
    } else {
        target->targetId = restore;
    }
#undef SF_WEAPON
#undef SF_NPC_WEAPON
#undef obj
}
#endif

/* SF1 unit: main_a_retail part 31 of 278 */
/* NPCLosToPCProcess: retail 0x80063A6C, 164 bytes; prototype 0x800639F8 (SIPHON.MAP). */
int32_t NPCLosToPCProcess(int32_t self, int32_t target)
{
    extern uint32_t losSortedCount[];
    extern uint8_t *losHitsSorted[];
    uint32_t i;
    int32_t found = 0;
    for (i = 0; i < losSortedCount[0]; i++) {
        uint8_t *hit = losHitsSorted[i];
        int32_t id;
        if (hit == 0)
            id = -1;
        else if (*(int32_t *)(hit + 8) == 1)
            id = *(uint16_t *)(*(uint8_t **)(hit + 72) + 20) & 0x3ff;
        else
            id = -1;
        if (id == self)
            continue;
        if (id == target) {
            found = 1;
            break;
        }
        if (id < 0)
            return found;
    }
    return found;
}


/* SF1 unit: demo_map_matches part 65 of 270 */
/* 0x80063B10: GetSortOrder (demo SIPHON.MAP name; not in the prototype MAP, so the name rests on demo address-order alignment only). Returns the 16-bit sort value from sub_80076380 for an animation, doubled when bit 0x20 of the animation's byte 11 is set. Reconstructed from the US retail executable. */
#ifdef SF_PS1_MATCHING
int16_t GetSortOrder(uint8_t *anim)
{
    extern int32_t sub_80076380(uint8_t *anim);
    int32_t value = sub_80076380(anim);
    int16_t result = value;

    if (anim[11] & 0x20) {
        result = value * 2;
    }
    return result;
}
#endif


/* SF1 unit: npc_los */
/* 0x80063B5C: NPCLosCheck (prototype SIPHON.MAP 0x80063A9C). Per-frame NPC line-of-sight scheduler called from InterfaceUpdate. It resumes the walk of the six npcList slots from the saved cursor and makes up to two passes. When gSysInfo holds 9, an NPC whose model type is 3 (the chopper) updates its radar entry from ChopperTargeting instead. NPCs outside the active HMD sector lose their sight flags. Otherwise it casts camera, point and direction rays (_LOSPoint2Point, _LOSPointAlongDirection) and records first sightings and kneel requests. It then runs the shooting schedule. Reconstructed from US retail. FORCED: register hints, empty asm barriers, volatile barriers, shaping locals, asm-label aliases of the globals and spelled-out offset arithmetic are needed to reproduce the retail register allocation and scheduling. */
#include "sf/recovered.h"

#ifdef SF_PS1_MATCHING
void NPCLosCheck(void)
{
#define r_u8(addr) (*(uint8_t *)(addr))
#define w_u8(addr,v) (r_u8(addr)=(v))
#define r_u16(addr) (*(uint16_t *)(addr))
#define w_u16(addr,v) (r_u16(addr)=(v))
#define r_s16(addr) (*(int16_t *)(addr))
#define w_s16(addr,v) (r_s16(addr)=(v))
#define r_u32(addr) (*(uint32_t *)(addr))
#define w_u32(addr,v) (r_u32(addr)=(v))
    extern uint32_t j_SfByte_80116961 __asm__("SfByte_80116961");
#define LOS_ADDR_SfByte_80116961 ((uint32_t)&j_SfByte_80116961)
    extern uint32_t j_SfHalf_80116914 __asm__("SfHalf_80116914");
#define LOS_ADDR_SfHalf_80116914 ((uint32_t)&j_SfHalf_80116914)
    extern uint32_t j_SfHalf_80116A06 __asm__("SfHalf_80116A06");
#define LOS_ADDR_SfHalf_80116A06 ((uint32_t)&j_SfHalf_80116A06)
    extern uint32_t j_gCamera __asm__("gCamera");
#define LOS_ADDR_gCamera ((uint32_t)&j_gCamera)
    extern uint32_t j_gExeTick __asm__("gExeTick");
#define LOS_ADDR_gExeTick ((uint32_t)&j_gExeTick)
    extern uint32_t j_gLevelGameObjCount __asm__("gLevelGameObjCount");
#define LOS_ADDR_gLevelGameObjCount ((uint32_t)&j_gLevelGameObjCount)
    extern uint32_t j_gObjPlayer __asm__("gObjPlayer");
#define LOS_ADDR_gObjPlayer ((uint32_t)&j_gObjPlayer)
    extern uint32_t j_gPlayerOffset __asm__("gPlayerOffset");
#define LOS_ADDR_gPlayerOffset ((uint32_t)&j_gPlayerOffset)
    extern uint32_t j_gPlayerRadioFlag __asm__("gPlayerRadioFlag");
#define LOS_ADDR_gPlayerRadioFlag ((uint32_t)&j_gPlayerRadioFlag)
    extern uint32_t j_gSysInfo __asm__("gSysInfo");
#define LOS_ADDR_gSysInfo ((uint32_t)&j_gSysInfo)
    extern uint32_t j_gameObjectsInfo __asm__("gameObjectsInfo");
#define LOS_ADDR_gameObjectsInfo ((uint32_t)&j_gameObjectsInfo)
    extern uint32_t j_gameObjectsModelInfo __asm__("gameObjectsModelInfo");
#define LOS_ADDR_gameObjectsModelInfo ((uint32_t)&j_gameObjectsModelInfo)
    extern uint32_t j_getNPCIndex __asm__("getNPCIndex");
#define LOS_ADDR_getNPCIndex ((uint32_t)&j_getNPCIndex)
    extern uint32_t j_losHitsSorted __asm__("losHitsSorted");
#define LOS_ADDR_losHitsSorted ((uint32_t)&j_losHitsSorted)
    extern uint32_t j_losSortedCount __asm__("losSortedCount");
#define LOS_ADDR_losSortedCount ((uint32_t)&j_losSortedCount)
    extern uint32_t j_mLosOverride __asm__("mLosOverride");
#define LOS_ADDR_mLosOverride ((uint32_t)&j_mLosOverride)
    extern uint32_t j_npcList __asm__("npcList");
#define LOS_ADDR_npcList ((uint32_t)&j_npcList)
    extern int32_t EGSDisplayHMDInActiveSector(uint32_t hmd);
    extern int32_t EGSGeometry_GetFuzzyDistancePoint2Point(uint32_t a1, uint32_t a2, uint32_t a3);
    extern int32_t GameCameraGetMode(void);
    extern int32_t NPCLosToPCProcess(int32_t self, int32_t target);
    extern int32_t _LOSPointAlongDirection(void *los_view);
    extern int32_t _LOSPoint2Point(void *request);
    extern void InterfaceRemoveNPC(int32_t index);
    extern void InterfaceAddNPC(int32_t index);
    extern int32_t npcRequestKneel(uint8_t *gobj);
    extern int32_t npcRequestKneelRelease(uint8_t *obj);
    extern void NPCSetLOSFirstSeen(uint8_t *gobj, int32_t seen, int32_t arg);
    extern int32_t NPCDeactivateGenerated(uint8_t *obj);
    extern void NPCLosUpdateOtherStuff(int32_t index);
    extern void NPCDoShootingSchedule(void);
    extern uint32_t HMDLOSLoop(uint8_t *gobj);
    /* CHOPPER overlay entry 0x80149AC0, linked only for this row's call at 0x80063D8C (overlay_calls). */
    extern void ChopperTargeting(int32_t *mode, uint8_t *active);
    uint32_t entry_state, entry_index, entry_table, status_root, status_word, list_count;
    uint32_t coordinate_root, target_root, camera_root;
    int32_t selected_identity; int selected_player; uint32_t player_index;
    typedef SfTransformVector4 LosXYZ;
    struct { int32_t values[3]; } __attribute__((aligned(8))) direction;
#define relative_vector direction.values
    LosXYZ position;
#define position_vector position
    char v95[8];
    LosXYZ camera_eye;
#define camera_vector camera_eye
    SfTransformVector4 v99;
    union {
        uint32_t point[13];
        struct {
            struct { uint32_t obj; uint8_t kind; uint8_t tail[15]; } hit;
            LosXYZ alt __attribute__((aligned(8)));
        } later;
    } single;
    char pass[8];
#define v111 pass[0]
    union {
        uint32_t direction[13];
        struct { LosXYZ alt; SfMatrix32 head; } later;
    } initial;
    char v126[8];
    uint32_t result_request[13];
    struct { char first, second; int distance; } outputs;
#define v138 outputs.first
#define v139 outputs.second
#define v140 outputs.distance
#define window single.later.hit
#define point_request single.point
#define alternate_origin single.later.alt
#define alternate_endpoint initial.later.alt
#define matrix_values initial.later.head.rotation
#define initial_request initial.direction
    uint32_t matrix_index;
    uint8_t linked_object;

    int v1;
    int result;
    __int16 v3;
    int v4;
    int v5;
    uint32_t v6;
    int v7;
    int v8;
    int v9;
    uint8_t v10;
    int v11;
    uint32_t v12;
    int v13;
    int v14;
    int v15;
    int v16;
    int v17;

    int v19;
    int v20;
    int v21;
    int v22;
    uint32_t v23;
    int v24;
    int v25;
    int v26;
    int v27;
    int v28;
    int v32;
    int v33;
    int v34;
    __int16 v35;
    uint32_t v36;
    int v37;
    int v38;
    int v39;
    int v40;
    uint32_t v41;
    int v42;
    int v43;
    unsigned int v44;
    int v45;
    int v46;
    int v47;
    int v48;
    int v49;
    int v50;
    int v51;
    int v52;
    int v53;
    int v54;
    int v55;
    int v56;
    int v57;
    int v61;
    unsigned int v62;
    unsigned int v63;
    int v64;
    int v65;
    int v66;
    int v79;
    int v80;
    int v81;
    int v82;
    int v83;
    char v84;
    int v86;
    char v87;
    struct { int player; int passes __attribute__((aligned(8))); } state;

    {
        uint32_t tick = j_gExeTick;
        register int retries __asm__("$22");
        v1 = 0;
        retries = 2;
        state.passes = retries;
        if (tick < 5u) return;
    }

    entry_index = r_u32(76u * r_u32(LOS_ADDR_gPlayerOffset) + r_u32(LOS_ADDR_gameObjectsInfo) + 52u);
    __asm__("" : "=r"(entry_index) : "0"(entry_index));
    state.player = (int32_t)entry_index;

    while (1)
    {
        w_s16(LOS_ADDR_getNPCIndex, r_s16(LOS_ADDR_SfHalf_80116A06));
        v5 = -1;
        for (v4 = r_s16(LOS_ADDR_getNPCIndex); v4 < 6; ++v4) {
            v5 = (int32_t)r_u32(LOS_ADDR_npcList + 4u * (uint32_t)v4);
            if (v5 >= 0) {
                w_s16(LOS_ADDR_getNPCIndex, v4 + 1);
                break;
            }
        }
        if (v5 < 0) {
            w_s16(LOS_ADDR_getNPCIndex, 0); {register int remaining __asm__("$22")=state.passes; __asm__("" : "=r"(remaining) : "0"(remaining), "m"(r_s16(LOS_ADDR_getNPCIndex))); --remaining; __asm__("" : : "r"(remaining)); state.passes=remaining;}
            if (state.passes == 0) {
                w_s16(LOS_ADDR_SfHalf_80116A06, 0);
                goto LABEL_201;
            }
            if (++r_s16(LOS_ADDR_SfHalf_80116914) > 0)
                w_s16(LOS_ADDR_SfHalf_80116914, -1);
            if ((uint32_t)v5 != r_u32(LOS_ADDR_gPlayerOffset)) {
                v5 = (int32_t)r_u32(LOS_ADDR_gPlayerOffset);
            } else {
                for (v4 = 0; v4 < 6; ++v4) {
                    v5 = (int32_t)r_u32(LOS_ADDR_npcList + 4u * (uint32_t)v4);
                    if (v5 >= 0) {
                        w_s16(LOS_ADDR_getNPCIndex, v4 + 1);
                        break;
                    }
                }
                if (v5 < 0) {
                    w_s16(LOS_ADDR_getNPCIndex, 0);
                    goto LABEL_201;
                }
            }
        }
        v7 = (int32_t)((uint32_t)v5 << 2);
    LABEL_21:
        v13 = (int32_t)r_u32(LOS_ADDR_gameObjectsInfo);
        v14 = (int16_t)r_u16(LOS_ADDR_gSysInfo);
        v15 = (int32_t)r_u32((uint32_t)v13 + 76u * (uint32_t)v5 + 52u);
        w_u16((LOS_ADDR_SfHalf_80116A06), r_u16(LOS_ADDR_getNPCIndex));
        if (v14 == 9)
        {
            v16 = (int16_t)r_u16((uint32_t)v15 + 2u);
            if (v16 != 666)
            {
                entry_index = r_u32((uint32_t)v13 + 76u * (uint32_t)v16);
                __asm__ ("" : "=r"(entry_index) : "0"(entry_index));

            }
            if (v16 != 666 && (int16_t)r_u16(20u * entry_index + r_u32(LOS_ADDR_gameObjectsModelInfo)) == 3)
            {
                v17 = (int32_t)r_u32((uint32_t)v15 + 20u);
                v19 = (int32_t)(r_u32((uint32_t)v17 + 4u) >> 3);
                ChopperTargeting((int32_t *)(v17 + 212u), (uint8_t *)v95);
                v20 = (uint8_t)v95[0];
                if ((v19 & 1) != v20)
                {
                    if (v20)
                    {
                        InterfaceAddNPC((int16_t)r_u16((uint32_t)v15 + 2u));
                    }
                    else if (r_u32((uint32_t)v15 + 28u))
                    {
                        InterfaceRemoveNPC((int16_t)r_u16((uint32_t)v15 + 2u));
                    }
                    { register uint32_t mask __asm__("$4")=~(1u<<3);
    register uint32_t root __asm__("$5");
    register uint32_t prior __asm__("$3");
    uint32_t bit;
    __asm__("" : : "r"(mask));
    bit=(uint8_t)v95[0];
    root=r_u32((uint32_t)v15+20u);

    prior=r_u32(root+4u);

    w_u32(root+4u,(prior & mask) | ((bit&1u)<<3)); }
                    v20 = (uint8_t)v95[0];
                }
                if (!v20)
                    { register int32_t missing __asm__("$2")=-1; { register uint32_t current __asm__("$22")=(uint32_t)state.player;__asm__("" : "=r"(current) : "0"(current), "r"(missing));w_s16(r_u32(current+20u),missing);} }
                result = r_u16(LOS_ADDR_getNPCIndex);
                w_u16((LOS_ADDR_SfHalf_80116A06), (uint16_t)result);
                return;
            }
            if ((uint32_t)v5 != r_u32(LOS_ADDR_gPlayerOffset) && (r_u32(r_u32((uint32_t)v15 + 12u) + 404u) & 0x100000u) == 0u && (int16_t)r_u16((LOS_ADDR_SfHalf_80116914)) < 0)
                goto LABEL_200;
        }
        if (!(uint8_t)EGSDisplayHMDInActiveSector(r_u32((uint32_t)v15 + 8u)))
        {
        r_u32(r_u32((uint32_t)v15 + 20u) + 4u) &= ~2u;
        r_u32(r_u32((uint32_t)v15 + 20u) + 4u) &= ~16u;
        r_u32(r_u32((uint32_t)v15 + 20u) + 4u) &= ~32u;
        w_u16(r_u32((uint32_t)v15 + 28u) + 54u, 0u);
        v21 = (int32_t)r_u32((uint32_t)v15 + 28u);
        if ((r_u32((uint32_t)v21 + 32u) & 0x20u) == 0u)
            goto LABEL_200;
        if (r_u8((uint32_t)v21 + 79u) >= 0x51u)
        {
            NPCDeactivateGenerated((uint8_t *)v15);
            goto LABEL_200;
        }
        if (!r_s16(LOS_ADDR_SfHalf_80116914))
            goto LABEL_201;
            goto LABEL_200;
        }
        {
            if (v1) goto LABEL_201;
            { int32_t phase=r_s16(LOS_ADDR_SfHalf_80116914); if (phase < 0)
            {
                v15 = (int32_t)r_u32(76u * (uint32_t)v5 + r_u32(LOS_ADDR_gameObjectsInfo) + 52u);
                v23 = r_u32((uint32_t)v15 + 12u);
                v99 = *(const SfTransformVector4 *)(v23 + 268u);
                v99.y = (int32_t)((uint32_t)v99.y + 32u);
                { register uint32_t camera __asm__("$4")=r_u32(LOS_ADDR_gCamera); __asm__("" : : "r"(camera)); status_root=camera; }

                camera_vector.x = (int32_t)r_u32(r_u32(r_u32(status_root)) + 20u);
                camera_vector.y = (int32_t)r_u32(r_u32(r_u32(status_root)) + 24u);
                v27 = (int32_t)r_u32(r_u32(r_u32(status_root)) + 28u);
                v28 = (int32_t)(0u - (uint32_t)camera_vector.y);
                camera_vector.y = v28;
                camera_vector.z = v27;
                if ((r_u8(r_u32((uint32_t)v15 + 8u) + 11u) & 0x20u) == 0u)
                    camera_vector.y = (int32_t)((uint32_t)v28 - 134u);
                point_request[0] = (uint32_t)(&camera_vector);
                point_request[2] = 666u;
                point_request[1] = (uint32_t)(&v99);
                point_request[3] = 0u;
                point_request[7] = (uint32_t)(&v111);
                point_request[8] = 0u;
                point_request[9] = 0u;
                point_request[10] = 0u;
                point_request[11] = 0u;
                point_request[12] = 0u;
                _LOSPoint2Point(point_request);
                v1 = 1;
                if (!v111)
                {
                    register uint32_t v30 __asm__("$6");
                    register int32_t v31 __asm__("$4");
                    register uint32_t v29 __asm__("$5");
                    register uint32_t count_initial __asm__("$2") = r_u32(LOS_ADDR_losSortedCount);
                    __asm__ ("" : "=r"(count_initial) : "0"(count_initial));
                    list_count = count_initial;
                    v29 = 0;
                    if (v29 < list_count)
                    {
                        register uint32_t infos __asm__("$8") = r_u32(LOS_ADDR_gameObjectsInfo);
                        register uint32_t hitType __asm__("$9") = 2u;
                        register uint32_t count __asm__("$7") = list_count;
                        __asm__ ("" : "=r"(infos) : "0"(infos));
                        entry_table = infos;
                        __asm__ ("" : "=r"(count) : "0"(count));
                        __asm__ ("" : "=r"(hitType) : "0"(hitType));

                        v30 = LOS_ADDR_losHitsSorted; __asm__("" : : "r"(v30));
                        do
                        {
                            v31 = (int32_t)r_u32(v30); __asm__("" : : "r"(v31));
                            v32 = -1;
                            if (v31 && r_u32((uint32_t)v31 + 8u) == 1u)
                                v32 = r_u16(r_u32((uint32_t)v31 + 72u) + 20u) & 0x3FF;
                            if (v32 < 0)
                            {
                                register uint32_t kind __asm__("$2") = r_u32((uint32_t)v31 + 8u);__asm__("" : : "r"(kind));status_word=kind;
                                ++v29;
                                if (status_word != hitType)
                                    break;
                            }
                            else
                            {
                                if ((uint32_t)r_u8(r_u32(entry_table + 76u * (uint32_t)v32 + 52u) + 34u) - 1u >= 2u)
                                    break;
                                { register int32_t actorId __asm__("$2")=r_s16((uint32_t)v15 + 2u);__asm__("" : : "r"(actorId));entry_state=(uint32_t)actorId; }
                                ++v29;
                                if ((uint32_t)v32 == entry_state)
                                {
                                    v111 = 1;
                                    break;
                                }
                            }
                            v30 += 4u;
                        } while (v29 < count);
                    }
                }
                { register uint32_t mask __asm__("$4")=~(1u<<5);
    register uint32_t root __asm__("$5");
    register uint32_t prior __asm__("$3");
    uint32_t bit;
    __asm__("" : : "r"(mask));
    bit=(uint8_t)v111;
    root=r_u32((uint32_t)v15+20u);

    prior=r_u32(root+4u);

    w_u32(root+4u,(prior & mask) | ((bit&1u)<<5)); }
                v33 = (int32_t)r_u32((uint32_t)v15 + 16u);
                if ((r_u32((uint32_t)v33 + 4u) & 0x80u) != 0u || r_u8((uint32_t)v33 + 8u) == 8u || r_u8((LOS_ADDR_gPlayerRadioFlag)))
                {
                    v34 = (int32_t)r_u32((uint32_t)v15 + 8u);
                    v35 = -16;
                }
                else
                {
                    v35 = GetSortOrder((uint8_t *)r_u32((uint32_t)v15 + 8u));
                    v34 = (int32_t)r_u32((uint32_t)v15 + 8u);
                }
                w_u16((uint32_t)v34 + 22u, (uint16_t)v35);
                if (!v111 && r_u32(r_u32(LOS_ADDR_losHitsSorted) + 4u) < 0x80u)
                {
                    entry_index = r_u32((uint32_t)v15 + 8u);
                    w_u8(entry_index + 11u, r_u8(entry_index + 11u) & 0xBFu);
                    if ((int16_t)r_u16(r_u32((uint32_t)v15 + 24u) + 8u) == -1)
                    {
                        entry_index = r_u32((uint32_t)v15 + 8u);
                        w_u8(entry_index + 11u, r_u8(entry_index + 11u) & 0xDFu);
                    }
                    goto LABEL_200;
                }
                entry_index = r_u32((uint32_t)v15 + 8u);
                w_u8(entry_index + 11u, r_u8(entry_index + 11u) | 0x40u);
                if (!(r_u32(r_u32((uint32_t)v15 + 20u) + 4u) & 8u)
                    && v111 && (uint32_t)v5 != r_u32(LOS_ADDR_gPlayerOffset)
                    && (r_u8(r_u32((uint32_t)v15 + 8u) + 8u) & 0x40u))
                {
                    if ((int16_t)r_u16(r_u32((uint32_t)v15 + 24u) + 8u) <= 0)
                        goto health_zero;
                    if (GameCameraGetMode() != 11)
                        NPCSetLOSFirstSeen((uint8_t *)v15, 1, 1);
                }
                if ((int16_t)r_u16(r_u32((uint32_t)v15 + 24u) + 8u) > 0)
                    goto LABEL_200;
            health_zero:
                entry_index = r_u32((uint32_t)v15 + 8u);
                w_u8(entry_index + 11u, r_u8(entry_index + 11u) | 0x20u);
                goto LABEL_200;
            }
            v36 = 0;
            if (phase) goto LABEL_200; }
            v37 = (int16_t)r_u16(r_u32((uint32_t)v15 + 24u) + 8u);
            v38 = 0;
            v139 = 0;
            v126[0] = 0;
            if (v37 <= 0)
            {
                v39 = (int32_t)r_u32((uint32_t)v15 + 28u);
                if (v39)
                {
                    if (!r_u8((uint32_t)v39 + 65u))
                        goto LABEL_200;
                }
            }
            v40 = (int32_t)r_u32(76u * (uint32_t)v5 + r_u32(LOS_ADDR_gameObjectsInfo) + 52u);
            v41 = r_u32((uint32_t)v40 + 20u);

            if ((uint32_t)v5 != r_u32(LOS_ADDR_gPlayerOffset))
            {
                v42 = (int32_t)r_u32((uint32_t)v40 + 28u);
                v43 = (int32_t)r_u32((uint32_t)v42 + 32u);
                { register uint32_t toggle __asm__("$5")=0x800000u;
 __asm__("" : : "r"(toggle)); v44 = (v43 & toggle) == 0 ? v43 | toggle : v43 & 0xFF7FFFFF; }
                w_u32((uint32_t)v42 + 32u, v44);
                entry_state = (uint32_t)(int32_t)(int16_t)r_u16(r_u32((uint32_t)v40 + 20u));
                if (entry_state != r_u32(LOS_ADDR_gPlayerOffset) && (uint32_t)v5 != (uint32_t)(int32_t)(int16_t)r_u16(r_u32(r_u32(LOS_ADDR_gObjPlayer) + 20u)) && (r_u32(r_u32((uint32_t)v40 + 28u) + 32u) & 0x800000u) != 0u)
                {
                    if (v5 != 666)
                    {
                        entry_index = r_u32(76u * (uint32_t)v5 + r_u32(LOS_ADDR_gameObjectsInfo));
                        __asm__ ("" : "=r"(entry_index) : "0"(entry_index));
                        v45 = (int16_t)r_u16(20u * entry_index + r_u32(LOS_ADDR_gameObjectsModelInfo));
                    }
                    else
                        v45 = 666;
                    if (v45 != 53 && v45 != 76 && v45 != 92)
                        v38 = 1;
                }
            }

            if (v38)
            {
                uint32_t stack_tmp;
                position_vector.x = (int32_t)r_u32(r_u32(r_u32(r_u32((uint32_t)v40 + 8u) + 24u)) + 20u);
                position_vector.y = (int32_t)r_u32(r_u32(r_u32(r_u32((uint32_t)v40 + 8u) + 24u)) + 24u);
                stack_tmp = r_u32(r_u32((uint32_t)v40 + 8u) + 24u);
                target_root = r_u32(LOS_ADDR_gObjPlayer);
                stack_tmp = r_u32(stack_tmp);
                v46 = (int32_t)r_u32(stack_tmp + 28u);
                position_vector.y = (int32_t)(0u - (uint32_t)position_vector.y - 8u);
                position_vector.z = v46;
                {register int32_t coord __asm__("$6")=(int32_t)r_u32(r_u32(r_u32(r_u32(target_root + 8u) + 24u)) + 20u);  relative_vector[0]=coord;
                relative_vector[1] = (int32_t)r_u32(r_u32(r_u32(r_u32(target_root + 8u) + 24u)) + 24u);
                stack_tmp = r_u32(target_root + 8u);
                __asm__("" : "=r"(coord) : "0"(coord), "m"(relative_vector[1]), "r"(stack_tmp));coord = (int32_t)((uint32_t)coord - (uint32_t)position_vector.x);
                __asm__("" : "=r"(stack_tmp) : "0"(stack_tmp), "r"(coord));stack_tmp = r_u32(stack_tmp + 24u);
                stack_tmp = r_u32(stack_tmp);

                v47 = (int32_t)r_u32(stack_tmp + 28u);
                relative_vector[1]=(int32_t)(0u-(uint32_t)relative_vector[1]-8u); relative_vector[2] = v47;
                relative_vector[0] = coord;
v47 = (int32_t)((uint32_t)v47 - (uint32_t)v46);
                relative_vector[2] = v47;
                __asm__ ("" : : "m"(direction));
                }
initial_request[0] = (uint32_t)(&position_vector);
                initial_request[4] = (uint32_t)(relative_vector);
                initial_request[6] = 6400u;
                relative_vector[1] = (int32_t)((uint32_t)relative_vector[1] - (uint32_t)position_vector.y);
                initial_request[2] = 0u;
                initial_request[3] = 0u;
                initial_request[7] = (uint32_t)(v126);
                initial_request[8] = 0u;
                initial_request[9] = 0u;
                initial_request[10] = 0u;
                initial_request[11] = 0u;
                initial_request[12] = 0u;
                _LOSPointAlongDirection(initial_request);
                if (!(uint8_t)v126[0])
                    v126[0] = (uint8_t)NPCLosToPCProcess(v5, r_u32(LOS_ADDR_gPlayerOffset));
                if ((r_u32(v41 + 4u) & 8u) == 0u && (uint8_t)v126[0] && (uint32_t)v5 != r_u32(LOS_ADDR_gPlayerOffset) && (r_u8(r_u32((uint32_t)v40 + 8u) + 8u) & 0x40u) != 0u && (int16_t)r_u16(r_u32((uint32_t)v40 + 24u) + 8u) > 0)
                {
                    NPCSetLOSFirstSeen((uint8_t *)v40, 1, 1);
                }
                v1 = 1;
                goto LABEL_187;
            }
            if ((uint32_t)v5 != r_u32(LOS_ADDR_gPlayerOffset) && (r_u32(r_u32((uint32_t)v40 + 20u) + 4u) & 8u) == 0u)
            {
                v48 = (int32_t)r_u32((uint32_t)v40 + 28u);

                if ((r_u32((uint32_t)v48 + 32u) & 0x800000u) != 0u && !r_u8((uint32_t)v48 + 65u) && (int16_t)r_u16(r_u32((uint32_t)v40 + 24u) + 8u) > 0)
                {
                    { uint32_t src;src = r_u32(r_u32((uint32_t)v40 + 8u) + 24u);

                    alternate_endpoint.x = (int32_t)r_u32(r_u32(src) + 20u);
                    src = r_u32(r_u32((uint32_t)v40 + 8u) + 24u);
                    alternate_endpoint.y = (int32_t)r_u32(r_u32(src) + 24u);
                    src = r_u32(r_u32((uint32_t)v40 + 8u) + 24u);
                    camera_root = r_u32(LOS_ADDR_gCamera);
                    src = r_u32(src);
                    v49 = (int32_t)r_u32(src + 28u);
                    alternate_endpoint.y = (int32_t)(0u - (uint32_t)alternate_endpoint.y - 8u);
                    alternate_endpoint.z = v49;
                     }
alternate_origin.x = (int32_t)r_u32(r_u32(r_u32(camera_root)) + 20u);
                    alternate_origin.y = (int32_t)r_u32(r_u32(r_u32(camera_root)) + 24u);
                    { uint32_t root=r_u32(camera_root);coordinate_root=root; }
                    coordinate_root = r_u32(coordinate_root);

                    { uint32_t cached=(int32_t)r_u32(coordinate_root + 28u);  v50=cached; }
                    result_request[0] = (uint32_t)(&alternate_origin);
                    result_request[1] = (uint32_t)(&alternate_endpoint);
                    alternate_origin.y = (int32_t)(0u - (uint32_t)alternate_origin.y); result_request[2] = 0u;
                    alternate_origin.z = v50;
                    result_request[3] = (uint32_t)v40;
                    result_request[7] = (uint32_t)(&v138);
                    result_request[8] = 0u;
                    result_request[9] = 0u;
                    result_request[10] = 0u;
                    result_request[11] = 0u;
                    result_request[12] = 0u;
                    _LOSPoint2Point(result_request);
                    v1 = 1;
                    if ((r_u32(r_u32((uint32_t)v40 + 20u) + 4u) & 8u) == 0u && (uint8_t)v138 && (r_u8(r_u32((uint32_t)v40 + 8u) + 8u) & 0x40u) != 0u && GameCameraGetMode() != 11)
                    {
                        NPCSetLOSFirstSeen((uint8_t *)v40, 1, 1);
                    }
                    goto LABEL_200;
                }
            }
            v51 = (int16_t)r_u16(r_u32((uint32_t)v40 + 20u));
            if (v51 >= 0)
            {
                uint32_t records = r_u32(LOS_ADDR_gameObjectsInfo);
                v15 = (int32_t)r_u32(76u * (uint32_t)v51 + records + 52u);
                if (v15)
                {
                    if ((r_u32(r_u32((uint32_t)v15 + 8u) + 24u) != 0u
                            && r_u32(r_u32((uint32_t)v40 + 8u) + 24u) != 0u)
                            || ((v52 = (int32_t)r_u32((uint32_t)v40 + 28u))
                            && (r_u32((uint32_t)v52 + 32u) & 0x1000000u) != 0u
                            && (uint32_t)(int16_t)r_u16((uint32_t)v15 + 2u)
                               == r_u32(76u * (uint32_t)(int16_t)r_u16((uint32_t)v40 + 2u) + records + 48u)))
                    {
                        if ((uint32_t)(int16_t)r_u16((uint32_t)v15 + 2u) == r_u32(LOS_ADDR_gPlayerOffset) && r_u32((LOS_ADDR_mLosOverride+12u)))
                        {
                            relative_vector[0] = (int32_t)r_u32((LOS_ADDR_mLosOverride));
                            relative_vector[1] = (int32_t)r_u32((LOS_ADDR_mLosOverride+4u));
                            relative_vector[2] = (int32_t)r_u32((LOS_ADDR_mLosOverride+8u));
                        }
                        else
                        {
                            if ((uint32_t)r_u8((uint32_t)v15 + 34u) - 1u < 2u)
                            {
                                relative_vector[0] = (int32_t)r_u32(r_u32(r_u32(r_u32((uint32_t)v15 + 8u) + 24u)) + 20u);
                                relative_vector[1] = (int32_t)r_u32(r_u32(r_u32(r_u32((uint32_t)v15 + 8u) + 24u)) + 24u);
                                v53 = (int32_t)r_u32(r_u32(r_u32(r_u32((uint32_t)v15 + 8u) + 24u)) + 28u);
                                v54 = (int32_t)(0u - (uint32_t)relative_vector[1] - 8u);
                                relative_vector[1] = v54;
                                relative_vector[2] = v53;
                            }
                            else
                            {
                                relative_vector[0] = (int32_t)r_u32(r_u32(r_u32((uint32_t)v15 + 8u) + 12u) + 20u);
                                relative_vector[1] = (int32_t)r_u32(r_u32(r_u32((uint32_t)v15 + 8u) + 12u) + 24u);
                                v53 = (int32_t)r_u32(r_u32(r_u32((uint32_t)v15 + 8u) + 12u) + 28u);
                                v54 = (int32_t)(0u - (uint32_t)relative_vector[1]);
                                relative_vector[1] = v54;
                                relative_vector[2] = v53;
                            }

                        }
                        position_vector.x = (int32_t)r_u32(r_u32(r_u32(r_u32((uint32_t)v40 + 8u) + 24u)) + 20u);
                        position_vector.y = (int32_t)r_u32(r_u32(r_u32(r_u32((uint32_t)v40 + 8u) + 24u)) + 24u);
                        {
                            register uint32_t frame __asm__("$2") = r_u32(r_u32(r_u32((uint32_t)v40 + 8u) + 24u));
                            __asm__ ("" : "=r"(frame) : "0"(frame), "r"(v1));
                            coordinate_root = frame;
                        }
                        { register int32_t pz __asm__("$5"); v1 = 1;
                        pz = (int32_t)r_u32(coordinate_root + 28u); __asm__ volatile("" : : "r"(pz), "m"(position_vector.y));
                        __asm__ ("" : "=r"(pz) : "0"(pz), "m"(relative_vector[0]));
                        relative_vector[0] = (int32_t)((uint32_t)relative_vector[0] - (uint32_t)position_vector.x);
                        {int32_t dy = (int32_t)(0u - (uint32_t)position_vector.y); __asm__("" : "=r"(dy) : "0"(dy), "m"(relative_vector[0]));position_vector.y=(int32_t)((uint32_t)dy-8u);}
                        __asm__("" : "=r"(pz) : "0"(pz), "m"(position_vector.y));position_vector.z = pz;
                        relative_vector[1] = (int32_t)((uint32_t)relative_vector[1] - (uint32_t)position_vector.y);
                        relative_vector[2] = (int32_t)((uint32_t)relative_vector[2] - (uint32_t)pz);
}
                    }
                }
            }
            if (!v1)
            {
                v1 = 1;
                if ((uint32_t)r_u8((uint32_t)v40 + 34u) - 1u < 2u)
                {
                    position_vector.x = (int32_t)r_u32(r_u32(r_u32(r_u32((uint32_t)v40 + 8u) + 24u)) + 20u);
                    position_vector.y = (int32_t)r_u32(r_u32(r_u32(r_u32((uint32_t)v40 + 8u) + 24u)) + 24u);
                    v56 = (int32_t)r_u32(r_u32(r_u32(r_u32((uint32_t)v40 + 8u) + 24u)) + 28u);
                    position_vector.y = (int32_t)(0u - (uint32_t)position_vector.y - 8u);
                    position_vector.z = v56;
                    if ((uint32_t)(int16_t)r_u16((uint32_t)v40 + 2u) == r_u32(LOS_ADDR_gPlayerOffset) && (r_u32(r_u32((uint32_t)v40 + 16u)) & 0x2000000u) != 0u)
                    {
                        {register uint32_t view __asm__("$3")=r_u32(LOS_ADDR_gCamera);

                        relative_vector[0] = (int16_t)r_u16(r_u32(r_u32(view)) + 4u);
                        relative_vector[1] = (int16_t)r_u16(r_u32(r_u32(view)) + 10u);
                        v57 = (int16_t)r_u16(r_u32(r_u32(view)) + 16u);
                        __asm__("" : : "r"(view)); relative_vector[1] = 0;
                        }
goto LABEL_138;
                    }
                    if ((r_u32(r_u32((uint32_t)v40 + 16u)) & 0x1000120u) == 288u)
                    {
                        matrix_values[0] = r_u16(r_u32(r_u32(r_u32((uint32_t)v40 + 8u) + 24u) + 32u) + 0u);
                        matrix_values[1] = (uint16_t)(0u - r_u16(r_u32(r_u32(r_u32((uint32_t)v40 + 8u) + 24u) + 32u) + 2u));
                        matrix_values[2] = r_u16(r_u32(r_u32(r_u32((uint32_t)v40 + 8u) + 24u) + 32u) + 4u);
                        matrix_values[3] = (uint16_t)(0u - r_u16(r_u32(r_u32(r_u32((uint32_t)v40 + 8u) + 24u) + 32u) + 6u));
                        matrix_values[4] = r_u16(r_u32(r_u32(r_u32((uint32_t)v40 + 8u) + 24u) + 32u) + 8u);
                        matrix_values[5] = (uint16_t)(0u - r_u16(r_u32(r_u32(r_u32((uint32_t)v40 + 8u) + 24u) + 32u) + 10u));
                        matrix_values[6] = r_u16(r_u32(r_u32(r_u32((uint32_t)v40 + 8u) + 24u) + 32u) + 12u);
                        matrix_values[7] = (uint16_t)(0u - r_u16(r_u32(r_u32(r_u32((uint32_t)v40 + 8u) + 24u) + 32u) + 14u));
                        matrix_values[8] = r_u16(r_u32(r_u32(r_u32((uint32_t)v40 + 8u) + 24u) + 32u) + 16u);
                        relative_vector[0] = (int32_t)(int16_t)matrix_values[1];
                        relative_vector[1] = (int32_t)(int16_t)matrix_values[4];
                        relative_vector[2] = (int32_t)(int16_t)matrix_values[7];
                        relative_vector[0] = -relative_vector[0];
                        relative_vector[1] = -relative_vector[1];
                        relative_vector[2] = -relative_vector[2];
                        goto LABEL_139;
                    }
                }
                else
                {
                    position_vector.x = (int32_t)r_u32(r_u32(r_u32((uint32_t)v40 + 8u) + 12u) + 20u);
                    position_vector.y = (int32_t)r_u32(r_u32(r_u32((uint32_t)v40 + 8u) + 12u) + 24u);
                    v61 = (int32_t)r_u32(r_u32(r_u32((uint32_t)v40 + 8u) + 12u) + 28u);
                    position_vector.y = (int32_t)(0u - (uint32_t)position_vector.y);
                    position_vector.z = v61;
                }
                relative_vector[0] = (int16_t)r_u16(r_u32(r_u32((uint32_t)v40 + 8u) + 12u) + 4u);
                relative_vector[1] = (int16_t)r_u16(r_u32(r_u32((uint32_t)v40 + 8u) + 12u) + 10u);
                v57 = (int16_t)r_u16(r_u32(r_u32((uint32_t)v40 + 8u) + 12u) + 16u);
                relative_vector[1] = (int32_t)(0u - (uint32_t)relative_vector[1]);
            LABEL_138:
                relative_vector[2] = v57;
            LABEL_139:
                v15 = 0;
            }
            /* Point tokens and query outputs use the ordinary native ABI */
            result_request[0] = (uint32_t)(&position_vector);
            result_request[4] = (uint32_t)(&relative_vector[0]);
            result_request[6] = 6400u;
            result_request[7] = (uint32_t)(v126);
            result_request[8] = v41 + 100u;
            result_request[9] = v41 + 132u;
            result_request[11] = (uint32_t)(&v139);
            result_request[2] = (uint32_t)v40;
            result_request[3] = 0u;
            result_request[10] = 0u;
            result_request[12] = (uint32_t)&window;
            /* The wrapper writes word1 and both consumers ignore word5 */
            _LOSPointAlongDirection(result_request);
            v62 = 0;
            if (v62 >= r_u32(LOS_ADDR_losSortedCount))
                goto LABEL_162;
            while (1)
            {
                v64 = (int32_t)r_u32(LOS_ADDR_losHitsSorted + 4u*(uint32_t)v62);
                v65 = -1;
                if (v64 && r_u32((uint32_t)v64 + 8u) == 1u)
                    v65 = r_u16(r_u32((uint32_t)v64 + 72u) + 20u) & 0x3FFu;
                if (v65 != v5)
                {
                    v36 = (uint32_t)v64;
                    if (v65 >= 0)
                    {
                        v66 = (int32_t)r_u32(76u * (uint32_t)v65 + r_u32(LOS_ADDR_gameObjectsInfo) + 52u);
                        if (v15 && v65 == (int16_t)r_u16((uint32_t)v15 + 2u))
                        {
                            if ((uint32_t)r_u8((uint32_t)v66 + 34u) - 1u < 2u)
                                HMDLOSLoop((uint8_t *)r_u32((uint32_t)v66 + 8u));
                            *(SfTransformVector4 *)(v41 + 100u) = *(const SfTransformVector4 *)(v36 + 32u);
                            *(SfTransformVector4 *)(v41 + 132u) = *(const SfTransformVector4 *)(v36 + 16u);
                            v126[0] = 1;
                            if ((uint32_t)v62 + 1u < r_u32(LOS_ADDR_losSortedCount))
                                v36 = r_u32((LOS_ADDR_losHitsSorted+4u) + 4u * (uint32_t)v62);
                            else
                                v36 = 0;
                            goto LABEL_162;
                        }
                        {
                            register uint32_t kindNow __asm__("$2")=r_u8((uint32_t)v66+34u); register uint32_t typ __asm__("$22")=2u; __asm__("" : : "r"(kindNow)); __asm__("" : "=r"(typ) : "0"(typ)); if(kindNow==typ){
if (HMDLOSLoop((uint8_t *)r_u32((uint32_t)v66 + 8u)))
                            {
                                LABEL_155:
                                __asm__ volatile("" : : : "memory"); v126[0] = 0;
                                goto LABEL_162;
                            }
                        }
                        else
                        {
                            if (v65 == 666)
                                goto LABEL_155;
                            entry_index = r_u32(76u * (uint32_t)v65 + r_u32(LOS_ADDR_gameObjectsInfo));
                            if ((int16_t)r_u16(20u * entry_index + r_u32(LOS_ADDR_gameObjectsModelInfo)) != 66)
                            {
                                v126[0] = 0;
                                goto LABEL_162;
                            }
                        }
                    }
                    }
                    else
                    {
                        register uint32_t hit __asm__("$2") = r_u32(v36+8u); register uint32_t typ __asm__("$22") = 2u; __asm__("" : : "r"(hit)); __asm__("" : "=r"(typ) : "0"(typ));
                        if (hit != typ)
                        {
                            goto LABEL_155;
                        }
                        v36 = 0;
                    }
                }
                v62 = (int32_t)((uint32_t)v62 + 1u);
                if ((uint32_t)v62 >= r_u32(LOS_ADDR_losSortedCount))
                    goto LABEL_162;
            }
                        LABEL_162:
                            if (v36)
                            {
                                *(SfTransformVector4 *)(v41 + 116u) = *(const SfTransformVector4 *)(v36 + 32u);
                                *(SfTransformVector4 *)(v41 + 148u) = *(const SfTransformVector4 *)(v36 + 16u);
                                { int32_t tag = r_s16(r_u32(v36 + 76u) + 2u); __asm__("" : "=r"(tag) : "0"(tag)); w_u16(v41 + 96u, tag & 0x3F); }
                                v79 = -1;
                                if (r_u32(v36 + 8u) == 1u)
                                    v79 = r_u16(r_u32(v36 + 72u) + 20u) & 0x3FFu;
                                if (v79 >= 0 && v79 < (int32_t)r_u32(LOS_ADDR_gLevelGameObjCount))
                                    w_s16(v41 + 92u, v79);
                                else
                                    w_s16(v41 + 92u, -1);
                            }
                            else
                            {
                                GTEMath_VectorNormal((uint32_t)(&relative_vector[0]), (uint32_t)(&relative_vector[0]));
                                w_u32(v41 + 148u, (uint32_t)relative_vector[0]);
                                w_u32(v41 + 152u, (uint32_t)relative_vector[1]);
                                w_u32(v41 + 156u, (uint32_t)relative_vector[2]);
                                w_u32(v41 + 116u, (uint32_t)position_vector.x + (uint32_t)relative_vector[0]);
                                w_u32(v41 + 120u, (uint32_t)position_vector.y + (uint32_t)relative_vector[1]);
                                v80 = position_vector.z;
                                v81 = relative_vector[2];
                                w_s16(v41 + 92u, -1);
                                w_u16(v41 + 96u, 25u);
                                w_u32(v41 + 124u, (uint32_t)v80 + (uint32_t)v81);
                            }
                            /* Port note: the no-target path through LABEL_139 sets v15 to 0 and can still reach the
                             * v15 + 2 reads below. Retail has no check, so a PS1 reads the halfword at address 2,
                             * which is main RAM used by the BIOS and has no memory protection. This is a possible
                             * path, not an observed bug. A port needs an explicit check. */
                            selected_identity = (*(int16_t *)((uintptr_t)(uint32_t)v15 + 2u));
                            player_index = r_u32(LOS_ADDR_gPlayerOffset);
                            if ((uint32_t)selected_identity == player_index)
                            {
                                if (r_u32((LOS_ADDR_mLosOverride+12u)))
                                {
                                    if (!v126[0])
                                    {
                                        EGSGeometry_GetFuzzyDistancePoint2Point((uint32_t)(&position_vector), v41 + 116, (uint32_t)(&v140));
                                        if ((int16_t)r_u16(r_u32((uint32_t)v40 + 28u) + 44u) < v140)
                                            v126[0] = 1;
                                    }
                                }
                            }
                            { register uint32_t mask __asm__("$4")=0xFFFFFFFDu; register uint32_t prior __asm__("$3"); __asm__("" : : "r"(mask)); prior=r_u32(v41 + 4u); __asm__("" : : "r"(prior)); w_u32(v41 + 4u, (prior & mask) | (((uint32_t)(uint8_t)v126[0] & 1u) << 1)); }


                            { register uint32_t obj_id __asm__("$2") = *(uint16_t *)((uintptr_t)(uint32_t)v15 + 2u);register uint32_t seen __asm__("$3") = (uint8_t)v139; w_u16(v41 + 90u,obj_id); if (seen && window.kind == 2u) {
                                w_u16(v41 + 94u, r_u16(window.obj + 2u));
                            } else {
                                w_s16(v41 + 94u, -1);
                            }
                            } __asm__ volatile("" : : : "memory");
                            if ((uint32_t)(*(int16_t *)((uintptr_t)(uint32_t)v15 + 2u)) == r_u32(LOS_ADDR_gPlayerOffset))
                            {
                                if ((r_u32(r_u32((uint32_t)v40 + 20u) + 4u) & 8u) != 0u)
                                    goto LABEL_185;
                                if (!v126[0])
                                    goto LABEL_186;
                                if ((r_u8(r_u32((uint32_t)v40 + 8u) + 8u) & 0x40u) != 0u && (int16_t)r_u16(r_u32((uint32_t)v40 + 24u) + 8u) > 0)
                                    NPCSetLOSFirstSeen((uint8_t *)v40, 1, 1);
                            LABEL_185:
                                if (!v126[0])
                                LABEL_186:
                                    v126[0] = (uint8_t)NPCLosToPCProcess(v5, r_u32(LOS_ADDR_gPlayerOffset));
                            LABEL_187:
                                { register uint32_t mask __asm__("$4")=~16u;
   register uint32_t prior __asm__("$2");
   register uint32_t seen __asm__("$3");
   __asm__("" : : "r"(mask));
   prior=r_u32(v41+4u);
   seen=(uint8_t)v126[0];

   w_u32(v41+4u,(prior & mask) | ((seen&1u)<<4)); }
                            }
                            else if ((uint32_t)(int16_t)r_u16((uint32_t)v40 + 2u) == r_u32(LOS_ADDR_gPlayerOffset))
                            {

                                if (v126[0])
                                { v82 = (int16_t)r_u16(v41 + 92u);
                                    if (v82 >= 0)
                                    {
                                        v83 = (int32_t)r_u32(76u * (uint32_t)v82 + r_u32(LOS_ADDR_gameObjectsInfo) + 52u);
                                        if (r_u8((uint32_t)v83 + 34u) == 2u)
                                        {
                                            /* Port note: with v15 == 0 this loads the word at address 28 (0x1C) and then reads the
                                             * byte 72 bytes past the pointer stored there. No path invariant rules this out: the
                                             * no-target path reaches it when the querying object is the player and a visible hit
                                             * has kind 2. Retail has no check; the PS1 result depends on what the BIOS keeps at 0x1C.
                                             * This is a possible path, not an observed bug. A port must guard or model low RAM. */
                                            if (r_u8(r_u32((uint32_t)v15 + 28u) + 72u))
                                                npcRequestKneel((uint8_t *)v15);
                                            if (r_u8(r_u32((uint32_t)v83 + 28u) + 72u))
                                                npcRequestKneelRelease((uint8_t *)v83);
                                        }
                                    }
                                }
                                if (v15)
                                {
                                    v84 = v126[0];
                                    if (!v126[0])
                                    {
                                        v84 = (uint8_t)NPCLosToPCProcess(r_u32(LOS_ADDR_gPlayerOffset), v5);
                                        v126[0] = v84;
                                    }
                                    { register uint32_t mask __asm__("$4")=~(1u<<4);
    register uint32_t root __asm__("$5");
    register uint32_t prior __asm__("$3");
    uint32_t bit;

    bit=(uint8_t)v126[0]; __asm__("" : : "r"(mask), "r"(bit));
    root=r_u32((uint32_t)v15+20u);

    prior=r_u32(root+4u);

    w_u32(root+4u,(prior & mask) | ((bit&1u)<<4)); }
                                }
                            }
                            goto LABEL_200;
        }
    LABEL_200:
        if (v1)
            goto LABEL_201;
    }
    w_u16(LOS_ADDR_getNPCIndex, 0u);
LABEL_201:
    if (v5 >= 0)
    {
        SF_SPAD_STACK_ENTER();
        {
            register int actor __asm__("$4") = v5;
            __asm__ ("" : "=r"(actor) : "0"(actor));
            NPCLosUpdateOtherStuff(actor);
        }
        SF_SPAD_STACK_LEAVE();
        if (r_u8(LOS_ADDR_SfByte_80116961))
            --r_u8(LOS_ADDR_SfByte_80116961);
    }
    NPCDoShootingSchedule();
}
#undef r_u8
#undef w_u8
#undef r_u16
#undef w_u16
#undef r_s16
#undef w_s16
#undef r_u32
#undef w_u32
#undef LOS_ADDR_SfByte_80116961
#undef LOS_ADDR_SfHalf_80116914
#undef LOS_ADDR_SfHalf_80116A06
#undef LOS_ADDR_gCamera
#undef LOS_ADDR_gExeTick
#undef LOS_ADDR_gLevelGameObjCount
#undef LOS_ADDR_gObjPlayer
#undef LOS_ADDR_gPlayerOffset
#undef LOS_ADDR_gPlayerRadioFlag
#undef LOS_ADDR_gSysInfo
#undef LOS_ADDR_gameObjectsInfo
#undef LOS_ADDR_gameObjectsModelInfo
#undef LOS_ADDR_getNPCIndex
#undef LOS_ADDR_losHitsSorted
#undef LOS_ADDR_losSortedCount
#undef LOS_ADDR_mLosOverride
#undef LOS_ADDR_npcList
#undef relative_vector
#undef position_vector
#undef camera_vector
#undef v111
#undef v138
#undef v139
#undef v140
#undef window
#undef point_request
#undef alternate_origin
#undef alternate_endpoint
#undef matrix_values
#undef initial_request
#endif


/* SF1 unit: demo_map_matches part 181 of 270 */
/* 0x800654F4: NPCInitSlot (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). Bind an NPC object to slot `slot`: target, movement and path-control records from the per-slot arrays, movement and CAS parameters (0x75C0, 0x18500, 0x1000, 0x333, 0x333), physics and collision defaults and a 160-frame slot timer. Loads the object's path (LevelGetPathInfo) and copies its next and current path points into the path controller. Retail adds a facing step: with NPC flag 0x20 at path point 0 it faces away from the first linked point (EGSFrameSetOrientation). Clears NPC flag 0x400, the NPC byte at +69 and the slot's flag byte. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void NPCInitSlot(void *objArg, int32_t slot)
{
    typedef struct SfNiPoint { int16_t x, y, z; uint8_t pad6[2]; int8_t links[4]; } SfNiPoint;
    typedef struct SfNiTarget { uint8_t pad0[2]; int16_t unk02; uint8_t pad4[176]; int32_t unkB4; int32_t unkB8; uint8_t pad188[28]; } SfNiTarget;
    typedef struct SfNiPathCtrl { uint8_t pad0[68]; uint8_t active; uint8_t pad69[3]; SfGteVector from; SfGteVector to; uint8_t pad104[240]; } SfNiPathCtrl;
    typedef struct SfNiMove { uint8_t pad0[408]; SfNiPathCtrl *pathCtrl; uint8_t pad412[12]; } SfNiMove;
    typedef struct SfNiNpc { uint8_t pad0[32]; uint32_t flags; uint8_t pad36[31]; uint8_t curPoint; uint8_t nextPoint; uint8_t unk45; uint8_t pad70[7]; int8_t slot; } SfNiNpc;
    typedef struct SfNiAnim { uint8_t pad0[12]; void *frame; } SfNiAnim;
    typedef struct SfNiObj { uint8_t pad0[2]; int16_t id; uint8_t pad4[4]; SfNiAnim *anim; SfNiMove *move; uint8_t pad16[4]; SfNiTarget *target; uint8_t pad24[4]; SfNiNpc *npc; } SfNiObj;
    extern SfNiTarget SfNpcTargetSlots[];
    extern SfNiMove SfNpcMoveSlots[];
    extern SfNiPathCtrl SfNpcPathCtrlSlots[];
    extern int32_t SfNpcSlotTimers[];
    extern uint8_t niSlotFlags[] __asm__("SfBytes_8011678C");
    extern SfNiPoint *niPath __asm__("pathInfo");
    extern void niTargetInit(void *obj, SfNiTarget *target, int32_t a, int32_t b) __asm__("TargetInitGobj");
    extern void niMoveInit(void *obj, int32_t a, int32_t b, int32_t c, int32_t d) __asm__("MovementGobjInit");
    extern void niMoveInitCas(void *obj, int32_t a, int32_t b, int32_t c, int32_t d, int32_t e, int32_t f) __asm__("MovementGobjInitCAS");
    extern void niPhysicsInit(void *obj, int32_t a, int32_t b) __asm__("PhysicsGobjBasicInit");
    extern void niCollisionInit(void *obj, uint32_t a, int32_t b, int32_t c, int32_t d, int32_t e) __asm__("CollisionGobjBasicInit");
    extern void niGetPathInfo(int32_t id, int32_t *start, SfNiPoint **path) __asm__("LevelGetPathInfo");
    extern void niSetOrientation(void *frame, void *a, SfGteVector *dir, void *b) __asm__("EGSFrameSetOrientation");
#define obj ((SfNiObj *)objArg)
    SfGteVector from;
    SfGteVector to;
    int32_t start;

    obj->npc->slot = slot;
    niTargetInit(obj, &SfNpcTargetSlots[slot], 2, 2);
    obj->target->unk02 = 1;
    obj->target->unkB4 = 0;
    obj->target->unkB8 = 0;
    obj->move = &SfNpcMoveSlots[slot];
    niMoveInit(obj, 0, 0, 0, 0);
    obj->move->pathCtrl = &SfNpcPathCtrlSlots[slot];
    niMoveInitCas(obj, 0x75C0, 0x18500, 0x1000, 0x333, 0x333, 0);
    niPhysicsInit(obj, -1, 1);
    niCollisionInit(obj, 0x80000001, 0, 0, -1, -1);
    SfNpcSlotTimers[slot] = 160;
    niGetPathInfo(obj->id, &start, &niPath);
    from.vx = niPath[obj->npc->nextPoint].x;
    from.vy = niPath[obj->npc->nextPoint].y;
    from.vz = niPath[obj->npc->nextPoint].z;
    to.vx = niPath[obj->npc->curPoint].x;
    to.vy = niPath[obj->npc->curPoint].y;
    to.vz = niPath[obj->npc->curPoint].z;
    obj->move->pathCtrl->active = 1;
    obj->move->pathCtrl->from = from;
    obj->move->pathCtrl->to = to;
    if ((obj->npc->flags & 0x20) && obj->npc->curPoint == 0) {
        SfGteVector here;
        SfGteVector dir;
        int32_t i;

        here.vx = niPath[0].x;
        here.vy = niPath[0].y;
        here.vz = niPath[0].z;
        for (i = 0; i < 3; i++) {
            int32_t link = ((int8_t *)niPath)[i + 8];
            if (link > 0) {
                dir.vx = niPath[link].x;
                dir.vy = niPath[link].y;
                dir.vz = niPath[link].z;
                break;
            }
        }
        dir.vx = here.vx - dir.vx;
        dir.vy = 0;
        dir.vz = here.vz - dir.vz;
        niSetOrientation(obj->anim->frame, NULL, &dir, NULL);
    }
    obj->npc->flags &= ~0x400;
    obj->npc->unk45 = 0;
    niSlotFlags[slot] = 0;
#undef obj
}
#endif


/* SF1 unit: main_a_retail part 145 of 278 */
/* NPCUninitSlot: retail 0x800658F4, 24 bytes; prototype 0x80065224 (SIPHON.MAP). */
void NPCUninitSlot(uint8_t *slot)
{
    (*(int8_t **)(slot + 28))[77] = -1;
    *(int32_t *)(slot + 20) = 0;
    *(int32_t *)(slot + 12) = 0;
}


/* SF1 unit: main_a_retail part 153 of 278 */
/* NPCListAdd: retail 0x8006590C, 108 bytes; prototype 0x8006523C (SIPHON.MAP). */
void NPCListAdd(uint8_t *gobj)
{
    extern int32_t npcList[];
    extern void NPCInitSlot(uint8_t *gobj, int32_t slot);
    int32_t slot = -1;
    int32_t i;
    for (i = 0; i < 6; i++) {
        if (npcList[i] < 0) {
            slot = i;
            break;
        }
    }
    npcList[slot] = *(int16_t *)(gobj + 2);
    NPCInitSlot(gobj, slot);
}


/* SF1 unit: npc_activation */
#include "sf/recovered.h"

#ifdef SF_PS1_MATCHING
/* US retail 0x800659B8 (NPCActivate in the prototype MAP). */
int32_t NPCActivate(int32_t id)
{
    typedef struct {
        uint8_t unused00[11], runtimeFlags, unused0c[10];
        int16_t refresh;
    } Actor;
    typedef struct {
        uint8_t unused00[6];
        int16_t state;
    } Status;
    typedef struct {
        uint8_t unused00[16];
        SfOffset4 focus;
        uint32_t flags;
        uint8_t unused24[18];
        int16_t timer;
        uint8_t unused38[11], alert, unused44[3], wakeDelay, burnMode;
        uint8_t unused49[5], offset, cooldown, counter, unused51, behavior;
    } NPC;
    typedef struct {
        uint8_t flags, unused01;
        int16_t id;
        uint8_t unused04[4];
        Actor *actor;
        uint32_t unused0c;
        uint32_t *casFlags;
        uint32_t unused14;
        Status *status;
        NPC *npc;
        uint8_t unused20, fogRange;
    } Object;
    typedef struct {
        int32_t model;
        uint8_t unused04[32];
        uint32_t flags;
        uint8_t unused28[8];
        int32_t hostage;
        Object *object;
        uint8_t unused38[20];
    } ObjectInfo;
    typedef struct {
        int16_t kind;
        uint8_t unused02[18];
    } Model;
    extern ObjectInfo *infos __asm__("gameObjectsInfo");
    extern Model *models __asm__("gameObjectsModelInfo");
    extern SfOffset4 playerPosition __asm__("pcPos");
    extern int16_t level[] __asm__("gSysInfo");
    extern int16_t firstSpecial[] __asm__("gLevelSpecificNpcID");
    extern int16_t secondSpecial[] __asm__("gLevelSpecificNpcID2");
    extern uint8_t levelAlert[] __asm__("gNPCLevelAlertFlag");
    extern int16_t specialTimer __asm__("SfInt16_80116A22");
    extern int32_t showRadar __asm__("gNpcAllOnRadarFlag");
    extern int32_t playerId[] __asm__("gPlayerOffset");
    extern void MovementAddGobj(void *);
    extern void CobjAddBulletCollisionBoxGobj(void *, int32_t, int32_t, int32_t);
    extern void WeaponReplace(void *);
    extern void NPCPutFireOnNPCShow(int32_t);
    extern void SysPlayXA(int32_t, void *, int32_t);
    extern void NPCSetAwarenessLevel(void *, int32_t, int32_t, int32_t);
    extern void npcHostageSetActivation(void *, int32_t);
    extern void InterfaceAddNPC(int32_t);
    extern int32_t NPCGetNumActive(void);
    Object *obj = ((ObjectInfo *)(id * sizeof(ObjectInfo) + (uintptr_t)infos))->object;
    NPC *npc = obj->npc;

    if (!(npc->flags & 0x200) && npc) {
        if (npc->alert == 255)
            npc->alert = 0;
        EGSDisplayHMDCache((uint8_t *)obj->actor, 1);
        NPCListAdd((uint8_t *)obj);
        npc->flags |= 0x200;
        MovementAddGobj(obj);
        CobjAddBulletCollisionBoxGobj(obj, 1, 0, 0);
        WeaponReplace(obj);
        if (npc->flags & 2) {
            npc->burnMode = 2;
            NPCPutFireOnNPCShow(id);
            SysPlayXA(469, obj, 0);
            npc->behavior = 12;
        }
        if (!(npc->flags & 0x20008)) {
            CobjAddCollisionBoxGobj((SfCollisionBoxOwner12 *)obj, 1, 0, 1, 1);
            npc->flags |= 0x20000;
        }
        if (levelAlert[0] && !(((ObjectInfo *)(obj->id * sizeof(ObjectInfo) +
                                              (uintptr_t)infos))->flags & 0x300))
            NPCSetAwarenessLevel(obj, 1, 0, 0);
        obj->actor->runtimeFlags &= ~0x40;
        NPCSetLOSFirstSeen((uint8_t *)obj, 0, 0);
        npc->focus = playerPosition;
        npc->cooldown = 0;
        npc->offset = 0;
        npc->timer = 0;
        if (npc->flags & 0x400000) {
            if (obj->id == 666 || models[infos[obj->id].model].kind != 101) {
                CASRequestAction(id, 86);
            } else {
                CASRequestAction(id, 87);
                npc->flags &= ~0x400000;
            }
        } else if (obj->id != 666 && models[infos[obj->id].model].kind == 92 &&
                   (uint32_t)((uint16_t)level[0] - 11) < 2 && (obj->flags & 0x20)) {
            CASRequestAction(obj->id, 10);
        } else {
            int32_t hostage = infos[obj->id].hostage;
            Object *other = infos[hostage].object;
            if (hostage >= 0 && other && other->npc) {
                npcHostageSetActivation(obj, 1);
                if (!(*obj->casFlags & 0x100))
                    CASRequestAction(obj->id, 43);
            } else if (*obj->casFlags & 0x100) {
                CASRequestAction(id, 45);
            }
        }
        if (id == firstSpecial[0]) {
            npc->counter = 0;
            if (level[0] == 0) {
                npc->behavior = 3;
                specialTimer = 1228;
                npc->flags |= 0x08000000;
                npc->flags |= 0x20000000;
            } else if (level[0] == 3) {
                npc->behavior = 7;
                npc->flags |= 0x08000000;
                npc->flags |= 0x20000000;
            } else if (level[0] == 2) {
                npc->behavior = 8;
                npc->flags |= 0x08000000;
            } else {
                npc->behavior = 4;
                if (level[0] != 13)
                    goto registerActor;
                obj->fogRange = EGSDisplayGetFuzzyFoggedOutDistance() * 2;
            }
        } else if (id == secondSpecial[0]) {
            npc->counter = 0;
            if (level[0] == 5) {
                npc->behavior = 6;
                obj->status->state = 2400;
                npc->flags |= 0x08000000;
                npc->flags |= 0x20000000;
            } else if (level[0] == 6) {
                npc->behavior = 8;
            } else if (level[0] == 19) {
                npc->behavior = 9;
                npc->wakeDelay = 99;
            } else {
                npc->behavior = 5;
            }
        } else if (obj->id == playerId[0] || (infos[obj->id].flags & 0x4000)) {
            npc->flags |= 0x02000000;
        }
        if (level[0] == 13 && obj->npc->behavior >= 3)
            NPCSetLOSFirstSeen((uint8_t *)obj, 1, 1);
registerActor:
        obj->actor->refresh = 0;
        if (showRadar)
            InterfaceAddNPC(id);
    }
    return NPCGetNumActive();
}
#endif

/* SF1 unit: claude_main_r11 */
/* Claude match-main round 11 (2026-12-13): MAIN routines reconstructed from US retail SCUS_942.40 (clean C, no forcing
   constructs). Kept in its own translation unit so block-scope views do not collide with the earlier rounds. */
#include "sf/recovered.h"
#include "sf/main_a_retail.h"
#ifdef _MSC_VER
#pragma warning(disable: 4210) /* block-scope declarations mirror the original unit */
#pragma warning(disable: 4244) /* narrowing stores mirror the original byte and halfword writes */
#endif

/* 0x80065FA0: NPCDeactivate (prototype SIPHON.MAP name, npc.c; FORCED match, see the FORCED: comment at the hostage test; the existing external binding becomes this definition). Takes an active NPC out of play: clears the pop-remove id (retail also records the generator id and tick), drops it from the radar, and for generated NPCs (id >= SfHalf_801168C4) clears the object word at +0x2C and, while alive, re-arms its generator (enables a stopped one or marks it pending) and bumps the generator population; when the linked object is a class-28 (hostage) model and the NPC is dead calls KeyDroppedByNPC; then the prototype sequence (display cache off, movement, weapon drop, collision boxes, LOS, NPC list, fire hide, dead-body flag, hostage deactivation), the cop deactivate callback (retail drops the prototype type test), clears target bit 0, drops the player target lock and the strafe/flee ids, and returns NPCGetNumActive(). FORCED (shaping_local): the hostage test reads the 0/1 flag through an (int16_t) cast that only steers codegen (gives the retail move; best natural form 119/258). The second link lookup uses its own block-scope link variable (reusing ref shifts the registers). Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, src/main/npc.c, used with the author's permission) as orientation; Copilot draft round153-npc-deactivate.c compared. PS1-only: the body builds only for PS1 matching; host builds keep their existing binding. */
#ifdef SF_PS1_MATCHING
int32_t NPCDeactivate(int32_t id)
{
    typedef struct SfNdTarget { int16_t targetId; uint16_t pad02; uint32_t flags; } SfNdTarget;
    typedef struct SfNdHealth { uint8_t pad00[8]; int16_t health; } SfNdHealth;
    typedef struct SfNdNpc { uint8_t pad00[32]; uint32_t flags; } SfNdNpc;
    typedef struct SfNdGobj {
        uint8_t pad00[2];
        int16_t id;
        uint8_t pad04[4];
        void *anim;
        uint8_t pad0C[8];
        SfNdTarget *target;
        SfNdHealth *healthInfo;
        SfNdNpc *npc;
        uint8_t pad20[3];
        uint8_t flags23;
    } SfNdGobj;
    typedef struct SfNdInfo { uint32_t type; uint8_t pad04[40]; uint32_t unk2C; int32_t refId; SfNdGobj *runtime; uint8_t pad38[20]; } SfNdInfo;
    typedef struct SfNdModel { int16_t cls; uint8_t pad02[18]; } SfNdModel;
    typedef struct SfNdGen { uint16_t flags; uint8_t pad02[14]; } SfNdGen;
    typedef struct SfNdGenIndex { uint8_t index; uint8_t pad01[2]; } SfNdGenIndex;
    extern SfNdInfo *info_ __asm__("gameObjectsInfo");
    extern SfNdModel *model_ __asm__("gameObjectsModelInfo");
    extern SfNdGen *gens_ __asm__("generatorInfo");
    extern SfNdGenIndex genIndex_[] __asm__("SfData_8012D688");
    extern SfNdGobj *player_ __asm__("gObjPlayer");
    extern void (*callback_)(int16_t) __asm__("sf_npc_cop_deactivate_callback_word");
    extern int16_t NPCPopRemoveID, SfHalf_80116B44, SfNpcGenLastId;
    extern int16_t SfHalf_801168C4, SfHalf_80116ACC, SfNpcStrafeGobjId, SfInt16_801167A0;
    extern uint32_t gExeTick, SfNpcGenLastTick;
    extern int32_t gNpcAllOnRadarFlag;
    extern void InterfaceRemoveNPC(int32_t id);
    extern uint32_t NPCEnableGenerator(uint32_t index);
    extern void KeyDroppedByNPC(SfNdGobj *obj);
    extern void EGSDisplayHMDCache_(void *anim, int32_t on) __asm__("EGSDisplayHMDCache");
    extern void MovementRemoveGobj_(SfNdGobj *obj) __asm__("MovementRemoveGobj");
    extern void WeaponDrop_(SfNdGobj *obj, int32_t mode) __asm__("WeaponDrop");
    extern void CobjRemoveBulletCollisionBoxGobj_(SfNdGobj *obj) __asm__("CobjRemoveBulletCollisionBoxGobj");
    extern void CobjRemoveCollisionBoxGobj_(SfNdGobj *obj) __asm__("CobjRemoveCollisionBoxGobj");
    extern void NPCSetLOSFirstSeen_(SfNdGobj *obj, int32_t a, int32_t b) __asm__("NPCSetLOSFirstSeen");
    extern void NPCListDelete_(SfNdGobj *obj) __asm__("NPCListDelete");
    extern void NPCPutFireOnNPCHide_(int32_t id) __asm__("NPCPutFireOnNPCHide");
    extern void npcHostageSetActivation_(SfNdGobj *obj, int32_t on) __asm__("npcHostageSetActivation");
    extern void TargetAcquire_(SfNdGobj *obj, int32_t mode) __asm__("TargetAcquire");
    extern int32_t NPCGetNumActive(void);
    SfNdGobj *obj = info_[id].runtime;
    SfNdNpc *npc = obj->npc;
    uint32_t flags;
    int32_t ref;
    int32_t hostage;
    SfNdGobj *linked;

    if (npc->flags & 0x200) {
        if (npc != NULL) {
            if (NPCPopRemoveID == id) {
                NPCPopRemoveID = -1;
                SfNpcGenLastId = SfHalf_80116B44;
                SfNpcGenLastTick = gExeTick;
            }
            if (gNpcAllOnRadarFlag) {
                InterfaceRemoveNPC(obj->id);
            }
            if (id >= SfHalf_801168C4) {
                info_[id].unk2C = 0;
                if (obj->healthInfo->health > 0) {
                    int32_t index = genIndex_[id - SfHalf_801168C4].index;
                    SfNdGen *gen = &gens_[index];

                    if ((gen->flags & 0x7FF) == 0) {
                        if (!(gen->flags & 0x8000)) {
                            gen->flags |= 0x4000;
                        } else {
                            NPCEnableGenerator(index);
                        }
                    }
                    gen->flags = (gen->flags & 0xF800) | (((gen->flags & 0x7FF) + 1) & 0x7FF);
                }
            }
            ref = info_[obj->id].refId;
            hostage = 0;
            if (ref != -1 && ref != 666) {
                hostage = model_[info_[ref].type].cls == 28;
            }
            /* FORCED: (shaping_local) the (int16_t) cast on the 0/1 hostage flag only steers codegen: it gives the retail sltiu $5 + move $2,$5 test (int16_t/uint8_t/char/uint16_t declarations, if-assigned and ternary forms and an int16_t inline helper all give 116/259 or worse; plain int32_t gives 119/258). */
            if ((int16_t)hostage && obj->healthInfo->health <= 0) {
                KeyDroppedByNPC(obj);
            }
            EGSDisplayHMDCache_(obj->anim, 0);
            MovementRemoveGobj_(obj);
            WeaponDrop_(obj, 0);
            CobjRemoveBulletCollisionBoxGobj_(obj);
            if (npc->flags & 0x20000) {
                CobjRemoveCollisionBoxGobj_(obj);
                npc->flags &= ~0x20000;
            }
            NPCSetLOSFirstSeen_(obj, 0, 0);
            NPCListDelete_(obj);
            flags = npc->flags;
            npc->flags = flags & ~0x200;
            if (flags & 4) {
                NPCPutFireOnNPCHide_(id);
            }
            if (!(npc->flags & 0x20) && obj->healthInfo->health == -1) {
                obj->flags23 |= 2;
            }
            {
                int32_t link = info_[obj->id].refId;

                linked = info_[link].runtime;
                if (link >= 0 && linked != NULL && linked->npc != NULL) {
                    npcHostageSetActivation_(obj, 0);
                }
            }
            if (SfHalf_80116ACC == id) {
                SfHalf_80116ACC = -1;
            }
        }
        if (callback_ != NULL) {
            callback_(id);
        }
    }
    obj->target->flags &= ~1;
    if (id == player_->target->targetId) {
        TargetAcquire_(player_, 2);
    }
    if (obj->id == SfNpcStrafeGobjId) {
        SfNpcStrafeGobjId = -1;
    }
    if (obj->id == SfInt16_801167A0) {
        SfInt16_801167A0 = -1;
    }
    return NPCGetNumActive();
}
#endif

/* SF1 unit: demo_map_matches part 259 of 270 */
#ifdef SF_PS1_MATCHING
void NPCRestore(int32_t id, uint8_t resumeMode, int32_t savedFlags, uint8_t pathPoint)
{
    typedef struct {
        uint8_t reserved_00[16];
        uint32_t originX, originY, originZ;
        uint8_t reserved_1c[4];
        uint32_t flags;
        uint32_t tick;
        uint8_t reserved_28[27];
        uint8_t currentPoint, nextPoint;
        uint8_t reserved_45[3];
        uint8_t resumeMode;
    } RestoreNpc;
    typedef struct { uint8_t reserved[12]; SfFrame *frame; } RestoreAnim;
    typedef struct {
        uint8_t flags0, flags1;
        int16_t id;
        uint32_t reserved_04;
        RestoreAnim *anim;
        uint8_t reserved_0c[16];
        RestoreNpc *npc;
        uint8_t reserved_20[3];
        uint8_t stateFlags;
    } RestoreObject;
    typedef struct {
        int32_t model;
        uint8_t reserved_04[20];
        SfVector3 position;
        uint8_t reserved_24[12];
        int32_t refId;
        RestoreObject *object;
        uint8_t reserved_38[20];
    } RestoreObjectInfo;
    typedef struct { int16_t type; uint8_t reserved[18]; } RestoreModel;
    typedef struct { int16_t x, y, z; uint8_t reserved[6]; } RestorePathPoint;
    typedef struct { uint8_t data[16]; } RestoreGenerator;
    extern RestoreObjectInfo *restoreObjects __asm__("gameObjectsInfo");
    extern RestoreModel *restoreModels __asm__("gameObjectsModelInfo");
    extern RestoreObject *restorePlayer __asm__("gObjPlayer");
    extern RestoreGenerator *restoreGeneratorInfo __asm__("generatorInfo");
    extern RestorePathPoint *restorePathInfo __asm__("pathInfo");
    extern uint16_t restoreLevel __asm__("gSysInfo");
    extern uint32_t gExeTick;
    extern int32_t NPCCreateGenerator(uint8_t *, int32_t, int32_t, int32_t);
    RestoreObject *object = restoreObjects[id].object;
    RestoreNpc *npc = object->npc;
    int32_t ref;
    int32_t refType;
    int32_t generator;
    int32_t start;
    SfVector3 position;
    RestoreObject *linked;

    if (!(savedFlags & 0x40)) {
        object->stateFlags |= 2;
        if (object->id != 666 && restoreModels[restoreObjects[object->id].model].type == 92 &&
            (uint32_t)(restoreLevel - 11) < 2 && (savedFlags & 0x80)) {
            object->flags0 |= 0x20;
        }
        return;
    }
    ref = restoreObjects[object->id].refId;
    if (ref >= 0 && (linked = restoreObjects[ref].object) != 0) {
        if (ref != 666)
            refType = restoreModels[restoreObjects[ref].model].type;
        else
            refType = 666;
        if (refType == 46 && (linked->flags1 & 0x80)) {
            object->stateFlags |= 2;
            return;
        }
    }
    object->stateFlags &= ~2;
    if (savedFlags & 0x80)
        object->flags0 |= 0x20;
    else
        object->flags0 &= ~0x20;
    if ((savedFlags & 0x20) && id >= 0) {
        generator = (savedFlags >> 8) & 0xFF;
        if (generator != 0xFF) {
            NPCCreateGenerator(restoreGeneratorInfo[generator].data, id,
                               (savedFlags >> 16) & 0xFF, (uint32_t)savedFlags >> 24);
        }
    }
    LevelGetPathInfo(id, &start, (int32_t *)&restorePathInfo);
    if (pathPoint != 0) {
        position.word[0] = restorePathInfo[pathPoint].x;
        position.word[1] = restorePathInfo[pathPoint].y;
        position.word[2] = restorePathInfo[pathPoint].z;
        restoreObjects[id].position.word[0] = position.word[0];
        restoreObjects[id].position.word[1] = position.word[1];
        restoreObjects[id].position.word[2] = position.word[2];
        EGSFrameSetPosition(object->anim->frame, 0, &position);
        EGSFrameUpdateHierarchy(object->anim->frame);
    }
    npc->resumeMode = resumeMode;
    npc->currentPoint = pathPoint;
    npc->nextPoint = pathPoint;
    npc->flags = (npc->flags & ~0x3Fu) | (savedFlags & 0x3Fu);
    if (resumeMode != 0) {
        npc->originX = restorePlayer->anim->frame->x_14;
        npc->originY = restorePlayer->anim->frame->y_18;
        npc->originZ = restorePlayer->anim->frame->z_1c;
        npc->originY = -npc->originY;
        npc->resumeMode = 2;
    }
    npc->tick = gExeTick;
}
#endif


/* SF1 unit: demo_map_matches part 257 of 270 */
#ifdef SF_PS1_MATCHING
int32_t NPCAllocSlot(int32_t id)
{
    typedef struct { uint8_t bytes[216]; } NpcTargetSlot;
    typedef struct { uint8_t bytes[424]; } NpcMoveSlot;
    typedef struct {
        uint8_t reserved_00[12];
        NpcMoveSlot *move;
        uint8_t reserved_10[4];
        NpcTargetSlot *target;
    } NpcSlotState;
    typedef struct {
        uint8_t reserved_00[52];
        NpcSlotState *state;
        uint8_t reserved_38[20];
    } NpcSlotInfo;
    extern NpcSlotInfo *npcSlotInfo __asm__("gameObjectsInfo");
    extern NpcTargetSlot SfNpcTargetSlots[];
    extern NpcMoveSlot SfNpcMoveSlots[];
    extern int32_t npcList[];
    int32_t slot = -1;
    int32_t i;
    NpcSlotState *state = npcSlotInfo[id].state;

    for (i = 0; i < 6; ++i) {
        if (npcList[i] < 0) {
            slot = i;
            break;
        }
    }
    npcList[slot] = id;
    state->target = &SfNpcTargetSlots[slot];
    state->move = &SfNpcMoveSlots[slot];
    return slot;
}
#endif

#ifdef SF_PS1_MATCHING
void NPCFreeSlot(int32_t id, int32_t slot)
{
    extern int32_t npcList[];

    npcList[slot] = -1;
}
#endif


/* SF1 unit: demo_map_matches part 112 of 270 */
/* 0x80066848: sub_80066848 (prototype and demo SIPHON.MAP name NPCCopDeactivateWashingtonCallback (prototype 0x80065CD0, demo 0x800674F8); kept as sub_80066848 because existing callers bind it under this name). Deactivation callback for a Washington cop: for a class-53 object id, resolves the game object and its model info and clears it from the active set as the prototype callback does. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void sub_80066848(int16_t id)
{
    typedef struct SfNcwObj { uint8_t pad00; uint8_t flags01; } SfNcwObj;
    typedef struct SfNcwInfo { int32_t model; uint8_t pad04[44]; int32_t refId; SfNcwObj *runtime; uint8_t pad38[20]; } SfNcwInfo;
    typedef struct SfNcwModel { int16_t type; uint8_t pad02[18]; } SfNcwModel;
    extern SfNcwInfo *sfNcwInfos __asm__("gameObjectsInfo");
    extern SfNcwModel *sfNcwModels __asm__("gameObjectsModelInfo");
    int32_t ref = sfNcwInfos[id].refId;

    if (ref != -1 && id != 666 && sfNcwModels[sfNcwInfos[id].model].type == 53
        && ref != 666 && sfNcwModels[sfNcwInfos[ref].model].type == 46
        && !(sfNcwInfos[ref].runtime->flags01 & 0x80)) {
        DamageDestroyImmediately(-1, id);
    }
}
#endif

/* 0x80066934: NPCActivateGobj (authored name; no symbol between NPCCopDeactivateWashingtonCallback and NPCHazmatStart in the demo SIPHON.MAP, so likely an unnamed static). Reactivates a game object: clears bit 2 of flags byte 23, calls GSActivateGameObject(object, *gCamera, 0) and then sets bit 0. A new function start split from the 364-byte inventory entry at 0x80066848. Reconstructed from the US retail executable. */
#ifdef SF_PS1_MATCHING
void NPCActivateGobj(int32_t id)
{
    typedef struct SfNhsObj { uint8_t pad00[35]; uint8_t flags23; } SfNhsObj;
    typedef struct SfNhsInfo { uint8_t pad00[52]; SfNhsObj *runtime; uint8_t pad38[20]; } SfNhsInfo;
    extern SfNhsInfo *sfNhsInfos __asm__("gameObjectsInfo");
    extern void *sfNhsCamera[] __asm__("gCamera");
    extern void sfNhsActivate(SfNhsObj *obj, void *camera, int32_t flags) __asm__("GSActivateGameObject");
    SfNhsObj *obj = sfNhsInfos[id].runtime;

    obj->flags23 &= ~2;
    sfNhsActivate(obj, *(void **)sfNhsCamera[0], 0);
    obj->flags23 |= 1;
}
#endif


/* SF1 unit: demo_map_matches part 126 of 270 */
/* 0x800669B4: sub_800669B4 (authored name; address-order counterpart of the prototype NPCHazmatStop (demo 0x80067754), which retail reduces to the flag update). Stops a hazmat NPC: clears its flag bit 0 and sets bit 3 in the object's flag byte at +35. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void sub_800669B4(int32_t id)
{
    uint8_t *obj = *(uint8_t **)((uint8_t *)&gameObjectsInfo[id] + 0x34);

    obj[35] = (obj[35] & ~1) | 8;
}
#endif

/* 0x800669F4: NPCHazmatStopAndDestroy (authored name already used by existing callers; counterpart is an unnamed static in the prototype (UnfilteredSyphon npc.c func_80065F5C)). Stops a hazmat NPC (sub_800669B4) and, if it still has health, destroys it immediately (DamageDestroyImmediately). Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void NPCHazmatStopAndDestroy(int32_t id, int32_t by)
{
    typedef struct SfHzHealth {
        uint8_t opaque00[8];
        int16_t health;
    } SfHzHealth;
    typedef struct SfHzObj {
        uint8_t opaque00[24];
        SfHzHealth *health;
    } SfHzObj;
    extern void sub_800669B4(int32_t id);
    SfHzObj *obj = *(SfHzObj **)((uint8_t *)&gameObjectsInfo[id] + 0x34);

    sub_800669B4(id);
    if (obj->health->health > 0) {
        DamageDestroyImmediately(id, by);
    }
}
#endif


/* SF1 unit: demo_map_matches part 253 of 270 */
#ifdef SF_PS1_MATCHING
/* US retail NPC latch at 0x80066A74. */
void sub_80066A74(int16_t entity, int16_t id)
{
    extern uint8_t SfByte_801167C0;
    int32_t index = entity;
    const SfLevelObjectRecord76 *objects = gameObjectsInfo;
    const SfLevelObjectRecord76 *object =
        (const SfLevelObjectRecord76 *)((uintptr_t)(index * (int32_t)sizeof(*objects)) + (uintptr_t)objects);
    int32_t kind;

    if (index != 666)
        kind = (int16_t)gameObjectsModelInfo[object->definition_00].class_00;
    else
        kind = 666;

    if (!SfByte_801167C0 && (kind == 53 || kind == 76))
        SfByte_801167C0 = 1;
}
#endif


/* SF1 unit: counterpart_matches part 44 of 128 */
/* 0x80066B08: NPCCopKilledWashington (prototype MAP 0x800660B8).
   See MrSapps/UnfilteredSyphon 8950f27, src/main/npc.c. Retail reads
   gPlayerOffset before stack setup. The three callers pass objective
   zero and a second index of zero, one or three. The first innocent
   killed by the player fails the objective. NPC kills of model-46
   targets trigger the second objective message. */
void NPCCopKilledWashington(int16_t id, int16_t by, int32_t ref, int32_t objective, int32_t objective2)
{
#ifdef SF_PS1_MATCHING
    extern uint32_t *gObjectives __asm__("SfNpcObjectiveState");
    extern int32_t gLevelInnocentsKilled __asm__("SfNpcInnocentKills");
#else
    /* Host: MSVC has no asm labels; use the host definitions directly. */
    extern uint32_t *SfNpcObjectiveState;
    extern int32_t SfNpcInnocentKills;
#define gObjectives SfNpcObjectiveState
#define gLevelInnocentsKilled SfNpcInnocentKills
#endif
    extern uint32_t gameObjectsModelInfoWords[];
    extern void NPCHazmatStopAndDestroy(int16_t id, int16_t by);
    extern int32_t SysSoundIsXAPlaying(void);
    extern void SysStopXA(void);
    extern void sub_80017970(int16_t objective, int32_t message, int32_t mode);
    extern int32_t gPlayerOffset;
#ifndef SF_PS1_MATCHING
    extern SfLevelObjectRecord76 *gameObjectsInfo;
#endif

    if (by == gPlayerOffset) {
        if (gObjectives == 0 || !(gObjectives[8] & (1 << objective))) {
            if (++gLevelInnocentsKilled == 1) {
                if (ref != -1) {
                    if (!(((uint8_t *)(uintptr_t)*(uint32_t *)((uint8_t *)&gameObjectsInfo[ref] + 52))[1] & 0x80) && ref != 666
                        && *(int16_t *)((uint8_t *)(uintptr_t)gameObjectsModelInfoWords[0] + gameObjectsInfo[ref].definition_00 * 20) == 46) {
                        NPCHazmatStopAndDestroy(id, by);
                        if (gObjectives != 0)
                            gObjectives[5] |= 1 << objective2;
                    }
                }
                if ((uint8_t)SysSoundIsXAPlaying())
                    SysStopXA();
                sub_80017970(objective, 105, 0);
            }
        }
    } else if (ref != -1) {
        if (!(((uint8_t *)(uintptr_t)*(uint32_t *)((uint8_t *)&gameObjectsInfo[ref] + 52))[1] & 0x80) && ref != 666
            && *(int16_t *)((uint8_t *)(uintptr_t)gameObjectsModelInfoWords[0] + gameObjectsInfo[ref].definition_00 * 20) == 46
            && (gObjectives == 0 || !(gObjectives[5] & (1 << objective2)))) {
            if ((uint8_t)SysSoundIsXAPlaying())
                SysStopXA();
            NPCHazmatStopAndDestroy(id, by);
            sub_80017970(objective2, 100, 1);
        }
    }
}

/* SF1 unit: demo_map_matches part 123 of 270 */
/* 0x80066D74: NPCDamagedByPC (address-order counterpart of NPCDamagedByPC in the prototype and demo SIPHON.MAP files (demo 0x80067B78); kept under its existing caller name, and extended in retail). Handles an NPC being damaged by the player: unless on level 14, for an NPC with flag 1 it sets the hit-non-target flag for model classes other than 53/76/92 and, for class 53, either flags its death or plays one of the 342/346 XA pain lines with a random pitch; finally raises the NPC's awareness (NPCSetAwarenessLevel). Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void NPCDamagedByPC(int32_t id)
{
    typedef struct SfNdHealth {
        uint8_t opaque00[8];
        int16_t health;
    } SfNdHealth;
    typedef struct SfNdNpc {
        uint8_t opaque00[32];
        uint32_t flags;
        uint8_t opaque24[44];
        int8_t xaPitch;
        uint8_t opaque51;
        uint8_t state;
    } SfNdNpc;
    typedef struct SfNdObj {
        uint8_t opaque00[2];
        uint16_t half02;
        uint8_t opaque04[20];
        SfNdHealth *health;
        SfNdNpc *npc;
    } SfNdObj;
    extern int16_t sfNdLevel[] __asm__("gSysInfo");
    extern uint8_t SfByte_801167C4;
    extern uint8_t SfByte_80116976;
    extern int rand(void);
    SfNdObj *obj = *(SfNdObj **)((uint8_t *)&gameObjectsInfo[id] + 0x34);
    int32_t type;
    int16_t tracks[2];

    if (sfNdLevel[0] != 14) {
        if (obj->npc->flags & 1) {
            type = id == 666 ? 666 : gameObjectsModelInfo[gameObjectsInfo[id].definition_00].class_00;
            if (type != 53 && type != 76 && type != 92) {
                SfByte_801167C4 = 1;
            }
            if (type == 53) {
                if (obj->health->health > 0) {
                    if ((uint8_t)SysSoundIsXAPlaying() == 0 && obj->npc->state != 5) {
                        tracks[0] = 342;
                        tracks[1] = 346;
                        SysPlayXA(tracks[rand() & 1] + (obj->half02 & 3), obj, 0);
                        obj->npc->xaPitch = (rand() & 0x3F) - 128;
                    }
                } else {
                    SfByte_80116976 = 1;
                }
            }
        }
    }
    NPCSetAwarenessLevel((uint8_t *)obj, 2, 0, 1);
}
#endif


/* SF1 unit: main_a_retail part 47 of 278 */
/* NPCGetCamera: retail 0x80066EFC, 68 bytes; prototype 0x80066464 (SIPHON.MAP). */
int32_t NPCGetCamera(int32_t id)
{
    int32_t match = ObjectInvisibleMatchToRefID((int16_t)id, 119);
    int32_t result = -1;
    if (id != match)
        result = match;
    return result;
}


/* SF1 unit: demo_map_matches part 203 of 270 */
/* 0x80066F90: NPCUpdateUseMsgRange (authored name; the prototype counterpart func_800664F8 (npc.c) is unnamed in the prototype SIPHON.MAP). NPC use-message proximity update: for an NPC with a use message, compares the fuzzy distance to the player with the message range, adds or removes the pickup use message, toggles the in-range flag bit and posts the entered, exited or other callback message. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void NPCUpdateUseMsgRange(void *arg)
{
    typedef struct SfNpFrame { uint8_t pad00[20]; int32_t x, y, z; } SfNpFrame;
    typedef struct SfNpAnim { uint8_t pad00[12]; SfNpFrame *frame; } SfNpAnim;
    typedef struct SfNpMove { uint8_t pad00[268]; SfTransformVector4 pos; } SfNpMove;
    typedef struct SfNpPlayer { uint8_t pad00[12]; SfNpMove *move; } SfNpPlayer;
    typedef struct SfNpState { uint8_t pad00[32]; uint32_t flags; uint8_t pad24[41]; int8_t slot; } SfNpState;
    typedef struct SfNpObj { uint8_t flags0; uint8_t pad01; int16_t id; uint8_t pad04[4]; SfNpAnim *anim; uint8_t pad0C[16]; SfNpState *npc; } SfNpObj;
    extern SfNpPlayer *sfNpPlayer __asm__("gObjPlayer");
    extern uint8_t SfBytes_8011678C[];
    extern void (*sfNpEntered)(int32_t id) __asm__("sf_npc_entered_callback_word");
    extern void (*sfNpExited)(int32_t id) __asm__("sf_npc_exited_callback_word");
    extern void (*sfNpOther)(int32_t id) __asm__("sf_npc_other_callback_word");
    extern void PickupRemoveUseMsg(int32_t id);
    SfNpObj *obj = (SfNpObj *)arg;
    SfTransformVector4 pos;
    SfTransformVector4 pc;
    int32_t dist;
    uint8_t was;

    if (!(obj->flags0 & 0x20)) {
        pc = sfNpPlayer->move->pos;
        pos.x = obj->anim->frame->x;
        pos.y = obj->anim->frame->y;
        pos.z = obj->anim->frame->z;
        pos.y = -pos.y;
        EGSGeometry_GetFuzzyDistancePoint2Point((uint32_t)&pos, (uint32_t)&pc, (uint32_t)&dist);
        was = SfBytes_8011678C[obj->npc->slot];
        SfBytes_8011678C[obj->npc->slot] = dist < 160;
        if (dist < 320) {
            obj->npc->flags |= 0x80000;
        } else {
            obj->npc->flags &= ~0x80000;
        }
        if (was != SfBytes_8011678C[obj->npc->slot]) {
            if (was) {
                if (sfNpExited != 0) {
                    sfNpExited(obj->id);
                }
                PickupRemoveUseMsg(obj->id);
                SysPostMessage(25, 3, obj->id, gPlayerOffset, 0, 0, 0, 0);
            } else {
                if (sfNpEntered != 0) {
                    sfNpEntered(obj->id);
                }
                PickupAddUseMsg(obj->id, 3);
                SysPostMessage(20, 4, obj->id, gPlayerOffset, 0, 0, 0, 0);
            }
        } else if (sfNpOther != 0) {
            sfNpOther(obj->id);
        }
    }
}
#endif


