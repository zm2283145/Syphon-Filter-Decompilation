#ifndef SF_OVERLAY_SUBWAY2_H
#define SF_OVERLAY_SUBWAY2_H
#include "sf/recovered.h"
#include "sf/upstream_reuse_context.h"

/* Authored name: SUBWAY2 static data word without a prototype MAP symbol. */
#ifdef SF_PS1_MATCHING
extern sint32 sf_subway2_word_80147878;
#else
#define sf_subway2_word_80147878 (*(volatile sint32 *)sf_draft_guest_ptr(0x80147878u))
#endif

/* Authored name: SUBWAY2 static byte. */
#ifdef SF_PS1_MATCHING
extern uint8 sf_subway2_byte_801478C4;
#else
#define sf_subway2_byte_801478C4 (*(volatile uint8 *)sf_draft_guest_ptr(0x801478C4u))
#endif

/* Call boundary: prototype SIPHON.MAP name. */
#ifdef SF_PS1_MATCHING
extern void LevelObjectiveComplete(sint32 objective);
#else
uint32 sf_draft_call(uint32 target, uint32 argc, const uint32 *args);
static __inline uint32 sf_subway2_call4(uint32 target, uint32 argc, uint32 a, uint32 b, uint32 c, uint32 d)
{
    uint32 words[4];
    words[0] = a;
    words[1] = b;
    words[2] = c;
    words[3] = d;
    return sf_draft_call(target, argc, words);
}
#ifndef LevelObjectiveComplete
#define LevelObjectiveComplete(objective) ((void)sf_subway2_call4(0x80017C24u, 1u, (uint32)(objective), 0u, 0u, 0u))
#endif
#endif

/* Authored name: SUBWAY2-read MAIN word. */
#ifdef SF_PS1_MATCHING
extern sint32 sf_subway2_word_80116AB0;
extern sint32 sf_subway2_word_8010DE88;
extern sint32 sf_subway2_word_8014787C;
extern sint32 sf_subway2_word_80147880;
#else
#ifndef sf_subway2_word_80116AB0
#define sf_subway2_word_80116AB0 (*(volatile sint32 *)sf_draft_guest_ptr(0x80116AB0u))
#endif
#ifndef sf_subway2_word_8010DE88
#define sf_subway2_word_8010DE88 (*(volatile sint32 *)sf_draft_guest_ptr(0x8010DE88u))
#endif
#ifndef sf_subway2_word_8014787C
#define sf_subway2_word_8014787C (*(volatile sint32 *)sf_draft_guest_ptr(0x8014787Cu))
#endif
#ifndef sf_subway2_word_80147880
#define sf_subway2_word_80147880 (*(volatile sint32 *)sf_draft_guest_ptr(0x80147880u))
#endif
#endif

/* Call boundaries: MAIN inventory names; sf_subway2_ObjectBombDamagedCallback binds MAP ObjectBombDamagedCallback with this caller two-word ABI. */
#ifdef SF_PS1_MATCHING
extern sint32 sub_8006BC98(sint32 a1, uint32 a2, sint32 a3, uint32 a4);
extern sint32 sub_8006BE10(sint32 a1, sint32 a2);
extern void sub_80066A74(sint16 entity, sint16 id);
extern void sf_subway2_ObjectBombDamagedCallback(sint16 entity, sint16 id);
#else
uint32 sf_draft_call(uint32 target, uint32 argc, const uint32 *args);
static __inline uint32 sf_subway2_b2_call8(uint32 target, uint32 argc, uint32 a, uint32 b, uint32 c, uint32 d, uint32 e, uint32 f, uint32 g, uint32 h)
{
    uint32 words[8];
    words[0] = a;
    words[1] = b;
    words[2] = c;
    words[3] = d;
    words[4] = e;
    words[5] = f;
    words[6] = g;
    words[7] = h;
    return sf_draft_call(target, argc, words);
}
#ifndef sub_8006BC98
#define sub_8006BC98(a1, a2, a3, a4) ((sint32)sf_subway2_b2_call8(0x8006BC98u, 4u, (uint32)(a1), (uint32)(a2), (uint32)(a3), (uint32)(a4), 0u, 0u, 0u, 0u))
#endif
#ifndef sub_8006BE10
#define sub_8006BE10(a1, a2) ((sint32)sf_subway2_b2_call8(0x8006BE10u, 2u, (uint32)(a1), (uint32)(a2), 0u, 0u, 0u, 0u, 0u, 0u))
#endif
#ifndef sub_80066A74
#define sub_80066A74(entity, id) ((void)sf_subway2_b2_call8(0x80066A74u, 2u, (uint32)(entity), (uint32)(id), 0u, 0u, 0u, 0u, 0u, 0u))
#endif
#ifndef sf_subway2_ObjectBombDamagedCallback
#define sf_subway2_ObjectBombDamagedCallback(entity, id) ((void)sf_subway2_b2_call8(0x80091AECu, 2u, (uint32)(entity), (uint32)(id), 0u, 0u, 0u, 0u, 0u, 0u))
#endif
#endif

