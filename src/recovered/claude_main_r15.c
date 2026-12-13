/* Claude match-main round 15 (2026-12-13): clean MAIN matches. Reconstructed from US retail SCUS_942.40, each started
   from its MrSapps/UnfilteredSyphon prototype counterpart (see each comment). */
#include "sf/recovered.h"
#include "sf/main_a_retail.h"
#include "sf/main_a_inline.h"
#ifdef _MSC_VER
#pragma warning(disable: 4210) /* block-scope declarations mirror the original unit */
#pragma warning(disable: 4244) /* narrowing stores mirror the original byte and halfword writes */
#endif

/* 0x80032340: sub_80032340 (counterpart of the prototype target.c func_80032E24, static, no MAP name; inventory name kept). Picks a target for a game object: NPC-controlled objects (state 2) take the player, or NPCPickNPCTarget (sub_80056F8C) when their NPC flags hold 1 or (retail) 0x100000 while gSysInfo is 13 (the retail test reads the NPC record without the NULL check, as compiled); otherwise the taser target, else the nearest targetable NPC from the NPC list (fully visible within gActivationDistance first, else partly visible in target mode within 32000 (retail)). Retail additions: the player also skips objects rejected by the SfWord_801169BC filter callback, and in target mode the current target is skipped. Borderline (ordinary C): the GOBJ_TYPE macro written out, the prototype's (int16_t) distance compares on the u16 best/alternate distances, FIRST_NPC/NEXT_NPC as block-local macros. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, src/main/target.c, used with the author's permission) as orientation. PS1-only: the host keeps its stand-in. */
#ifdef SF_PS1_MATCHING
int32_t sub_80032340(void *rtArg)
{
    typedef struct SfTpTarget { int16_t targetId; int16_t pad02; uint32_t flags; } SfTpTarget;
    typedef struct SfTpHealth { uint8_t pad00[8]; int16_t health; } SfTpHealth;
    typedef struct SfTpNpc { uint8_t pad00[32]; uint32_t flags; uint8_t pad24[8]; int16_t dist; } SfTpNpc;
    typedef struct SfTpRt { uint8_t pad00[2]; int16_t id; uint8_t pad04[16]; SfTpTarget *target; SfTpHealth *healthInfo; SfTpNpc *npc; uint8_t pad20[2]; uint8_t npcState; } SfTpRt;
    typedef struct SfTpInfo { int32_t modelIndex; uint8_t pad04[48]; SfTpRt *runtime; uint8_t pad38[20]; } SfTpInfo;
    typedef struct SfTpModelInfo { int16_t type; uint8_t pad02[18]; } SfTpModelInfo;
    extern SfTpInfo *sfInfo_ __asm__("gameObjectsInfo");
    extern SfTpModelInfo *sfModelInfo_ __asm__("gameObjectsModelInfo");
    extern int32_t sfPlayerOffset_ __asm__("gPlayerOffset");
    extern uint16_t sfActivationDistance_ __asm__("gActivationDistance");
    extern int16_t sfTaserGobjID_ __asm__("gTaserGobjID");
    extern int16_t sfGetNPCIndex_ __asm__("getNPCIndex");
    extern int32_t sfNpcList_[] __asm__("npcList");
    extern int16_t sfSysInfo_ __asm__("gSysInfo");
    extern uint8_t sfTargetModeFlag_ __asm__("SfByte_80116B7C");
    extern uint8_t (*sfTargetFilter_)(int32_t id) __asm__("SfWord_801169BC");
    extern int32_t sfPickNPCTarget_(int32_t id) __asm__("sub_80056F8C");
    extern uint8_t sfVisible_(SfTpRt *rt, int32_t id, int32_t wide) __asm__("sub_80031F2C");
#define rt ((SfTpRt *)rtArg)
#define FIRST_NPC(id)                       \
    {                                       \
        int32_t i_;                         \
        sfGetNPCIndex_ = 0;                 \
        for (i_ = 0; i_ < 6; i_++) {        \
            (id) = sfNpcList_[i_];          \
            if ((id) >= 0) {                \
                sfGetNPCIndex_ = i_ + 1;    \
                break;                      \
            }                               \
        }                                   \
    }
#define NEXT_NPC(id)                                \
    {                                               \
        int32_t i_;                                 \
        (id) = -1;                                  \
        for (i_ = sfGetNPCIndex_; i_ < 6; i_++) {   \
            (id) = sfNpcList_[i_];                  \
            if ((id) >= 0) {                        \
                sfGetNPCIndex_ = i_ + 1;            \
                break;                              \
            }                                       \
        }                                           \
    }
    SfTpRt *other;
    int32_t best;
    int32_t alt;
    uint16_t bestDist;
    uint16_t altDist;
    int32_t id;
    int32_t type;
    uint8_t ok;
    int32_t vis;

    best = -1;
    alt = -1;
    bestDist = sfActivationDistance_;
    altDist = 32000;
    if (rt->npcState == 2) {
        best = sfPlayerOffset_;
        if ((rt->npc != 0 && (rt->npc->flags & 1)) || ((rt->npc->flags & 0x100000) && sfSysInfo_ == 13)) {
            best = sfPickNPCTarget_(rt->id);
        }
    } else {
        if (sfTaserGobjID_ >= 0) {
            return sfTaserGobjID_;
        }
        FIRST_NPC(id);
        while (id >= 0) {
            other = sfInfo_[id].runtime;
            if (other != 0 && other->healthInfo != 0) {
                type = id != 666 ? sfModelInfo_[sfInfo_[id].modelIndex].type : 666;
                if (rt->id == sfPlayerOffset_) {
                    ok = type != 53 && type != 76 && type != 92 && (sfTargetFilter_ == 0 || sfTargetFilter_(other->id));
                } else {
                    ok = 1;
                }
                if (other->healthInfo->health <= 0 || !ok) {
                    other->target->flags &= ~1;
                }
                if ((other->target->flags & 8) && other->id != rt->id && (!sfTargetModeFlag_ || other->id != rt->target->targetId)) {
                    vis = sfVisible_(rt, other->id, 1);
                    if (vis == 1 && sfTargetModeFlag_ && !(other->target->flags & 0x10)) {
                        vis = 2;
                    }
                    if (vis == 1) {
                        if (other->npc->dist < (int16_t)bestDist) {
                            best = other->id;
                            bestDist = other->npc->dist;
                        }
                    } else if (sfTargetModeFlag_ && vis != 0) {
                        if (other->npc->dist < (int16_t)altDist) {
                            alt = other->id;
                            altDist = other->npc->dist;
                        }
                    }
                }
            }
            NEXT_NPC(id);
        }
    }
    if (alt != -1 && best == -1) {
        best = alt;
    }
    return best;
#undef FIRST_NPC
#undef NEXT_NPC
#undef rt
}
#endif

