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
