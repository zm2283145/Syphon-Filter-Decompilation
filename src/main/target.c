/* SF1 unit: demo_map_matches part 187 of 270 */
/* 0x80032A1C: TargetAcquireCAS (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). CAS sequence callback for auto-target acquisition. Message 2: if a re-acquire is pending, reacquires (TargetAcquire mode 1) and clears the request; otherwise releases the target (mode 0) and, if targeting was active, extends or removes the showing status text depending on whether the target id is negative, or posts the no-target status message when it is not showing and no target is held. Message 3: clears the none-pending flag, defers to a pending re-acquire if targeting is already active, requests CAS action 13 in sniper mode, then enables targeting and clears the target id. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void TargetAcquireCAS(int16_t id, int32_t message)
{
    extern uint8_t SfTargetAcquireNonePending;
    extern uint8_t SfByte_80115EAD;
    extern uint16_t SfHalf_80115EAA;
    extern uint8_t SfByte_80116B7C;
    extern uint32_t gSniperMode;
    extern char *D_80116314[2];
    extern void TargetAcquire(void *gobj, int32_t mode);
    extern int32_t TextIsStringShowing(uint16_t id);
    extern uint32_t TextExtendStringExpiry(uint16_t marker, int32_t ticks);
    extern void TextRemoveString(int32_t id);
    extern uint16_t TextStatusMessage(char *text, int32_t mode);
    extern void CASRequestAction(int32_t id, int32_t action);
    struct SfAcqTarget { int16_t id; };
    struct SfAcqGobj { uint8_t pad[20]; struct SfAcqTarget *target; } *gobj;
    uint8_t wasTargeting;

    gobj = *(struct SfAcqGobj **)((uint8_t *)&gameObjectsInfo[id] + 52);
    if (message == 2) {
        if (SfByte_80115EAD) {
            SfByte_80116B7C = 1;
            TargetAcquire(gobj, 1);
            SfByte_80115EAD = 0;
            return;
        }
        wasTargeting = SfByte_80116B7C;
        TargetAcquire(gobj, 0);
        if (wasTargeting) {
            if (TextIsStringShowing(SfHalf_80115EAA)) {
                if (gobj->target->id < 0)
                    TextExtendStringExpiry(SfHalf_80115EAA, 40);
                else
                    TextRemoveString(SfHalf_80115EAA);
            } else if (gobj->target->id < 0) {
                SfHalf_80115EAA = TextStatusMessage(D_80116314[0], 0);
            }
        }
    } else if (message == 3) {
        SfTargetAcquireNonePending = 0;
        if (SfByte_80116B7C) {
            SfByte_80115EAD = 1;
            return;
        }
        if (gSniperMode)
            CASRequestAction(id, 13);
        SfByte_80116B7C = 1;
        gobj->target->id = -1;
    }
}
#endif


/* SF1 unit: main_a_retail part 198 of 278 */
/* TargetAcquireNoneCAS: retail 0x80032BA8, 124 bytes; prototype 0x80033994 (SIPHON.MAP). */
void TargetAcquireNoneCAS(int16_t id, int32_t message)
{
    extern uint8_t SfTargetAcquireNonePending;
    extern void TargetAcquire(void *gobj, int32_t mode);
    extern void SfTargetAcquireNoneInterrupt(void);
#ifdef SF_PS1_MATCHING
    extern SfLevelObjectRecord76 *sfObjectsInfoWord[] __asm__("gameObjectsInfo");
    extern uint8_t SfTargetAcquireNonePendingView[];
#define SF_OBJECTS_INFO sfObjectsInfoWord[0]
#define SF_PENDING_ADDRESS SfTargetAcquireNonePendingView
#else
#define SF_OBJECTS_INFO gameObjectsInfo
#define SF_PENDING_ADDRESS (&SfTargetAcquireNonePending)
#endif
    void *gobj = *(void **)((uint8_t *)&SF_OBJECTS_INFO[id] + 52);
    if (message == 66) {
        SfTargetAcquireNonePending = 1;
        EGSDisplayQueueInterrupt((uint32_t)(uintptr_t)SfTargetAcquireNoneInterrupt, 5, (uint32_t)(uintptr_t)SF_PENDING_ADDRESS);
    } else {
        TargetAcquire(gobj, 2);
    }
#undef SF_OBJECTS_INFO
#undef SF_PENDING_ADDRESS
}


