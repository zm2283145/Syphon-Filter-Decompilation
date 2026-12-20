#ifndef SF_OVERLAY_PARK2_H
#define SF_OVERLAY_PARK2_H
#include "sf/recovered.h"
#include "sf/psx_inline.h"
#include "sf/upstream_reuse_context.h"

/* Authored names: PARK2-written main RAM words without a confirmed prototype MAP symbol. */
#ifdef SF_PS1_MATCHING
extern uint8 sf_park2_byte_8012ADB0;
extern sint32 sf_park2_word_8012ADBC;
extern sint32 sf_park2_word_8012ADC0;
#else
#define sf_park2_byte_8012ADB0 (*(volatile uint8 *)sf_draft_guest_ptr(0x8012ADB0u))
#define sf_park2_word_8012ADBC (*(volatile sint32 *)sf_draft_guest_ptr(0x8012ADBCu))
#define sf_park2_word_8012ADC0 (*(volatile sint32 *)sf_draft_guest_ptr(0x8012ADC0u))
#endif

/* Authored name: PARK2-read MAIN word. */
#ifdef SF_PS1_MATCHING
extern sint32 sf_park2_word_80116AB0;
#else
#define sf_park2_word_80116AB0 (*(volatile sint32 *)sf_draft_guest_ptr(0x80116AB0u))
#endif

/* Call boundary: prototype SIPHON.MAP name. */
#ifdef SF_PS1_MATCHING
extern sint32 ObjectBombDamagedCallback(sint16 entity);
#else
uint32 sf_draft_call(uint32 target, uint32 argc, const uint32 *args);
static __inline uint32 sf_park2_call4(uint32 target, uint32 argc, uint32 a, uint32 b, uint32 c, uint32 d)
{
    uint32 words[4];
    words[0] = a;
    words[1] = b;
    words[2] = c;
    words[3] = d;
    return sf_draft_call(target, argc, words);
}
#ifndef ObjectBombDamagedCallback
#define ObjectBombDamagedCallback(entity) ((sint32)sf_park2_call4(0x80091AECu, 1u, (uint32)(entity), 0u, 0u, 0u))
#endif
#endif

/* Authored name: PARK2-read MAIN flag byte. */
#ifdef SF_PS1_MATCHING
extern uint8 sf_park2_byte_80116B24;
#else
#ifndef sf_park2_byte_80116B24
#define sf_park2_byte_80116B24 (*(volatile uint8 *)sf_draft_guest_ptr(0x80116B24u))
#endif
#endif
/* gObjPlayer: prototype SIPHON.MAP name; sf_park2_boss authored (PARK2 boss object pointer). */
#ifdef SF_PS1_MATCHING
extern uint8 *gObjPlayer;
extern uint8 *sf_park2_boss;
#else
#ifndef gObjPlayer
#define gObjPlayer ((uint8 *)sf_draft_guest_ptr(*(volatile uint32 *)sf_draft_guest_ptr(0x80116B9Cu)))
#endif
#ifndef sf_park2_boss
#define sf_park2_boss ((uint8 *)sf_draft_guest_ptr(*(volatile uint32 *)sf_draft_guest_ptr(0x8014A3FCu)))
#endif
#endif
/* Authored names: PARK2 trigger views. */
#ifdef SF_PS1_MATCHING
extern uint8 sf_park2_byte_8014A404;
extern uint8 sf_park2_data_80148DB8[];
#else
#ifndef sf_park2_byte_8014A404
#define sf_park2_byte_8014A404 (*(volatile uint8 *)sf_draft_guest_ptr(0x8014A404u))
#endif
#ifndef sf_park2_data_80148DB8
#define sf_park2_data_80148DB8 ((uint8 *)sf_draft_guest_ptr(0x80148DB8u))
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
/* Authored names: CAS data passed by BossCASInit. */
#ifdef SF_PS1_MATCHING
extern uint8 sf_park2_cas_data_80149154[];
extern uint8 sf_park2_cas_data_80129A90[];
#else
#ifndef sf_park2_cas_data_80149154
#define sf_park2_cas_data_80149154 ((uint8 *)sf_draft_guest_ptr(0x80149154u))
#endif
#ifndef sf_park2_cas_data_80129A90
#define sf_park2_cas_data_80129A90 ((uint8 *)sf_draft_guest_ptr(0x80129A90u))
#endif
#endif

/* Call boundary: authored name for unnamed MAIN routine 0x80091B9C. */
#ifdef SF_PS1_MATCHING
extern void Park2Routine_80091B9C(sint32 a, sint32 b, sint32 c);
#else
uint32 sf_draft_call(uint32 target, uint32 argc, const uint32 *args);
static __inline uint32 sf_park2_b2_call8(uint32 target, uint32 argc, uint32 a, uint32 b, uint32 c, uint32 d, uint32 e, uint32 f, uint32 g, uint32 h)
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
#ifndef Park2Routine_80091B9C
#define Park2Routine_80091B9C(a, b, c) ((void)sf_park2_b2_call8(0x80091B9Cu, 3u, (uint32)(a), (uint32)(b), (uint32)(c), 0u, 0u, 0u, 0u, 0u))
#endif
#endif