/* Prototype MAP names ObjectInvisibleMatchToRefID, TextStatusMessage and TextStringMakeNoise (retail 0x800861AC). */
#ifdef SF_PS1_MATCHING
extern sint32 ObjectInvisibleMatchToRefID(sint16 ref, sint32 cls);
extern void sub_8006C620(sint32 a, sint32 b, sint32 c);
extern uint32 TextStatusMessage(sint32 text, sint32 mode);
extern void sub_800861AC(uint16 handle, sint32 mode);
#else
uint32 sf_draft_call(uint32 target, uint32 argc, const uint32 *args);
static __inline uint32 sf_subway2_b3_call8(uint32 target, uint32 argc, uint32 a, uint32 b, uint32 c, uint32 d, uint32 e, uint32 f, uint32 g, uint32 h)
{
    uint32 words[8];
    words[0] = a;
    words[1] = b;
    words[2] = c;
    words[3] = d;
    words[4] = e;
    words[5] = f;
    words[6] = g;
    words[7] = h;
    return sf_draft_call(target, argc, words);
}
#ifndef ObjectInvisibleMatchToRefID
#define ObjectInvisibleMatchToRefID(ref, cls) ((sint32)sf_subway2_b3_call8(0x8002A528u, 2u, (uint32)(ref), (uint32)(cls), 0u, 0u, 0u, 0u, 0u, 0u))
#endif
#ifndef sub_8006C620
#define sub_8006C620(a, b, c) ((void)sf_subway2_b3_call8(0x8006C620u, 3u, (uint32)(a), (uint32)(b), (uint32)(c), 0u, 0u, 0u, 0u, 0u))
#endif
#ifndef TextStatusMessage
#define TextStatusMessage(text, mode) ((uint32)sf_subway2_b3_call8(0x80085D04u, 2u, (uint32)(text), (uint32)(mode), 0u, 0u, 0u, 0u, 0u, 0u))
#endif
#ifndef sub_800861AC
#define sub_800861AC(handle, mode) ((void)sf_subway2_b3_call8(0x800861ACu, 2u, (uint32)(handle), (uint32)(mode), 0u, 0u, 0u, 0u, 0u, 0u))
#endif
#endif
/* Authored names: SUBWAY2 static flags and message word (no MAP counterpart). */
#ifdef SF_PS1_MATCHING
extern uint8 sf_subway2_byte_801478C8;
extern uint8 sf_subway2_byte_801478CC;
extern sint32 sf_subway2_word_80147884;
#else
#ifndef sf_subway2_byte_801478C8
#define sf_subway2_byte_801478C8 (*(volatile uint8 *)sf_draft_guest_ptr(0x801478C8u))
#endif
#ifndef sf_subway2_byte_801478CC
#define sf_subway2_byte_801478CC (*(volatile uint8 *)sf_draft_guest_ptr(0x801478CCu))
#endif
#ifndef sf_subway2_word_80147884
#define sf_subway2_word_80147884 (*(volatile sint32 *)sf_draft_guest_ptr(0x80147884u))
#endif
#endif

/* Call boundaries: prototype SIPHON.MAP WeaponAdd/InterfaceStartCountdown; sub_800453A4 has no MAP counterpart. */
#ifdef SF_PS1_MATCHING
extern void WeaponAdd(sint32 weapon, sint32 count);
extern void sub_800453A4(sint32 weapon);
extern void InterfaceStartCountdown(sint32 seconds, sint32 mode, uint32 callback);
#else
uint32 sf_draft_call(uint32 target, uint32 argc, const uint32 *args);
static __inline uint32 sf_subway2_b4_call8(uint32 target, uint32 argc, uint32 a, uint32 b, uint32 c, uint32 d, uint32 e, uint32 f, uint32 g, uint32 h)
{
    uint32 words[8];
    words[0] = a;
    words[1] = b;
    words[2] = c;
    words[3] = d;
    words[4] = e;
    words[5] = f;
    words[6] = g;
    words[7] = h;
    return sf_draft_call(target, argc, words);
}
#ifndef WeaponAdd
#define WeaponAdd(weapon, count) ((void)sf_subway2_b4_call8(0x8004532Cu, 2u, (uint32)(weapon), (uint32)(count), 0u, 0u, 0u, 0u, 0u, 0u))
#endif
#ifndef sub_800453A4
#define sub_800453A4(weapon) ((void)sf_subway2_b4_call8(0x800453A4u, 1u, (uint32)(weapon), 0u, 0u, 0u, 0u, 0u, 0u, 0u))
#endif
#ifndef InterfaceStartCountdown
#define InterfaceStartCountdown(seconds, mode, callback) ((void)sf_subway2_b4_call8(0x800401A0u, 3u, (uint32)(seconds), (uint32)(mode), (uint32)(callback), 0u, 0u, 0u, 0u, 0u))
#endif
#endif
/* Authored names: SUBWAY2 bomb object id, message word and countdown flag (no MAP counterpart). */
#ifdef SF_PS1_MATCHING
extern sint16 sf_subway2_half_801478B8;
extern sint32 sf_subway2_word_80147874;
extern uint8 sf_subway2_byte_801478C0;
#else
#ifndef sf_subway2_half_801478B8
#define sf_subway2_half_801478B8 (*(volatile sint16 *)sf_draft_guest_ptr(0x801478B8u))
#endif
#ifndef sf_subway2_word_80147874
#define sf_subway2_word_80147874 (*(volatile sint32 *)sf_draft_guest_ptr(0x80147874u))
#endif
#ifndef sf_subway2_byte_801478C0
#define sf_subway2_byte_801478C0 (*(volatile uint8 *)sf_draft_guest_ptr(0x801478C0u))
#endif
#endif
/* gObjectives: prototype SIPHON.MAP name. */
#ifdef SF_PS1_MATCHING
extern uint8 *gObjectives;
#else
#ifndef gObjectives
#define gObjectives ((uint8 *)sf_draft_guest_ptr(*(volatile uint32 *)sf_draft_guest_ptr(0x8011699Cu)))
#endif
#endif
/* Authored name: SUBWAY2 countdown-expiry routine at 0x80146930 (not yet matched; no MAP counterpart). */
#ifdef SF_PS1_MATCHING
extern void sf_subway2_func_80146930(void);
#define SF_SUBWAY2_FUNC_80146930 ((uint32)(uintptr_t)sf_subway2_func_80146930)
#else
#define SF_SUBWAY2_FUNC_80146930 0x80146930u
#endif