/* SF1 unit: counterpart_matches part 113 of 127 */
/* 0x80032C24: TargetAimCAS (prototype MAP name). Aim callback for a character animation: skips the aim entirely for record kind 18 (and kind 21 while the flashlight is off), aims at the current target when it is a valid, live, unhidden object, and otherwise aims 10 units ahead along the joystick camera view (camera modes 0 and 2 only in retail) or the object's flattened facing. gameObjectsInfo, gPlayerFlashlight, SfByte_80116B7C and gCASJoystickGobjID are reached absolutely (--absolute-externs). Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
void TargetAimCAS(int16_t id)
{
    typedef struct SfAimVec {
        int32_t x;
        int32_t y;
        int32_t z;
        int32_t pad;
    } SfAimVec;
    typedef struct SfAimMatrix {
        int16_t m[3][3];
        int32_t t[3];
    } SfAimMatrix;
    typedef struct SfAimTarget {
        int16_t id;
        int16_t pad02;
        uint32_t flags;
    } SfAimTarget;
    typedef struct SfAimAnim {
        uint8_t pad00[8];
        uint8_t flags08;
        uint8_t pad09[3];
        int16_t *frame;
        uint8_t *model;
    } SfAimAnim;
    typedef struct SfAimGobj {
        uint16_t pad00;
        int16_t id;
        uint8_t pad04[4];
        SfAimAnim *anim;
        SfAimVec *move;
        uint32_t *cas;
        SfAimTarget *target;
        uint8_t pad18[10];
        uint8_t npc_state;
    } SfAimGobj;
#ifdef SF_PS1_MATCHING
    extern int16_t ***sfAimCamera[] __asm__("gCamera");
#define SF_AIM_CAMERA sfAimCamera[0]
#else
#define SF_AIM_CAMERA ((int16_t ***)(void *)gCamera)
#endif
#define SF_AIM_ROT (**SF_AIM_CAMERA)
#define SF_AIM_RUNTIME(i) (*(SfAimGobj **)((uint8_t *)&gameObjectsInfo[i] + 52))
    extern SfLevelObjectRecord76 *gameObjectsInfo;
    extern int32_t gPlayerFlashlight;
    extern uint8_t SfByte_80116B7C;
    extern int32_t gCASJoystickGobjID;
    extern void AnimateGobjRequestAim(uint8_t *gobj, void *point, uint8_t mode, uint8_t heavy);
    extern int32_t GameCameraCheckMode(int32_t mode);
    SfAimVec dir;
    SfAimVec aim;
    SfAimVec side;
    SfAimMatrix m;
    SfAimGobj *gobj;
    SfAimGobj *t;
    uint8_t kind;

    gobj = SF_AIM_RUNTIME(id);
    kind = *((uint8_t *)&gameObjectsInfo[gobj->id] + 36);
    t = 0;
    if (kind != 0 && kind == 18) {
        return;
    }
    if (kind != 0 && kind == 21 && gPlayerFlashlight == 0) {
        return;
    }
    if (((gobj->target->id >= 0 && (t = SF_AIM_RUNTIME(gobj->target->id), !(*gobj->cas & 0x200)) && gPlayerFlashlight == 0)
         || (SfByte_80116B7C != 0 && gobj->target->id >= 0 && (gobj->target->flags & 8)))
        && (!(t->npc_state == 1 || t->npc_state == 2)
            || ((*(uint32_t *)(t->anim->model + 40) & 0x400000) && !(t->anim->flags08 & 0x10) && t->move != 0))
        && t->target != 0 && t->move != 0) {
        AnimateGobjRequestAim((uint8_t *)gobj, 0, 0, 0);
        return;
    }
    if ((*gobj->cas & 0x300) == 0x100) {
        if (gobj->id == gCASJoystickGobjID && (int32_t)(uintptr_t)gobj == GameCameraGetPrimaryGobj()
            && ((uint8_t)GameCameraCheckMode(0) || (uint8_t)GameCameraCheckMode(2))) {
            m.m[0][0] = SF_AIM_ROT[0];
            m.m[0][1] = -SF_AIM_ROT[1];
            m.m[0][2] = SF_AIM_ROT[2];
            m.m[1][0] = -SF_AIM_ROT[3];
            m.m[1][1] = SF_AIM_ROT[4];
            m.m[1][2] = -SF_AIM_ROT[5];
            m.m[2][0] = SF_AIM_ROT[6];
            m.m[2][1] = -SF_AIM_ROT[7];
            m.m[2][2] = SF_AIM_ROT[8];
            side.x = m.m[0][0];
            side.y = m.m[1][0];
            side.z = m.m[2][0];
            dir.x = -side.z;
            dir.y = 0;
            dir.z = side.x;
        } else {
            SfAimVec *pd = &dir;
            dir.x = gobj->anim->frame[2];
            dir.y = gobj->anim->frame[5];
            dir.z = gobj->anim->frame[8];
            dir.y = -dir.y;
            if (dir.y != 0) {
                dir.y = 0;
                GTEMath_VectorNormal((uint32_t)(uintptr_t)pd, (uint32_t)(uintptr_t)pd);
            }
        }
        aim.x = EGSMathFIXMul(dir.x, 0xA0000);
        aim.y = EGSMathFIXMul(dir.y, 0xA0000);
        aim.z = EGSMathFIXMul(dir.z, 0xA0000);
        aim.x = gobj->move->x + aim.x;
        aim.y = gobj->move->y + aim.y;
        aim.z = gobj->move->z + aim.z;
        AnimateGobjRequestAim((uint8_t *)gobj, &aim, 1, 0);
    }
#undef SF_AIM_CAMERA
#undef SF_AIM_ROT
#undef SF_AIM_RUNTIME
}


/* SF1 unit: counterpart_matches part 80 of 127 */
/* 0x80033090: TargetSetCAS (prototype and demo MAP name). Keeps an 8-slot table of target ids and request ticks: action 43 records or refreshes a slot, 44 frees it and 45 requests CAS action 44 once the slot is over 60 ticks old (not for the player while the flashlight is on) or when no slot exists for a non-player. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
void TargetSetCAS(int16_t id, int32_t action)
{
    struct SfTargetCasSlot {
        int16_t id;
        int16_t pad;
        uint32_t tick;
    };
    extern struct SfTargetCasSlot SfTargetCasSlots[8];
#ifdef SF_PS1_MATCHING
    extern uint32_t sfCasTick[] __asm__("gExeTick");
    extern int32_t sfCasPlayer[] __asm__("gPlayerOffset");
    extern int32_t sfCasFlashlight[] __asm__("gPlayerFlashlight");
#define SF_CAS_TICK sfCasTick[0]
#define SF_CAS_PLAYER sfCasPlayer[0]
#define SF_CAS_FLASHLIGHT sfCasFlashlight[0]
#else
    extern uint32_t gExeTick;
    extern int32_t gPlayerOffset;
    extern int32_t gPlayerFlashlight;
#define SF_CAS_TICK gExeTick
#define SF_CAS_PLAYER gPlayerOffset
#define SF_CAS_FLASHLIGHT gPlayerFlashlight
#endif
    extern void CASRequestAction(int32_t id, int32_t action);
    int32_t i;
    int32_t slot;
    uint8_t found;

    slot = -1;
    found = 0;
    for (i = 0; i < 8; i++) {
        if (SfTargetCasSlots[i].id == id) {
            if (action == 43) {
                SfTargetCasSlots[i].tick = SF_CAS_TICK;
            } else if (action == 44) {
                SfTargetCasSlots[i].id = -1;
            } else if (action == 45) {
                if (SF_CAS_TICK - SfTargetCasSlots[i].tick >= 61 &&
                    (id != SF_CAS_PLAYER || SF_CAS_FLASHLIGHT == 0)) {
                    CASRequestAction(id, 44);
                }
            }
            found = 1;
            break;
        }
        if (SfTargetCasSlots[i].id == -1) {
            slot = i;
        }
    }
    if (!found) {
        if (slot != -1 && action == 43) {
            uint32_t t = SF_CAS_TICK;
            SfTargetCasSlots[slot].id = id;
            SfTargetCasSlots[slot].tick = t;
        }
        if (action == 45 && id != SF_CAS_PLAYER) {
            CASRequestAction(id, 44);
        }
    }
#undef SF_CAS_TICK
#undef SF_CAS_PLAYER
#undef SF_CAS_FLASHLIGHT
}


/* SF1 unit: demo_map_matches part 180 of 270 */
/* 0x8003320C: TargetAcquire (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). Acquire or drop a target for a game object. NPC-controlled objects (state 2) with control flag 0x1000000 take their reference object when it still has health and is either the special object 666 or not of model class 55; otherwise TargetPickForGobj picks one. Player objects keep, re-validate (TargetCheckCandidateVisible), pick (mode 0 or no target), cycle (mode 1, TargetPickOrKeepCurrent, sets target flag 8) or drop (mode 2) the target. Weapons 18 and 21 (without the flashlight) request CAS action 45; otherwise, unless the CAS flags hold 0x2000000 or the flashlight is on, a valid target requests action 43 and an invalid one clears the target, requests action 45 (except mode 2) and clears the targeting-mode byte. Player objects then update the target camera (TargetCameraWatchTarget); any change of target id calls TargetResetRecord. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void TargetAcquire(void *rtArg, int32_t mode)
{
    typedef struct SfTaTarget { int16_t targetId; int16_t pad2; uint32_t flags; } SfTaTarget;
    typedef struct SfTaHealth { uint8_t pad0[8]; int16_t health; } SfTaHealth;
    typedef struct SfTaNpc { uint8_t pad0[32]; uint32_t flags; } SfTaNpc;
    typedef struct SfTaCas { uint32_t flags; } SfTaCas;
    typedef struct SfTaRt { uint8_t pad0[2]; int16_t id; uint8_t pad4[12]; SfTaCas *cas; SfTaTarget *target; SfTaHealth *health; SfTaNpc *npc; uint8_t pad32[2]; uint8_t npcState; } SfTaRt;
    typedef struct SfTaInfo { int32_t model; uint8_t pad4[44]; int32_t refId; SfTaRt *runtime; uint8_t pad56[20]; } SfTaInfo;
    typedef struct SfTaModel { int16_t type; uint8_t pad2[18]; } SfTaModel;
    extern SfTaInfo *taObjects __asm__("gameObjectsInfo");
    extern SfTaModel *taModels __asm__("gameObjectsModelInfo");
    extern int32_t gCurrentWeapon;
    extern int32_t gPlayerFlashlight;
    extern uint8_t SfByte_80116B7C;
    extern int32_t taPickTarget(SfTaRt *rt) __asm__("TargetPickForGobj");
    extern uint8_t taStillValid(SfTaRt *rt, int32_t id, int32_t arg) __asm__("TargetCheckCandidateVisible");
    extern int32_t taNextTarget(SfTaRt *rt) __asm__("TargetPickOrKeepCurrent");
    extern void taCasRequest(int32_t id, int32_t action) __asm__("CASRequestAction");
    extern void taCameraUpdate(void) __asm__("TargetCameraWatchTarget");
    extern void taTargetChanged(SfTaTarget *target) __asm__("TargetResetRecord");
#define rt ((SfTaRt *)rtArg)
    SfTaTarget *target;
    int32_t prev;
    int32_t id;
    uint8_t targeting;

    target = rt->target;
    prev = target->targetId;
    if (rt->npcState == 2) {
        id = -1;
        if (rt->npc->flags & 0x1000000) {
            int32_t ref = taObjects[rt->id].refId;
            SfTaRt *other = taObjects[ref].runtime;
            if (other->health->health > 0) {
                if (other->id == 666 || taModels[taObjects[other->id].model].type != 55) {
                    id = ref;
                }
            }
        }
        if (id < 0) {
            id = taPickTarget(rt);
        }
        target->targetId = id;
    } else {
        targeting = SfByte_80116B7C;
        if (mode == 0 || (prev < 0 && mode != 2)) {
            if (targeting && prev >= 0) {
                if (!taStillValid(rt, prev, 0)) {
                    target->targetId = -1;
                }
            } else {
                target->targetId = taPickTarget(rt);
            }
        } else if (mode == 1) {
            target->targetId = taNextTarget(rt);
            target->flags |= 8;
        } else if (mode == 2) {
            target->targetId = -1;
            SfByte_80116B7C = 0;
        }
        if (gCurrentWeapon == 18 || (gCurrentWeapon == 21 && !gPlayerFlashlight)) {
            taCasRequest(rt->id, 45);
        } else if (!(rt->cas->flags & 0x2000000) && !gPlayerFlashlight) {
            if (rt->target->targetId >= 0 && taStillValid(rt, target->targetId, 0)) {
                taCasRequest(rt->id, 43);
            } else {
                target->targetId = -1;
                if (mode != 2) {
                    taCasRequest(rt->id, 45);
                }
                SfByte_80116B7C = 0;
            }
        }
        taCameraUpdate();
    }
    if (target->targetId != prev) {
        taTargetChanged(target);
    }
#undef rt
}
#endif


/* SF1 unit: target */
#include "sf/recovered.h"

