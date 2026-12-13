/* Claude match-main round 13 (2026-12-13): MAIN routines reconstructed from US retail SCUS_942.40, each started from its
   MrSapps/UnfilteredSyphon prototype counterpart. Kept in its own translation unit so block-scope views do not collide with
   the earlier rounds. */
#include "sf/recovered.h"
#include "sf/main_a_retail.h"
#include "sf/main_a_inline.h"
#ifdef _MSC_VER
#pragma warning(disable: 4210) /* block-scope declarations mirror the original unit */
#pragma warning(disable: 4244) /* narrowing stores mirror the original byte and halfword writes */
#endif

/* 0x8003F634: sub_8003F634 (prototype interface.c func_8003FBE4, a static with no MAP entry; called by InterfaceUpdate). Target cursor update: targeting comes from the player's target id (target mode only); retail adds the sniper-cursor condition (sniper mode 1 and the player not in CAS state 8, or in state 8 with CAS flag 0x200000 and holding neither weapon 19 nor 20, using the prototype cobj.c HMDLOS_WEAPON form of the weapon lookup with the player's own weapon from gCurrentWeapon). While a cursor is wanted and the player lives it creates/switches the cursor (sub_8003E6E0 / iDeleteTargetCursor), aims it at the target (sub_8003F2F0) or at SniperGetTarget (retail: one call that also returns the sniper target id), clamps it (sub_8003F4B0) and marks it fresh when it moved more than 16 units; otherwise it fades it (sub_8003E908(-1)) and keeps the last position. Then projects the point and lays the cursor out (sub_8003E984 for mode 1; mode 2 = retail sub_8003EE3C with a size from sub_800D0028 of the sniper target's model, 0 without one) and recolours the twelve cursor lines with a random flicker. The recolour loop is the prototype's byte-offset loop (i = 0x108 down to 0 by 0x18 over the colour words, taken as-is). Clean C. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, src/main/interface.c, used with the author's permission) as orientation. PS1-only: host builds keep their xport definition. */
#ifdef SF_PS1_MATCHING
void sub_8003F634(void)
{
    typedef struct SfTuCas { uint32_t flags; uint8_t pad04[4]; uint8_t active; } SfTuCas;
    typedef struct SfTuTarget { int16_t targetId; } SfTuTarget;
    typedef struct SfTuHealth { uint8_t pad00[8]; int16_t health; } SfTuHealth;
    typedef struct SfTuAnim { uint8_t pad00[8]; uint8_t *hmd; } SfTuAnim;
    typedef struct SfTuGobj { uint8_t pad00[2]; int16_t id; uint8_t pad04[12]; SfTuCas *cas; SfTuTarget *target; SfTuHealth *healthInfo; } SfTuGobj;
    typedef struct SfTuInfo { uint8_t pad00[0x24]; union { uint8_t weapon; uint32_t flags; } w24; uint8_t pad28[12]; SfTuAnim *runtime; uint8_t pad38[20]; } SfTuInfo;
    extern SfTuInfo *sfTuInfo_ __asm__("gameObjectsInfo");
    extern SfTuGobj *sfTuPlayer_ __asm__("gObjPlayer");
    extern int32_t sfTuPlayerOffset_ __asm__("gPlayerOffset");
    extern int32_t sfTuCurrentWeapon_ __asm__("gCurrentWeapon");

    /* Weapon an object carries (prototype cobj.c HMDLOS_WEAPON) */
    #define SF_TU_NPC_WEAPON(id)                                                              \
        (sfTuInfo_[id].w24.weapon != 0                                                          \
             ? sfTuInfo_[id].w24.weapon                                                         \
             : ((sfTuInfo_[id].w24.flags & 0x3000) != 0x1000 ? ((sfTuInfo_[id].w24.flags & 0x3000) == 0x2000 ? 20 : 0) : 19))
    #define SF_TU_PLAYER_WEAPON() \
        (sfTuPlayer_->id != sfTuPlayerOffset_ ? SF_TU_NPC_WEAPON(sfTuPlayer_->id) : sfTuCurrentWeapon_)
    typedef struct SfTuLine { int32_t link; int32_t depth; uint32_t tag; int32_t color; int32_t xy0; int32_t xy1; } SfTuLine;
    extern uint8_t sfTuTargetMode_ __asm__("SfByte_80116B7C");
    extern int32_t sfTuSniperMode_ __asm__("gSniperMode");
    extern int16_t sfTuCursorMode_ __asm__("SfHalf_801169EE");
    extern int16_t sfTuCursorX_ __asm__("mTargetCursorPosition");
    extern int16_t sfTuCursorY_ __asm__("SfHalf_801169EA");
    extern int16_t sfTuCursorZ_ __asm__("SfHalf_801169EC");
    extern int32_t sfTuCursorScale_ __asm__("SfTargetCursorActive");
    extern void **sfTuCamera_ __asm__("gCamera");
    extern SfTuLine sfTuLines_[36] __asm__("SfTargetCursorPolys");
    extern void sub_8003E6E0(int32_t targeting);
    extern void iDeleteTargetCursor(void);
    extern int32_t sub_8003E908(int32_t step);
    extern void sub_8003F2F0(SfTcVec *pos);
    extern SfTcVec *sfTuSniperTarget_(int32_t *id) __asm__("SniperGetTarget");
    extern void sfTuToScreen_(SfTcVec *in, void *display, SfTcVec *out) __asm__("EGSDisplayTransformWorldPointToScreen");
    extern void sub_8003E984(SfTcVec *pos, int32_t fresh);
    extern void sub_8003F4B0(SfTcVec *pos);
    extern void sub_8003EE3C(SfTcVec *pos, int32_t fresh, int32_t size);
    SfTcVec pos;
    SfTcVec *aim;
    int32_t targeting = 0;
    int32_t sniper;
    int32_t fresh;
    int32_t targetId;
    int32_t r;
    int32_t c;
    int32_t i;

    if (sfTuTargetMode_) {
        targeting = (uint32_t)~sfTuPlayer_->target->targetId >> 31;
    }
    sniper = 0;
    if (sfTuSniperMode_ == 1 &&
        (sfTuPlayer_->cas->active != 8 ||
         ((sfTuPlayer_->cas->flags & 0x200000) && SF_TU_PLAYER_WEAPON() != 19 && SF_TU_PLAYER_WEAPON() != 20))) {
        sniper = 1;
    }
    fresh = 0;
    targetId = -1;
    if ((targeting || sniper) && sfTuPlayer_->healthInfo->health > 0) {
        if ((targeting || sniper) && sfTuCursorMode_ == 0) {
            sub_8003E6E0(targeting);
        } else if (targeting) {
            if (sfTuCursorMode_ == 2) {
                iDeleteTargetCursor();
                sub_8003E6E0(1);
            }
        } else if (sfTuCursorMode_ == 1) {
            iDeleteTargetCursor();
            sub_8003E6E0(0);
        }
        if (sfTuCursorMode_) {
            sub_8003E908(1);
            if (targeting) {
                sub_8003F2F0(&pos);
            } else {
                aim = sfTuSniperTarget_(&targetId);
                pos.vx = aim->vx;
                pos.vy = aim->vy;
                pos.vz = aim->vz;
            }
            if (targeting && sfTuCursorScale_ >= 4) {
                sub_8003F4B0(&pos);
            }
            if ((uint32_t)(pos.vx - sfTuCursorX_ + 16) < 33 && (uint32_t)(pos.vy - sfTuCursorY_ + 16) < 33 &&
                (uint32_t)(pos.vz - sfTuCursorZ_ + 16) < 33) {
                if (sfTuCursorScale_ < 4) {
                    fresh = 1;
                }
            } else {
                sfTuCursorX_ = pos.vx;
                sfTuCursorY_ = pos.vy;
                sfTuCursorZ_ = pos.vz;
                fresh = 1;
            }
        }
    } else {
        if (!sub_8003E908(-1)) {
            return;
        }
        fresh = 1;
        pos.vx = sfTuCursorX_;
        pos.vy = sfTuCursorY_;
        pos.vz = sfTuCursorZ_;
    }
    sfTuToScreen_(&pos, *sfTuCamera_, &pos);
    pos.vy = -pos.vy;
    if (sfTuCursorMode_) {
        if (sfTuCursorMode_ == 1) {
            sub_8003E984(&pos, fresh);
        } else {
            sub_8003EE3C(&pos, fresh, targetId < 0 ? 0 : (int16_t)sub_800D0028(sfTuInfo_[targetId].runtime->hmd));
        }
        r = rand() & 0x1F;
        c = ((r + 0x21) << 16) | ((r | 0xE0) << 8) | (r + 0x21) | 0x40000000;
        for (i = 0x108; i >= 0; i -= 0x18) {
            *(int32_t *)((uint8_t *)&sfTuLines_[0].color + i) = c;
        }
    }
#undef SF_TU_PLAYER_WEAPON
#undef SF_TU_NPC_WEAPON
}
#endif