/* The five-argument MAIN call at 0x80066B08 is NPCCopKilledWashington.
 * Its local binding keeps the narrower link value supplied here. */
#ifdef SF_PS1_MATCHING
extern void sub_80066B08(sint16 index, sint16 other, sint16 link, sint32 d, sint32 e);
extern void ObjectBombDeath(sint32 a, sint32 b, sint32 c);
extern void sf_subway2_func_80146930(void);
#else
uint32 sf_draft_call(uint32 target, uint32 argc, const uint32 *args);
static __inline uint32 sf_subway2_b5_call8(uint32 target, uint32 argc, uint32 a, uint32 b, uint32 c, uint32 d, uint32 e, uint32 f, uint32 g, uint32 h)
{
    uint32 words[8];
    words[0] = a;
    words[1] = b;
    words[2] = c;
    words[3] = d;
    words[4] = e;
    words[5] = f;
    words[6] = g;
    words[7] = h;
    return sf_draft_call(target, argc, words);
}
#ifndef sub_80066B08
#define sub_80066B08(index, other, link, d, e) ((void)sf_subway2_b5_call8(0x80066B08u, 5u, (uint32)(index), (uint32)(other), (uint32)(link), (uint32)(d), (uint32)(e), 0u, 0u, 0u))
#endif
#ifndef ObjectBombDeath
#define ObjectBombDeath(a, b, c) ((void)sf_subway2_b5_call8(0x80091B9Cu, 3u, (uint32)(a), (uint32)(b), (uint32)(c), 0u, 0u, 0u, 0u, 0u))
#endif
#ifndef sf_subway2_func_80146930
#define sf_subway2_func_80146930() ((void)sf_subway2_b5_call8(0x80146930u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u))
#endif
#endif
/* Authored name: level byte 0x80116960 (no MAP counterpart). */
#ifdef SF_PS1_MATCHING
extern uint8 sf_subway2_byte_80116960;
#else
#ifndef sf_subway2_byte_80116960
#define sf_subway2_byte_80116960 (*(volatile uint8 *)sf_draft_guest_ptr(0x80116960u))
#endif
#endif

#ifndef SF_PROTOTYPE_19981111
SF_API sint32 Subway2GetWord(void);
SF_API sint32 sf_Subway2GetWord(void);
SF_API void Subway2CompleteObjective(void);
SF_API void sf_Subway2CompleteObjective(void);
SF_API void Subway2StopChannels(void);
SF_API void sf_Subway2StopChannels(void);
SF_API void Subway2StartGenerators(void);
SF_API void sf_Subway2StartGenerators(void);
SF_API void Subway2BombDamaged(sint16 entity, sint16 id);
SF_API void sf_Subway2BombDamaged(sint16 entity, sint16 id);
SF_API sint32 Subway2SelectMessage(sint16 id, sint16 code);
SF_API sint32 sf_Subway2SelectMessage(sint16 id, sint16 code);
SF_API sint32 Subway2BombDisarm(sint16 index);
SF_API sint32 sf_Subway2BombDisarm(sint16 index);
SF_API void Subway2BombPickup(sint16 index);
SF_API void sf_Subway2BombPickup(sint16 index);
SF_API void Subway2ObjectHit(sint16 index, sint16 other);
SF_API void sf_Subway2ObjectHit(sint16 index, sint16 other);
#endif
#endif