void TargetClear(const SfTargetOwner *owner)
{
    SfTargetState *target = (SfTargetState *)(uintptr_t)owner->target_state;
    uint32_t flags, value;
    target->id_00 = -1;
    target->id_bc = -1;
    target->id_5e = -1;
    flags = target->flags;
    value = target->value_ac;
    target->counter_d4 = 0;
    target->counter_b8 = 0;
    target->counter_c0 = 0;
    target->flags = flags & ~2u;
    target->saved_value_b0 = value;
}

/* SF1 unit: claude_main_r18_forced part 4 of 14 */
#ifdef SF_PS1_MATCHING
/* TargetShoot (prototype MAP name). Both US callers pass a zero third argument.
 * FORCED: asm_barrier keeps the object live at entry and separates the shared
 * miss exit. The byte conversion and unused target direction are shaping_local.
 * The retail NPCDoNoDamage stub ignores the supplied ID (dummy_argument). */
int32_t TargetResolveShot(void *object, int32_t input, int32_t unused)
{
    typedef struct SfTsVec { int32_t x, y, z; uint32_t : 32; } SfTsVec;
    typedef struct SfTsFrame { int16_t m[3][3]; int16_t pad; int32_t t[3]; } SfTsFrame;
    typedef struct SfTsAnim { uint8_t unknown_00[12]; SfTsFrame *frame; } SfTsAnim;
    typedef struct SfTsMove { SfTsVec pos; } SfTsMove;
    typedef struct SfTsHealth { uint8_t unknown_00[8]; int16_t health; } SfTsHealth;
    typedef struct SfTsNpc { uint8_t unknown_00[32]; uint32_t flags; } SfTsNpc;
    typedef struct SfTsTarget {
        int16_t targetId; uint8_t unknown_02[2]; uint32_t flags; uint8_t unknown_08[80];
        int16_t value; uint8_t unknown_5A[2]; int16_t victim; int16_t extra; uint16_t fx; uint8_t unknown_62[18];
        SfTsVec hitPos; uint8_t unknown_84[16]; SfTsVec hitNormal; uint8_t unknown_A4[24];
        int16_t lastTarget; uint8_t unknown_BE[2]; int32_t tick; int32_t prevTick; int8_t hits; uint8_t unknown_C9[7]; int32_t shotTick;
    } SfTsTarget;
    typedef struct SfTsObj {
        uint8_t unknown_00[2]; int16_t id; uint8_t unknown_04[4]; SfTsAnim *anim; SfTsMove *move; uint8_t unknown_10[4];
        SfTsTarget *target; SfTsHealth *healthInfo; SfTsNpc *npc; uint8_t unknown_20[2]; uint8_t npcState;
    } SfTsObj;
    typedef struct SfTsInfo { int32_t model; uint8_t unknown_04[32]; union { uint8_t weapon; uint32_t flags; } u; uint8_t unknown_28[8]; int32_t refId; SfTsObj *runtime; uint8_t unknown_38[20]; } SfTsInfo;
    typedef struct SfTsModel { int16_t type; uint8_t unknown_02[18]; } SfTsModel;
    typedef struct SfTsKind { uint32_t unknown_00 : 3; uint32_t kind : 3; uint32_t unknown_06 : 26; uint8_t unknown_04[28]; } SfTsKind;
    typedef struct SfTsDamage { uint32_t accuracy : 6; uint32_t nearDamage : 10; uint32_t farDamage : 10; uint32_t unknown_26 : 6; uint8_t unknown_04[28]; } SfTsDamage;
    extern int32_t sfTsPlayerId __asm__("gPlayerOffset");
    extern SfTsInfo *sfTsInfos __asm__("gameObjectsInfo");
    extern SfTsModel *sfTsModels __asm__("gameObjectsModelInfo");
    extern uint16_t sfTsWeapon __asm__("gCurrentWeapon");
    extern int32_t sfTsTick __asm__("gExeTick");
    extern int16_t sfTsDefaultFx __asm__("SfHalf_80116A20");
    extern int32_t sfTsStreak __asm__("SfWord_80116938");
    extern SfTsKind sfTsKinds[] __asm__("SfWord_8010C390");
    extern SfTsDamage sfTsDamage[] __asm__("SfWord_8010C398");
    extern void sfTsRecoil(void *object, uint8_t npc) __asm__("AnimateGobjRequestShotRecoil");
    extern int32_t sfTsViewCone(int32_t id, SfTsVec *from, SfTsVec *dir, int32_t range, int32_t angle, SfTsVec *at) __asm__("TargetViewConeCheck");
    extern void sfTsRequest(int32_t id, int32_t action) __asm__("CASRequestAction");
    extern void sfTsDamageGobj(int16_t from, int16_t owner, int16_t id, int16_t damage, int16_t action) __asm__("DamageGOBJ");
    extern int32_t sfTsDeathAction(int32_t weapon) __asm__("WeaponGetDeathAction");
    extern void sfTsDistance(SfTsVec *a, SfTsVec *b, int32_t *out) __asm__("EGSGeometry_GetFuzzyDistancePoint2Point");
    extern void sfTsRegister(void *at, void *normal, void *dir, void *texture, void *extra) __asm__("EGSDisplayRegisterDamage");
    extern void sfTsTerrain(int32_t id, int32_t *at, int32_t *normal, int32_t *dir, int32_t fx) __asm__("DamageTerrain");
    extern int32_t sfTsNoDamage(int32_t id) __asm__("NPCDoNoDamage");
    extern int32_t sfTsRand(void) __asm__("rand");
    extern uint8_t sfTsMissPoint(void *t, int32_t *from, int32_t *to, int32_t *out) __asm__("TargetPickSurfacePoint");
    SfTsObj *rt = object;
    SfTsVec muzzle;
    SfTsVec me;
    SfTsVec tpos;
    SfTsVec dir;
    SfTsVec tdir;
    int32_t dist;
    SfTsTarget *target;
    SfTsObj *t;
    SfTsObj *r;
    int32_t value;
    uint16_t fx;
    int16_t weapon;
    int32_t ref;
    int32_t type;
    uint8_t visible, canHit;

    __asm__("" : : "r"(rt));
    canHit = input;
    t = 0;
    target = rt->target;
    visible = 1;
    value = target->value;
    if (rt->id == sfTsPlayerId) {
        sfTsRecoil(rt, 0);
    } else {
        sfTsRecoil(rt, 1);
    }
    fx = target->fx;
    if ((int16_t)target->fx == 0) {
        fx = sfTsDefaultFx;
    }
    weapon = rt->id != sfTsPlayerId
        ? (sfTsInfos[rt->id].u.weapon ? sfTsInfos[rt->id].u.weapon
           : ((sfTsInfos[rt->id].u.flags & 0x3000) == 0x1000 ? 19
              : ((sfTsInfos[rt->id].u.flags & 0x3000) == 0x2000 ? 20 : 0)))
        : sfTsWeapon;
    dir.x = rt->anim->frame->m[0][2];
    dir.y = rt->anim->frame->m[1][2];
    dir.z = rt->anim->frame->m[2][2];
    dir.y = -dir.y;
    me = rt->move->pos;
    if (rt->target->targetId >= 0) {
        t = sfTsInfos[rt->target->targetId].runtime;
        tdir.x = t->anim->frame->m[0][2];
        tdir.y = t->anim->frame->m[1][2];
        tdir.z = t->anim->frame->m[2][2];
        tdir.y = -tdir.y;
        tpos = t->move->pos;
        if (sfTsKinds[weapon].kind == 2) {
            visible = sfTsViewCone(rt->id, &me, &dir, 32000, 2048, &tpos);
        }
    } else {
        sfTsRequest(rt->id, 43);
    }
    target->shotTick = sfTsTick;
    if (target->extra >= 0) {
        sfTsDamageGobj(rt->id, rt->id, target->extra, sfTsDamage[weapon].farDamage, 0x892);
    }
    ref = sfTsInfos[rt->id].refId;
    if (ref >= 0 && rt->npcState == 2 && ref != target->extra && (rt->npc->flags & 0x1000000)) {
        r = sfTsInfos[ref].runtime;
        if (r->healthInfo->health > 0) {
            type = r->id == 666 ? 666 : sfTsModels[sfTsInfos[r->id].model].type;
            if (type == 55) {
                sfTsDamageGobj(rt->id, rt->id, ref, sfTsDamage[weapon].nearDamage, 0x892);
            } else {
                sfTsDamageGobj(rt->id, rt->id, ref, sfTsDamage[weapon].nearDamage, sfTsDeathAction(weapon));
                return 1;
            }
        }
    }
    if (rt->target->targetId < 0 || !visible) {
        muzzle.x = rt->anim->frame->t[0];
        muzzle.y = rt->anim->frame->t[1];
        muzzle.z = rt->anim->frame->t[2];
        muzzle.y = -muzzle.y;
        sfTsDistance(&muzzle, &target->hitPos, &dist);
        if (dist < 961) {
            ref = sfTsDamage[weapon].nearDamage;
        } else {
            ref = sfTsDamage[weapon].farDamage;
        }
        if (target->victim >= 0) {
            if (target->victim == sfTsPlayerId) {
                goto done;
            }
            sfTsDamageGobj(rt->id, rt->id, target->victim, ref, sfTsDeathAction(weapon));
            return 0;
        }
        if (weapon != 16) {
            int16_t fx16;
            int32_t id;
            void *tex;
            SfTsVec *hit;
            SfTsVec *normal;

            fx16 = fx;
            id = rt->id;
            tex = BulletTextureGet(fx16);
            hit = &target->hitPos;
            normal = &target->hitNormal;
            if (tex != 0) {
                sfTsRegister(hit, normal, &dir, tex, 0);
            }
            sfTsTerrain(id, &hit->x, &normal->x, &dir.x, fx16);
        } else {
            sfTsTerrain(rt->id, &target->hitPos.x, &target->hitNormal.x, &dir.x, (int16_t)fx);
        }
        if (rt->id == sfTsPlayerId) {
            goto missed;
        }
        return 0;
    }
    if (target->lastTarget != target->targetId) {
        target->lastTarget = target->targetId;
        target->tick = target->prevTick = sfTsTick;
        target->hits = 0;
    } else if (rt->target->flags & 2) {
        target->prevTick = target->tick;
        target->tick = sfTsTick;
        if (++target->hits > 100) {
            target->hits = 100;
        }
    }
    if (rt->npcState == 2) {
        if (t->id == sfTsPlayerId && sfTsNoDamage(rt->id)) {
            value = 0;
        }
        if (value >= 120) {
            return value;
        }
    } else if (value >= 100 || weapon == 16) {
        return 100;
    }
    if (!canHit || value <= 0 || value < sfTsRand() % 100) {
        SfTsVec v;

        if (rt->npcState == 2) {
            SfTsObj *vic;

            vic = 0;
            if (target->victim >= 0) {
                vic = sfTsInfos[rt->target->victim].runtime;
            }
            if (vic != 0 && !(vic->npcState == 1 || vic->npcState == 2) && vic->healthInfo->health > 0) {
                int32_t saved = target->targetId;

                target->targetId = -1;
                sfTsDamageGobj(rt->id, rt->id, target->victim, sfTsDamage[weapon].farDamage, sfTsDeathAction(weapon));
                target->targetId = saved;
                goto done;
            }
            if ((rt->target->flags & 2) && target->targetId == sfTsPlayerId) {
                if (sfTsMissPoint(t, &me.x, &me.x, &v.x) == 1) {
                    int16_t fx2 = sfTsDefaultFx;
                    int32_t id = rt->id;
                    void *tex = BulletTextureGet(fx2);

                    if (tex != 0) {
                        sfTsRegister(&me, &v, &v, tex, 0);
                    }
                    sfTsTerrain(id, &me.x, &v.x, &v.x, fx2);
                }
                return 0;
            }
            if (vic == 0) {
                sfTsTerrain(rt->id, &target->hitPos.x, &target->hitNormal.x, &target->hitNormal.x, (int16_t)fx);
            }
            return 0;
        }
        if (rt->target->flags & 2) {
            v.x = me.x - target->hitPos.x;
            v.y = me.y - target->hitPos.y;
            v.z = me.z - target->hitPos.z;
            target->hitPos.x += (v.x >> 4) + (sfTsRand() & 0xFF) - 127;
            target->hitPos.y += (v.y >> 4) + (sfTsRand() & 0xFF) - 127;
            target->hitPos.z += (v.z >> 4) + (sfTsRand() & 0xFF) - 127;
            sfTsTerrain(rt->id, &target->hitPos.x, &target->hitNormal.x, &v.x, (int16_t)fx);
        } else if (target->victim >= 0) {
            if (target->victim != sfTsPlayerId) {
                muzzle.x = rt->anim->frame->t[0];
                muzzle.y = rt->anim->frame->t[1];
                muzzle.z = rt->anim->frame->t[2];
                muzzle.y = -muzzle.y;
                sfTsDistance(&muzzle, &target->hitPos, &dist);
                sfTsDamageGobj(rt->id, rt->id, target->victim,
                               dist < 961 ? sfTsDamage[weapon].nearDamage : sfTsDamage[weapon].farDamage,
                               sfTsDeathAction(weapon));
            }
        } else {
            sfTsTerrain(rt->id, &target->hitPos.x, &target->hitNormal.x, &target->hitNormal.x, (int16_t)fx);
        }
missed:
        sfTsStreak = sfTsStreak > 0 ? -1 : sfTsStreak - 1;
done:
        __asm__("" : : : "memory");
        return 0;
    }
    sfTsStreak = sfTsStreak < 0 ? 1 : sfTsStreak + 1;
    return value;
}
#endif


