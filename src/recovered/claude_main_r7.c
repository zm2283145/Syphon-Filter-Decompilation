/* Claude match-main round 7 (2026-12-13): MAIN routines reconstructed from US retail SCUS_942.40 (clean C, no forcing
   constructs). Kept in its own translation unit so block-scope views do not collide with the earlier rounds. */
#include "sf/recovered.h"
#include "sf/main_a_retail.h"
#ifdef _MSC_VER
#pragma warning(disable: 4210) /* block-scope declarations mirror the original unit */
#pragma warning(disable: 4244) /* narrowing stores mirror the original byte and halfword writes */
#endif

/* 0x80025DFC: sub_80025DFC (counterpart of the prototype SIPHON.MAP iPlayerShoot, player.c; inventory name kept). Player fire button: action 7 (pressed) starts a grenade throw, uses the flashlight/level object/key items, raises the weapon or plays the shoot animation outside sniper mode, fires the taser, and when the weapon's fire delay has passed fires a round (gun flash, sniper or target shot with distance-dependent near/far damage and the hit callback SfWord_80116B0C, consecutive-hit count, fired callback) or reloads / clicks empty, posting message 7 when a burst completes; action 8 (released) toggles the flashlight, stops the taser, lowers weapon 18, throws a primed grenade or reports a short burst. Retail differs from the prototype: weapon 18 requests CAS 61 outside sniper mode 4, hold animations are 59/60, no health test before damage, and the release path checks CAS flags 0x1001400/0x800. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. PS1-only: the body builds only for PS1 matching (it reads retail layouts through 32-bit pointer views); host builds keep their existing stand-in, if any. */
#ifdef SF_PS1_MATCHING
void sub_80025DFC(uint8_t *gobjPtr, int32_t action)
{
    typedef struct SfPsVec {
        int32_t vx, vy, vz, pad;
    } SfPsVec;
    typedef struct SfPsCas {
        uint32_t flags;
        uint32_t flags2;
        uint8_t active;
    } SfPsCas;
    typedef struct SfPsTarget {
        int16_t targetId;
    } SfPsTarget;
    typedef struct SfPsNpc {
        uint8_t pad00[44];
        int16_t playerDist;
    } SfPsNpc;
    typedef struct SfPsFrame {
        uint8_t pad00[20];
        int32_t pos[3];
    } SfPsFrame;
    typedef struct SfPsAnim {
        uint8_t pad00[12];
        SfPsFrame *frame;
    } SfPsAnim;
    typedef struct SfPsGobj {
        uint8_t flags0;
        uint8_t flags1;
        int16_t id;
        int32_t unk04;
        SfPsAnim *anim;
        SfPsVec *move;
        SfPsCas *cas;
        SfPsTarget *target;
        uint8_t *healthInfo;
        SfPsNpc *npc;
    } SfPsGobj;
    typedef struct SfPsInfo {
        int32_t type;
        uint8_t pad04[32];
        union {
            uint8_t weapon;
            uint32_t word;
        } flags24;
        uint8_t pad28[12];
        SfPsGobj *runtime;
        uint8_t pad38[20];
    } SfPsInfo;
    typedef struct SfPsWeapon {
        uint8_t pad00[12];
        uint32_t flags;
        uint8_t pad10[4];
        union {
            uint32_t word;
            struct {
                uint16_t lo;
                uint16_t hi;
            } half;
        } damage;
        uint8_t pad18[4];
        uint32_t flash;
    } SfPsWeapon;
    extern SfPsInfo *sfPsInfos __asm__("gameObjectsInfo");
    extern SfPsWeapon sfPsWeapons[] __asm__("gWeaponInfo");
    extern int32_t gCurrentWeapon;
    extern int32_t gExeTick;
    extern int16_t particleTaserState;
    extern int32_t gPlayerFlashlight;
    extern int32_t SfWord_80116938;
    extern uint8_t mShootReqFlag;
    extern SfPsGobj *mGrenadeGobj[2];
    typedef struct SfPsShoot {
        uint8_t released;
        int32_t burst;
        uint32_t lastTick;
    } SfPsShoot;
    extern SfPsShoot mShootInfo;
    extern void (*SfWord_80116B0C)(int16_t id, int32_t bones);
    extern void WeaponGetRounds(int32_t weapon, int32_t *rounds, int32_t *clips);
    extern void CASRequestAction(int16_t id, int32_t action);
    extern void sub_80090490(void);
    extern void UseKey(void);
    extern void PlayerShootCASAnimCB(int16_t id, int32_t a, int32_t b);
    extern void sub_80046A74(SfPsGobj *gobj, int32_t on);
    extern uint8_t sfPsIsTime(uint32_t tick, uint32_t delay) __asm__("GameSysIsTime");
    extern void WeaponSubRound(SfPsGobj *gobj);
    extern void SniperShoot(void);
    extern int32_t sub_8003352C(SfPsGobj *gobj, int32_t canHit, int32_t c);
    extern int32_t WeaponGetDeathAction(int32_t weapon);
    extern void DamageGOBJ(int32_t from, int32_t by, int32_t to, int32_t damage, int32_t kind);
    extern void WeaponDoFiredCallback(int32_t id, int32_t weapon);
    extern void SysPlaySong(int32_t a, int32_t song, void *gobj, int32_t d);
    extern void iPlayerFlashlightChangeState(int32_t on);
    extern void sub_80015364(int32_t a, int32_t b, int32_t c, int32_t d, int32_t e, int32_t f, int32_t g, int32_t h);
#define gobj ((SfPsGobj *)gobjPtr)
#define SF_PS_GRENADE(w) ((uint32_t)((w) - 0x13) < 2)
#define SF_PS_NPC_WEAPON(info) \
    ((info)->flags24.weapon != 0 ? (info)->flags24.weapon \
     : ((info)->flags24.word & 0x3000) != 0x1000 ? (((info)->flags24.word & 0x3000) == 0x2000 ? 0x14 : 0) \
                                                  : 0x13)
#define SF_PS_FIRE_MODE(w) ((sfPsWeapons[w].flags >> 8) & 7)
#define SF_PS_HOLD_TYPE(w) ((sfPsWeapons[w].flags >> 3) & 7)
    int32_t weapon = gobj->id != gPlayerOffset ? SF_PS_NPC_WEAPON(&sfPsInfos[gobj->id]) : gCurrentWeapon;
    int32_t rounds;
    int32_t clips;
    SfPsGobj *target;

    if (!(gobj->cas->flags2 & 0x10)
        && ((gobj->cas->flags & 0x1080000)
            || (gobj->cas->active == 8 && (!(gobj->cas->flags & 0x200000) || SF_PS_GRENADE(weapon))))) {
        if (action == 8) {
            sub_80046A74(gobj, 0);
        }
        return;
    }
    WeaponGetRounds(weapon, &rounds, &clips);
    if (action == 7) {
        if (SF_PS_GRENADE(weapon)) {
            if (rounds != 0 && mShootInfo.released != 0 && mGrenadeGobj[0]->flags0 != 0) {
                mShootInfo.released = 0;
                mShootInfo.lastTick = gExeTick;
            }
            if (SfWord_80116938 != 0) {
                SfWord_80116938 = 0;
            }
            return;
        }
        if (weapon == 0x15) {
            return;
        }
        if (weapon == 0x12 && gSniperMode != 4) {
            CASRequestAction(gobj->id, 61);
            return;
        }
        if ((uint32_t)(weapon - 0x18) < 2) {
            sub_80090490();
            return;
        }
        if (weapon == 0x17) {
            UseKey();
            return;
        }
        if (gSniperMode == 0) {
            if (!(gobj->cas->flags & 0x100)) {
                CASRequestAction(gobj->id, 43);
                mShootReqFlag = 1;
                if (gobj->cas->active == 8) {
                    PlayerShootCASAnimCB(gobj->id, 0x15, 1);
                }
                return;
            }
            if ((gobj->cas->flags & 0x120) == 0x100 && !(gobj->cas->flags2 & 0x10)) {
                if (gobj->cas->active == 8) {
                    PlayerShootCASAnimCB(gobj->id, 0x15, 1);
                }
                return;
            }
        }
        if (weapon == 14 && particleTaserState != 3) {
            sub_80046A74(gobj, 1);
            return;
        }
        if ((uint32_t)(SF_PS_FIRE_MODE(weapon) - 1) < 2) {
            if (SF_PS_HOLD_TYPE(weapon) == 1) {
                CASRequestAction(gobj->id, 59);
            } else if (SF_PS_HOLD_TYPE(weapon) == 2) {
                CASRequestAction(gobj->id, 60);
            }
        }
        if (sfPsIsTime(mShootInfo.lastTick, (sfPsWeapons[weapon].damage.word >> 26) & 0x1F)
            && ((SF_PS_FIRE_MODE(weapon) == 0 && mShootInfo.released != 0) || (uint32_t)(SF_PS_FIRE_MODE(weapon) - 1) < 2)) {
            mShootInfo.released = 0;
            mShootInfo.lastTick = gExeTick;
            if (rounds != 0) {
                mShootInfo.burst++;
                WeaponSubRound(gobj);
                EGSAnimGunFlash2((SfGunFlashOwner *)gobj->anim, 3, sfPsWeapons[gCurrentWeapon].flash);
                if (gSniperMode != 0) {
                    SniperShoot();
                } else if (sub_8003352C(gobj, 1, 0)) {
                    SfPsVec pos;
                    int32_t dist;

                    target = sfPsInfos[gobj->target->targetId].runtime;
                    if (SfWord_80116B0C != 0) {
                        SfWord_80116B0C(target->id, 0);
                    }
                    if (target->npc != 0) {
                        dist = target->npc->playerDist;
                    } else {
                        pos.vx = target->anim->frame->pos[0];
                        pos.vy = target->anim->frame->pos[1];
                        pos.vz = target->anim->frame->pos[2];
                        pos.vy = -pos.vy;
                        EGSGeometry_GetFuzzyDistancePoint2Point((uint32_t)(uintptr_t)gobj->move, (uint32_t)(uintptr_t)&pos,
                                                                (uint32_t)(uintptr_t)&dist);
                    }
                    DamageGOBJ(gobj->id, gobj->id, target->id,
                               (dist <= 0x3C0 ? sfPsWeapons[weapon].damage.word >> 6 : sfPsWeapons[weapon].damage.half.hi) & 0x3FF,
                               (int16_t)WeaponGetDeathAction(weapon));
                    SfWord_80116938++;
                } else {
                    SfWord_80116938 = 0;
                }
                if (!SF_PS_GRENADE(weapon)) {
                    WeaponDoFiredCallback(gPlayerOffset, weapon);
                }
            } else if (mShootInfo.burst > 100) {
                mShootInfo.burst = 0;
            } else if (clips != 0 && gobj->cas->active != 8) {
                WeaponSubRound(gobj);
            } else {
                SysPlaySong(1, 0x12, 0, 0);
            }
        }
        if (mShootInfo.burst == 101 || mShootInfo.burst == 102) {
            sub_80015364(7, 4, gobj->id, gobj->id, 0, 0, 0, 0);
        } else if (mShootInfo.burst > 102) {
            mShootInfo.burst = 0;
        }
    } else if (action == 8) {
        mShootInfo.released = 1;
        if (weapon == 0x15) {
            if (gPlayerFlashlight) {
                CASRequestAction(gobj->id, 44);
                iPlayerFlashlightChangeState(0);
            } else {
                CASRequestAction(gobj->id, 43);
                iPlayerFlashlightChangeState(1);
            }
        }
        if (weapon == 14) {
            sub_80046A74(gobj, 0);
            return;
        }
        if (weapon == 0x12) {
            CASRequestAction(gobj->id, 13);
            return;
        }
        {
            uint32_t flags = gobj->cas->flags;

            if (!(flags & 0x1001400)) {
                if (SF_PS_GRENADE(weapon) && mGrenadeGobj[0]->flags0 != 0 && rounds != 0 && !(flags & 0x800)) {
                    mGrenadeGobj[0]->unk04 = weapon;
                    CASRequestAction(gobj->id, 59);
                    WeaponSubRound(gobj);
                    return;
                }
                if (SF_PS_FIRE_MODE(weapon) == 1 && rounds != 0 && mShootInfo.burst < 3) {
                    mShootInfo.burst += 100;
                    sub_80015364(7, 4, gobj->id, gobj->id, 0, 0, 0, 0);
                    return;
                }
            }
        }
        mShootInfo.burst = 0;
    }
#undef gobj
#undef SF_PS_GRENADE
#undef SF_PS_NPC_WEAPON
#undef SF_PS_FIRE_MODE
#undef SF_PS_HOLD_TYPE
}
#endif