/* 0x80038E1C: sub_80038E1C (counterpart of the prototype SIPHON.MAP JoystickGobjTurn, joystick.c; inventory name kept because src/xport host drafts reference it). Turns the joystick character toward its movement direction (returned in out): turn speeds, the predicted YXZ angle from the angular velocity, the forward vector, the arctangent heading, EGSGeometry_AngleInterpolate, the active-9 / strafe big-turn handling, then the yaw push into move->unkF0 (still: (6v + 10s) / 22; camera mode 0: / 20, or (retail) / 28 while the strafe mode word SfWord_8010BCA0 is set; else / 32). Retail differences: the strafe test reads SfWord_8010BCA0 == 2 or 3 directly (prototype called JoystickGobjIsInPureStrafe), only camera mode 0 is tested, and the still test drops the CAS flag. The prototype's static inline helpers are shared in include/sf/main_a_inline.h (SfJoyAngleToMatrixYXZ, SfJoyAngleToForward, SfJoyArctan, SfJoyGobjIsStill). Borderline (please screen): SfJoyGobjIsStill is the prototype JoyGobjIsStill minus its CAS-flag test (retail semantics; retail copies its result with a move, so it was an inline there too); written without a helper the routine is 1520 B, 256/381 (local/proto/cand/r15d03.c). Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, src/main/joystick.c, used with the author's permission) as orientation. PS1-only. */
#ifdef SF_PS1_MATCHING
void sub_80038E1C(void *outArg)
{
    typedef struct SfJtInfo { uint8_t pad00[0x34]; SfJtGobj *runtime; uint8_t pad38[20]; } SfJtInfo;
    extern SfJtInfo *sfInfo_ __asm__("gameObjectsInfo");
    extern int32_t sfJoyGobjID_ __asm__("gCASJoystickGobjID");
    extern int32_t sfStrafeMode_ __asm__("SfWord_8010BCA0");
    extern int32_t sfStrafeSide_ __asm__("SfWord_8010BB54");
    extern const SfJtVec sfZero_ __asm__("SfJoyZeroVector");
    extern uint8_t sfCheckMode_(int32_t mode) __asm__("GameCameraCheckMode");
    extern void sfAngleInterpolate_(int32_t from, int32_t to, int32_t speed, int32_t mode, int32_t *step, int32_t *remain) __asm__("EGSGeometry_AngleInterpolate");
#define JOY_ABS(x) ((x) >= 0 ? (x) : -(x))
#define JOY_FIX_TO_INT(x) ((x) >= 0 ? (x) >> 12 : -(-(x) >> 12))
#define out ((SfJtVec *)outArg)
    SfJtGobj *gobj = sfInfo_[sfJoyGobjID_].runtime;
    SfJtTurn *cm;
    SfJtVec vel;
    SfJtVec angle;
    SfJtVec fwd;
    int32_t yaw;
    int32_t target;
    int32_t step;
    int32_t remain;
    int32_t speed;
    int32_t diff;

    if (gobj == 0 || gobj->move == 0 || gobj->move->turn == 0) {
        return;
    }
    cm = gobj->move->turn;
    if (cm->dir.vx != 0 || cm->dir.vy != 0 || cm->dir.vz != 0) {
        *out = cm->dir;
    } else {
        *out = cm->vel;
    }
    if (gobj->cas->flags & 0xC000000) {
        cm->turnSpeedMoving = 0xC00;
    } else {
        cm->turnSpeedMoving = 0x400;
    }
    cm->turnSpeedStill = 0xC00;
    cm->turnSpeedMoving = 0xC00;
    cm->turnSpeedStill = 0xC00;
    cm->turnSpeedMoving = 0xC00;
    vel = gobj->move->unkA0;
    angle = gobj->move->rot;
    angle.vx += JOY_FIX_TO_INT(vel.vx);
    angle.vy += JOY_FIX_TO_INT(vel.vy);
    angle.vz += JOY_FIX_TO_INT(vel.vz);
    SfJoyAngleToForward(&angle, &fwd);
    {
        SfJtVec push = sfZero_;

        if (out->vx != 0 || out->vy != 0 || out->vz != 0) {
            yaw = angle.vy;
            SfJoyArctan(out->vx, out->vz, &target);
            if (cm->type == 5 || cm->type == 8 || cm->type == 9 || cm->type == 6) {
                speed = cm->turnSpeedStill;
            } else {
                speed = cm->turnSpeedMoving;
            }
            sfAngleInterpolate_(yaw, target, speed, 1, &step, &remain);
            diff = step + remain;
            if (gobj->cas->active == 9) {
                if (JOY_ABS(diff) >= 0x78F) {
                    step = 0;
                }
            } else if (JOY_ABS(diff) >= 0x78F && (sfStrafeMode_ == 2 || sfStrafeMode_ == 3)) {
                if ((sfStrafeSide_ == 1 && diff < 0) || (sfStrafeSide_ == 2 && diff > 0)) {
                    step = -step;
                }
            }
            step <<= 12;
            if (SfJoyGobjIsStill(gobj)) {
                push.vy = (vel.vy * 6 + step * 10) / 22;
            } else if (sfCheckMode_(0)) {
                if (sfStrafeMode_ == 0) {
                    push.vy = (vel.vy * 8 + step * 4) / 20;
                } else {
                    push.vy = (vel.vy * 8 + step * 4) / 28;
                }
            } else {
                push.vy = (vel.vy * 8 + step * 4) / 32;
            }
            gobj->move->unkF0.vx += push.vx;
            gobj->move->unkF0.vy += push.vy;
            gobj->move->unkF0.vz += push.vz;
        }
    }
    if (cm->dir.vx != 0 || cm->dir.vy != 0 || cm->dir.vz != 0) {
        *out = cm->dir;
    } else {
        *out = cm->vel;
    }
#undef out
#undef JOY_ABS
#undef JOY_FIX_TO_INT
}
#endif