/* SF1 unit: demo_map_matches part 166 of 270 */
/* 0x800340AC: TargetPickSurfacePoint (prototype counterpart func_80034D24 (target.c), unnamed in both MAPs). Target surface sampler: picks a random polygon from the object's animation polygon list; when an eye point is given, walks the list from there until it finds a sized polygon (data word-aligned, flag byte bit 0x40 clear) facing the eye. For the chosen polygon it returns a random point (vertex 0 plus random 12-bit fractions of each edge toward the other vertices, Y negated) and its Y-negated normal. Returns 1 when a polygon was chosen, else 0. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
uint8_t TargetPickSurfacePoint(void *objArg, int32_t *eye, int32_t *point, int32_t *normal)
{
    typedef struct { int16_t x, y, z, w; } SfTpSVec;
    typedef struct {
        int32_t numVerts;
        uint32_t *data;
        SfTpSVec *normal;
        int32_t pad0C[2];
        SfTpSVec *verts[4];
    } SfTpPoly;
    typedef struct SfTpNode { int32_t pad0; struct SfTpNode *next; SfTpPoly poly; } SfTpNode;
    typedef struct { uint8_t pad0[40]; SfTpNode *polys; } SfTpAnim;
    typedef struct { uint8_t pad0[8]; SfTpAnim *anim; } SfTpObj;
    extern int rand(void);
    extern int32_t EGSMathFIXMul(int32_t a, int32_t b);
#define obj ((SfTpObj *)objArg)
    int32_t step[3];
    SfTpNode *node;
    SfTpNode *pick;
    SfTpPoly *poly;
    int32_t count;
    int32_t r;
    int32_t t;
    uint32_t size;
    uint8_t found;

    count = 0;
    for (node = obj->anim->polys; node != NULL; node = node->next)
        count++;
    if (count == 0)
        return 0;
    r = rand() % count;
    node = obj->anim->polys;
    for (count = 0; count < r;) {
        count++;
        node = node->next;
    }
    pick = node;
    if (eye != NULL) {
        found = 0;
        do {
            int32_t d[3];
            SfTpPoly *p;
            SfTpSVec *v;
            SfTpSVec *n;
            uint8_t *flags;
            uint32_t *data;

            p = &node->poly;
            data = p->data;
            if ((uint32_t)data & 3) {
                size = 0;
            } else {
                if (p->numVerts == 4)
                    flags = (uint8_t *)data - 1;
                else
                    flags = (uint8_t *)data - 12;
                if (*flags & 0x40)
                    size = 0;
                else
                    size = data[-1] & 0x7FFFFFFF;
            }
            if (size != 0) {
                v = p->verts[0];
                n = p->normal;
                d[0] = v->x - eye[0];
                d[1] = -v->y - eye[1];
                d[2] = v->z - eye[2];
                if (n->x * d[0] - n->y * d[1] + n->z * d[2] <= 0) {
                    found = 1;
                    pick = node;
                }
            }
            node = node->next;
            if (node == NULL)
                node = obj->anim->polys;
        } while (!found && node != NULL && node != pick);
    } else {
        found = 1;
    }
    if (found == 1) {
        poly = &pick->poly;
        point[0] = poly->verts[0]->x;
        point[1] = poly->verts[0]->y;
        point[2] = poly->verts[0]->z;
        for (count = 1; count < poly->numVerts; count++) {
            step[0] = poly->verts[count]->x - point[0];
            step[1] = poly->verts[count]->y - point[1];
            step[2] = poly->verts[count]->z - point[2];
            t = rand() & 0xFFF;
            step[0] = EGSMathFIXMul(step[0], t);
            step[1] = EGSMathFIXMul(step[1], t);
            step[2] = EGSMathFIXMul(step[2], t);
            point[0] += step[0];
            point[1] += step[1];
            point[2] += step[2];
        }
        point[1] = -point[1];
        normal[0] = poly->normal->x;
        normal[1] = -poly->normal->y;
        normal[2] = poly->normal->z;
    }
    return found;
#undef obj
}
#endif


/* SF1 unit: counterpart_matches part 96 of 127 */
/* 0x80034450: TargetViewConeCheck (prototype and demo MAP name). View-cone test from a position along a direction to a point: returns 0 beyond the range; otherwise compares the yaw to the point with the facing yaw (wrapped to +/-2048) and returns 1 inside half the field of view, or 2 for the player just outside it when holding a kind-1 weapon or closer than 641 and within 1024. For the player with a kind-2 weapon outside target mode it also checks the pitch against half the field of view and reports 0 when that fails. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
int32_t TargetViewConeCheck(int32_t id, SfFixVector3 *from, SfFixVector3 *dir, int32_t range, int32_t fov, SfFixVector3 *to)
{
    typedef struct SfConeWeapon { uint8_t pad_0[12]; uint32_t flags; uint8_t pad_10[16]; } SfConeWeapon;
    typedef struct SfConeVec { int32_t x; int32_t y; int32_t z; } SfConeVec;
    typedef struct SfConeAngles { int32_t dirYaw; int32_t toYaw; int32_t dYaw; int32_t dirPitch; int32_t toPitch; int32_t dPitch; } SfConeAngles;
#ifdef SF_PS1_MATCHING
    extern SfConeWeapon sfConeWeapon[] __asm__("gWeaponInfo");
    extern int32_t sfConeCurrent __asm__("gCurrentWeapon");
#else
    extern uint8_t gWeaponInfo[];
    extern int32_t gCurrentWeapon[];
#define sfConeWeapon ((SfConeWeapon *)(void *)gWeaponInfo)
#define sfConeCurrent (gCurrentWeapon[0])
#endif
    extern int32_t gPlayerOffset;
    extern uint8_t SfByte_80116B7C;
    int32_t dist;
    int32_t result;
    uint8_t visible;
    int32_t d;

    result = 0;
    EGSGeometry_GetFuzzyDistancePoint2Point((uint32_t)(uintptr_t)from, (uint32_t)(uintptr_t)to, (uint32_t)(uintptr_t)&dist);
    visible = 1;
    if (dist < range) {
        SfConeVec diff;
        SfConeAngles a;
        int32_t *yaw = &a.dirYaw;

        *yaw = ratan2(dir->x, dir->z);
        diff.x = to->x - from->x;
        diff.y = to->y - from->y;
        diff.z = to->z - from->z;
        a.toYaw = ratan2(diff.x, diff.z);
        a.dYaw = a.toYaw - a.dirYaw;
        if (a.dYaw > 2048) {
            a.dYaw -= 4096;
        } else if (a.dYaw < -2048) {
            a.dYaw += 4096;
        }
        if (id == gPlayerOffset && ((sfConeWeapon[sfConeCurrent].flags >> 3) & 7) == 2 && !SfByte_80116B7C) {
            EGSGeometryINT_VectorGetAngleFromXZPlane(&dir->x, &a.dirPitch);
            EGSGeometryINT_VectorGetAngleFromXZPlane(&diff.x, &a.toPitch);
            a.dPitch = a.toPitch - a.dirPitch;
            if (a.dPitch > 2048) {
                a.dPitch -= 4096;
            } else if (a.dPitch < -2048) {
                a.dPitch += 4096;
            }
            if (abs(a.dPitch) > fov >> 1) {
                visible = 0;
            }
        }
        d = abs(a.dYaw);
        if (fov >> 1 >= d) {
            result = 1;
        } else if (id == gPlayerOffset && (((sfConeWeapon[sfConeCurrent].flags >> 3) & 7) == 1 || dist < 641) && d < 1025) {
            result = 2;
        }
    }
    if (!visible) {
        result = 0;
    }
    return result;
#undef sfConeWeapon
#undef sfConeCurrent
}


/* SF1 unit: claude_main_r3 part 7 of 35 */
/* 0x800346D0: JoystickRequestBindingAction (retail inventory name). Requests the CAS action of a record (word 4) for the joystick-controlled object when the record count (halfword 20) is positive. Match-main round 3, reconstructed from the US retail executable. */
void JoystickRequestBindingAction(uint8_t *action)
{
    typedef struct SfCjObj {
        uint8_t pad00[2];
        int16_t id;
    } SfCjObj;
    typedef struct SfCjInfo {
        int32_t type;
        uint8_t pad04[48];
        SfCjObj *runtime;
        uint8_t pad38[20];
    } SfCjInfo;
#ifdef SF_PS1_MATCHING
    extern SfCjInfo *sfCjInfos __asm__("gameObjectsInfo");
#define SF_CJ_INFOS sfCjInfos
#else
#define SF_CJ_INFOS ((SfCjInfo *)(void *)gameObjectsInfo)
#endif
    extern int32_t gCASJoystickGobjID;
    extern void CASRequestAction(int32_t id, int32_t action);
    SfCjObj *obj = SF_CJ_INFOS[gCASJoystickGobjID].runtime;

    if (*(int16_t *)(action + 20) > 0)
        CASRequestAction(obj->id, *(int32_t *)(action + 4));
#undef SF_CJ_INFOS
}