/* Call boundaries: MAIN inventory names. */
#ifdef SF_PS1_MATCHING
extern sint32 rand(void);
extern sint32 sub_8006BC98(sint32 a1, uint32 a2, sint32 a3, uint32 a4);
#else
uint32 sf_draft_call(uint32 target, uint32 argc, const uint32 *args);
static __inline uint32 sf_park2_b4_call8(uint32 target, uint32 argc, uint32 a, uint32 b, uint32 c, uint32 d, uint32 e, uint32 f, uint32 g, uint32 h)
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
#ifndef rand
#define rand() ((sint32)sf_park2_b4_call8(0x800EC8F4u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u))
#endif
#ifndef sub_8006BC98
#define sub_8006BC98(a1, a2, a3, a4) ((sint32)sf_park2_b4_call8(0x8006BC98u, 4u, (uint32)(a1), (uint32)(a2), (uint32)(a3), (uint32)(a4), 0u, 0u, 0u, 0u))
#endif
#endif

/* Call boundaries: MAIN inventory names. */
#ifdef SF_PS1_MATCHING
extern void sub_8006C620(sint32 object, sint32 a, sint32 b);
extern void sub_8006C7CC(void);
extern void SoundPlayRandomXAFromTable(void *data, uint8 *boss);
extern void LevelObjectiveAdd(sint32 a, sint32 b);
extern void sub_80017698(sint32 a);
#else
uint32 sf_draft_call(uint32 target, uint32 argc, const uint32 *args);
static __inline uint32 sf_park2_b5_call8(uint32 target, uint32 argc, uint32 a, uint32 b, uint32 c, uint32 d, uint32 e, uint32 f, uint32 g, uint32 h)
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
#ifndef sub_8006C620
#define sub_8006C620(object, a, b) ((void)sf_park2_b5_call8(0x8006C620u, 3u, (uint32)(object), (uint32)(a), (uint32)(b), 0u, 0u, 0u, 0u, 0u))
#endif
#ifndef sub_8006C7CC
#define sub_8006C7CC() ((void)sf_park2_b5_call8(0x8006C7CCu, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u))
#endif
#ifndef SoundPlayRandomXAFromTable
#define SoundPlayRandomXAFromTable(data, boss) ((void)sf_park2_b5_call8(0x8006CB74u, 2u, (uint32)(uintptr_t)(data), (uint32)(uintptr_t)(boss), 0u, 0u, 0u, 0u, 0u, 0u))
#endif
#ifndef LevelObjectiveAdd
#define LevelObjectiveAdd(a, b) ((void)sf_park2_b5_call8(0x80017ED8u, 2u, (uint32)(a), (uint32)(b), 0u, 0u, 0u, 0u, 0u, 0u))
#endif
#ifndef sub_80017698
#define sub_80017698(a) ((void)sf_park2_b5_call8(0x80017698u, 1u, (uint32)(a), 0u, 0u, 0u, 0u, 0u, 0u, 0u))
#endif
#endif

/* Call boundaries: prototype SIPHON.MAP CASInit, MAIN inventory CASReset. */
#ifdef SF_PS1_MATCHING
extern void CASInit(sint16 id, void *a, void *b, sint32 count);
extern void CASReset(sint16 id);
#else
uint32 sf_draft_call(uint32 target, uint32 argc, const uint32 *args);
static __inline uint32 sf_park2_b3_call8(uint32 target, uint32 argc, uint32 a, uint32 b, uint32 c, uint32 d, uint32 e, uint32 f, uint32 g, uint32 h)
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
#ifndef CASInit
#define CASInit(id, a, b, count) ((void)sf_park2_b3_call8(0x800288BCu, 4u, (uint32)(id), (uint32)(uintptr_t)(a), (uint32)(uintptr_t)(b), (uint32)(count), 0u, 0u, 0u, 0u))
#endif
#ifndef CASReset
#define CASReset(id) ((void)sf_park2_b3_call8(0x80028A98u, 1u, (uint32)(id), 0u, 0u, 0u, 0u, 0u, 0u, 0u))
#endif
#endif

#ifndef SF_PROTOTYPE_19981111
SF_API void Park2InitState(void);
SF_API void sf_Park2InitState(void);
SF_API void Park2BombDamaged(sint16 entity, sint16 id);
SF_API void sf_Park2BombDamaged(sint16 entity, sint16 id);
SF_API void Park2MessageOnCode(sint32 object, sint16 code);
SF_API void sf_Park2MessageOnCode(sint32 object, sint16 code);
SF_API void BossCASInit(uint8 *object, sint32 mode);
SF_API void sf_BossCASInit(uint8 *object, sint32 mode);
SF_API sint32 Park2BossAttackTimer(void);
SF_API sint32 sf_Park2BossAttackTimer(void);
SF_API void Park2ObjectTrigger(sint16 id);
SF_API void sf_Park2ObjectTrigger(sint16 id);
#endif
#endif