/* SF1 unit: claude_main_r1 part 10 of 29 */
/* 0x80034734: JoystickClearExtraBindings (retail inventory name). Clears joystick bindings 9..15 of one pad in mJoyBtnInfo. Reconstructed from the US retail executable. */
void JoystickClearExtraBindings(int32_t pad)
{
    uint32_t i;
    uint8_t *binding;

    for (i = 9; i < 16; i++) {
        binding = (uint8_t *)&mJoyBtnInfo[pad][i];
        *(int32_t *)(binding + 0) = 0;
        *(int32_t *)(binding + 4) = 0;
        binding[8] = 0;
        *(int32_t *)(binding + 12) = 0;
        *(int16_t *)(binding + 20) = 0;
    }
}


/* SF1 unit: claude_main_r3 part 17 of 35 */
/* 0x8003477C: JoystickLoadConfig0Defaults (retail inventory name). Loads joystick configuration 0 bindings 0..8 from the default table D_8010BCC0 through gJoyMap, then clears bindings 9..15 with JoystickClearExtraBindings. Match-main round 3, reconstructed from the US retail executable. */
void JoystickLoadConfig0Defaults(void)
{
    extern uint32_t gJoyMap[];
    extern void JoystickClearExtraBindings(int32_t pad);
#ifdef SF_PS1_MATCHING
    extern SfJoystickBinding sfJbDefaults[] __asm__("D_8010BCC0");
#else
    static SfJoystickBinding sfJbDefaults[9];
#endif
    uint32_t i;

    for (i = 0; i < 9; i++)
        mJoyBtnInfo[0][i] = sfJbDefaults[gJoyMap[i]];
    JoystickClearExtraBindings(0);
}

/* 0x800348D0: JoystickLoadConfig2Defaults (retail inventory name). Loads joystick configuration 2 bindings 0..8 from the default table D_8010BD98 through gJoyMap, then clears bindings 9..15. Match-main round 3, reconstructed from the US retail executable. */
void JoystickLoadConfig2Defaults(void)
{
    extern uint32_t gJoyMap[];
    extern void JoystickClearExtraBindings(int32_t pad);
#ifdef SF_PS1_MATCHING
    extern SfJoystickBinding sfJbDefaults[] __asm__("D_8010BD98");
#else
    static SfJoystickBinding sfJbDefaults[9];
#endif
    uint32_t i;

    for (i = 0; i < 9; i++)
        mJoyBtnInfo[2][i] = sfJbDefaults[gJoyMap[i]];
    JoystickClearExtraBindings(2);
}

/* 0x80034964: JoystickLoadConfig6Defaults (retail inventory name). Loads joystick configuration 6 bindings 0..8 from the default table D_8010BE70 through gJoyMap, then clears bindings 9..15. Match-main round 3, reconstructed from the US retail executable. */
void JoystickLoadConfig6Defaults(void)
{
    extern uint32_t gJoyMap[];
    extern void JoystickClearExtraBindings(int32_t pad);
#ifdef SF_PS1_MATCHING
    extern SfJoystickBinding sfJbDefaults[] __asm__("D_8010BE70");
#else
    static SfJoystickBinding sfJbDefaults[9];
#endif
    int32_t i;

    for (i = 0; i < 9; i++)
        mJoyBtnInfo[6][i] = sfJbDefaults[gJoyMap[i]];
    JoystickClearExtraBindings(6);
}


/* SF1 unit: claude_main_r1 part 19 of 29 */
/* 0x80034810: JoystickCopyConfig0To1 (retail inventory name). Copies the 16 default joystick bindings (mJoyBtnInfo configuration 0) to configuration 1. Match-main round 2, reconstructed from the US retail executable. */
void JoystickCopyConfig0To1(void)
{
    int32_t i;

    for (i = 0; i < 16; i++)
        mJoyBtnInfo[1][i] = mJoyBtnInfo[0][i];
}

/* 0x80034870: JoystickCopyConfig0To3 (retail inventory name). Copies the 16 default joystick bindings (mJoyBtnInfo configuration 0) to configuration 3. Match-main round 2, reconstructed from the US retail executable. */
void JoystickCopyConfig0To3(void)
{
    int32_t i;

    for (i = 0; i < 16; i++)
        mJoyBtnInfo[3][i] = mJoyBtnInfo[0][i];
}

/* 0x800349F8: JoystickCopyConfig0To7 (retail inventory name). Copies the 16 default joystick bindings (mJoyBtnInfo configuration 0) to configuration 7. Match-main round 2, reconstructed from the US retail executable. */
void JoystickCopyConfig0To7(void)
{
    int32_t i;

    for (i = 0; i < 16; i++)
        mJoyBtnInfo[7][i] = mJoyBtnInfo[0][i];
}


