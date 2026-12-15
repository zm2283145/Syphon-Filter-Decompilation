#ifndef SF_OVERLAY_MUSEUM2_H
#define SF_OVERLAY_MUSEUM2_H
#include "sf/recovered.h"
#include "sf/upstream_reuse_context.h"

/* gLockCodeRequiredMsg: prototype SIPHON.MAP name; sf_museum2_* are authored names. */
#ifdef SF_PS1_MATCHING
extern sint32 gLockCodeRequiredMsg;
extern sint16 sf_museum2_half_80116AAE;
extern uint8 sf_museum2_anim_frames_80147B28[];
extern uint8 sf_museum2_anim_frames_80147B2C[];
extern uint8 sf_museum2_anim_frames_80147B30[];
extern uint8 sf_museum2_anim_frames_80147B38[];
extern uint8 sf_museum2_anim_info_80147B60[];
extern uint8 sf_museum2_anim_info_80147B84[];
extern uint8 sf_museum2_anim_info_80147BA8[];
extern uint8 sf_museum2_anim_info_80147BF0[];
#else
#ifndef gLockCodeRequiredMsg
#define gLockCodeRequiredMsg (*(volatile sint32 *)sf_draft_guest_ptr(0x80116304u))
#endif
#ifndef sf_museum2_half_80116AAE
#define sf_museum2_half_80116AAE (*(volatile sint16 *)sf_draft_guest_ptr(0x80116AAEu))
#endif
#ifndef sf_museum2_anim_frames_80147B28
#define sf_museum2_anim_frames_80147B28 ((uint8 *)sf_draft_guest_ptr(0x80147B28u))
#endif
#ifndef sf_museum2_anim_frames_80147B2C
#define sf_museum2_anim_frames_80147B2C ((uint8 *)sf_draft_guest_ptr(0x80147B2Cu))
#endif
#ifndef sf_museum2_anim_frames_80147B30
#define sf_museum2_anim_frames_80147B30 ((uint8 *)sf_draft_guest_ptr(0x80147B30u))
#endif
#ifndef sf_museum2_anim_frames_80147B38
#define sf_museum2_anim_frames_80147B38 ((uint8 *)sf_draft_guest_ptr(0x80147B38u))
#endif
#ifndef sf_museum2_anim_info_80147B60
#define sf_museum2_anim_info_80147B60 ((uint8 *)sf_draft_guest_ptr(0x80147B60u))
#endif
#ifndef sf_museum2_anim_info_80147B84
#define sf_museum2_anim_info_80147B84 ((uint8 *)sf_draft_guest_ptr(0x80147B84u))
#endif
#ifndef sf_museum2_anim_info_80147BA8
#define sf_museum2_anim_info_80147BA8 ((uint8 *)sf_draft_guest_ptr(0x80147BA8u))
#endif
#ifndef sf_museum2_anim_info_80147BF0
#define sf_museum2_anim_info_80147BF0 ((uint8 *)sf_draft_guest_ptr(0x80147BF0u))
#endif
#endif
/* gObjectives: prototype SIPHON.MAP name (MAIN pointer word). */
#ifdef SF_PS1_MATCHING
extern uint8 *gObjectives;
#else
#ifndef gObjectives
#define gObjectives ((uint8 *)sf_draft_guest_ptr(*(volatile uint32 *)sf_draft_guest_ptr(0x8011699Cu)))
#endif
#endif
/* Authored names: MUSEUM2-read MAIN views. */
#ifdef SF_PS1_MATCHING
extern sint16 sf_museum2_half_80116B00;
extern uint8 sf_museum2_byte_80116B24;
#else
#ifndef sf_museum2_half_80116B00
#define sf_museum2_half_80116B00 (*(volatile sint16 *)sf_draft_guest_ptr(0x80116B00u))
#endif
#ifndef sf_museum2_byte_80116B24
#define sf_museum2_byte_80116B24 (*(volatile uint8 *)sf_draft_guest_ptr(0x80116B24u))
#endif
#endif
/* Authored names: MUSEUM2 alarm state. */
#ifdef SF_PS1_MATCHING
extern uint8 sf_museum2_alarm_started;
extern sint32 sf_museum2_word_80116B0C;
#else
#ifndef sf_museum2_alarm_started
#define sf_museum2_alarm_started (*(volatile uint8 *)sf_draft_guest_ptr(0x80147D2Cu))
#endif
#ifndef sf_museum2_word_80116B0C
#define sf_museum2_word_80116B0C (*(volatile sint32 *)sf_draft_guest_ptr(0x80116B0Cu))
#endif
#endif
/* gObjPlayer: prototype SIPHON.MAP name. */
#ifdef SF_PS1_MATCHING
extern uint8 *gObjPlayer;
#else
#ifndef gObjPlayer
#define gObjPlayer ((uint8 *)sf_draft_guest_ptr(*(volatile uint32 *)sf_draft_guest_ptr(0x80116B9Cu)))
#endif
#endif
/* Authored name: MUSEUM2 camera name data. */
#ifdef SF_PS1_MATCHING
extern uint8 sf_museum2_name_80146834[];
#else
#ifndef sf_museum2_name_80146834
#define sf_museum2_name_80146834 ((uint8 *)sf_draft_guest_ptr(0x80146834u))
#endif
#endif
/* Authored names: MUSEUM2 movie data. */
#ifdef SF_PS1_MATCHING
extern uint8 sf_museum2_movie_8014682C[];
extern uint8 sf_museum2_data_80147C4C[];
#else
#ifndef sf_museum2_movie_8014682C
#define sf_museum2_movie_8014682C ((uint8 *)sf_draft_guest_ptr(0x8014682Cu))
#endif
#ifndef sf_museum2_data_80147C4C
#define sf_museum2_data_80147C4C ((uint8 *)sf_draft_guest_ptr(0x80147C4Cu))
#endif
#endif

/* Call boundaries: MAIN inventory names. */
#ifdef SF_PS1_MATCHING
extern sint32 sub_8006BC98(sint32 a1, uint32 a2, sint32 a3, uint32 a4);
extern sint32 sub_8006BE10(sint32 a1, sint32 a2);
extern uint8 * EGSDisplayInitTextureAnimation(void *frames, void *info, sint32 count, sint32 delay, sint32 mode);
#else
uint32 sf_draft_call(uint32 target, uint32 argc, const uint32 *args);
static __inline uint32 sf_museum2_call8(uint32 target, uint32 argc, uint32 a, uint32 b, uint32 c, uint32 d, uint32 e, uint32 f, uint32 g, uint32 h)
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
#define sub_8006BC98(a1, a2, a3, a4) ((sint32)sf_museum2_call8(0x8006BC98u, 4u, (uint32)(a1), (uint32)(a2), (uint32)(a3), (uint32)(a4), 0u, 0u, 0u, 0u))
#endif
#ifndef sub_8006BE10
#define sub_8006BE10(a1, a2) ((sint32)sf_museum2_call8(0x8006BE10u, 2u, (uint32)(a1), (uint32)(a2), 0u, 0u, 0u, 0u, 0u, 0u))
#endif
#ifndef EGSDisplayInitTextureAnimation
#define EGSDisplayInitTextureAnimation(frames, info, count, delay, mode) ((uint8 *)sf_draft_guest_ptr(sf_museum2_call8(0x800CC7C4u, 5u, (uint32)(uintptr_t)(frames), (uint32)(uintptr_t)(info), (uint32)(count), (uint32)(delay), (uint32)(mode), 0u, 0u, 0u)))
#endif
#endif

/* Call boundaries: MAIN inventory names; Museum2Routine_* authored. */
#ifdef SF_PS1_MATCHING
extern void sub_8006C7CC(void);
extern void sub_8006C620(sint32 object, sint32 a, sint32 b);
#else
uint32 sf_draft_call(uint32 target, uint32 argc, const uint32 *args);
static __inline uint32 sf_museum2_b2_call8(uint32 target, uint32 argc, uint32 a, uint32 b, uint32 c, uint32 d, uint32 e, uint32 f, uint32 g, uint32 h)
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
#ifndef sub_8006C7CC
#define sub_8006C7CC() ((void)sf_museum2_b2_call8(0x8006C7CCu, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u))
#endif
#ifndef sub_8006C620
#define sub_8006C620(object, a, b) ((void)sf_museum2_b2_call8(0x8006C620u, 3u, (uint32)(object), (uint32)(a), (uint32)(b), 0u, 0u, 0u, 0u, 0u))
#endif
#endif

/* Call boundaries: MAIN inventory / prototype SIPHON.MAP names. */
#ifdef SF_PS1_MATCHING
extern void sub_80059FCC(uint8 *npc, sint32 a, sint32 b, sint32 c);
extern void sub_80056F0C(sint16 id);
extern void SysExeTickQueueTimer(void *callback, sint32 a, sint32 b);
#else
uint32 sf_draft_call(uint32 target, uint32 argc, const uint32 *args);
static __inline uint32 sf_museum2_b3_call8(uint32 target, uint32 argc, uint32 a, uint32 b, uint32 c, uint32 d, uint32 e, uint32 f, uint32 g, uint32 h)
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
#ifndef sub_80059FCC
#define sub_80059FCC(npc, a, b, c) ((void)sf_museum2_b3_call8(0x80059FCCu, 4u, (uint32)(uintptr_t)(npc), (uint32)(a), (uint32)(b), (uint32)(c), 0u, 0u, 0u, 0u))
#endif
#ifndef sub_80056F0C
#define sub_80056F0C(id) ((void)sf_museum2_b3_call8(0x80056F0Cu, 1u, (uint32)(id), 0u, 0u, 0u, 0u, 0u, 0u, 0u))
#endif
#ifndef SysExeTickQueueTimer
#define SysExeTickQueueTimer(callback, a, b) ((void)sf_museum2_b3_call8(0x80016834u, 3u, (uint32)(uintptr_t)(callback), (uint32)(a), (uint32)(b), 0u, 0u, 0u, 0u, 0u))
#endif
#endif

/* Call boundaries: MAIN inventory names; Museum2Routine_* authored. */
#ifdef SF_PS1_MATCHING
extern void LevelReportMissionFailed(void);
extern void sub_80061328(sint16 id);
extern void CASRequestAction(sint16 id, sint32 action);
extern void LevelObjectiveComplete(sint32 objective);
extern void sub_8003320C(uint8 *object, sint32 mode);
extern void sub_80056994(sint16 id);
#else
uint32 sf_draft_call(uint32 target, uint32 argc, const uint32 *args);
static __inline uint32 sf_museum2_b4_call8(uint32 target, uint32 argc, uint32 a, uint32 b, uint32 c, uint32 d, uint32 e, uint32 f, uint32 g, uint32 h)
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
#ifndef LevelReportMissionFailed
#define LevelReportMissionFailed() ((void)sf_museum2_b4_call8(0x80017BB0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u))
#endif
#ifndef sub_80061328
#define sub_80061328(id) ((void)sf_museum2_b4_call8(0x80061328u, 1u, (uint32)(id), 0u, 0u, 0u, 0u, 0u, 0u, 0u))
#endif
#ifndef CASRequestAction
#define CASRequestAction(id, action) ((void)sf_museum2_b4_call8(0x80028F3Cu, 2u, (uint32)(id), (uint32)(action), 0u, 0u, 0u, 0u, 0u, 0u))
#endif
#ifndef LevelObjectiveComplete
#define LevelObjectiveComplete(objective) ((void)sf_museum2_b4_call8(0x80017C24u, 1u, (uint32)(objective), 0u, 0u, 0u, 0u, 0u, 0u, 0u))
#endif
#ifndef sub_8003320C
#define sub_8003320C(object, mode) ((void)sf_museum2_b4_call8(0x8003320Cu, 2u, (uint32)(uintptr_t)(object), (uint32)(mode), 0u, 0u, 0u, 0u, 0u, 0u))
#endif
#ifndef sub_80056994
#define sub_80056994(id) ((void)sf_museum2_b4_call8(0x80056994u, 1u, (uint32)(id), 0u, 0u, 0u, 0u, 0u, 0u, 0u))
#endif
#endif

/* Call boundaries: MAIN inventory names. */
#ifdef SF_PS1_MATCHING
extern sint32 sub_80082044(void *name);
extern void sub_8002CFAC(sint16 a, sint32 b);
#else
uint32 sf_draft_call(uint32 target, uint32 argc, const uint32 *args);
static __inline uint32 sf_museum2_b5_call8(uint32 target, uint32 argc, uint32 a, uint32 b, uint32 c, uint32 d, uint32 e, uint32 f, uint32 g, uint32 h)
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
#ifndef sub_80082044
#define sub_80082044(name) ((sint32)sf_museum2_b5_call8(0x80082044u, 1u, (uint32)(uintptr_t)(name), 0u, 0u, 0u, 0u, 0u, 0u, 0u))
#endif
#ifndef sub_8002CFAC
#define sub_8002CFAC(a, b) ((void)sf_museum2_b5_call8(0x8002CFACu, 2u, (uint32)(a), (uint32)(b), 0u, 0u, 0u, 0u, 0u, 0u))
#endif
#endif

/* Call boundaries: prototype SIPHON.MAP ObjectDoMovieEx; others unnamed MAIN routines. */
#ifdef SF_PS1_MATCHING
extern void ObjectDoMovieEx(void *movie, sint32 mode, sint32 a, sint32 b);
extern void sub_800CD818(sint32 a);
extern void sub_8006C2E4(void *a);
#else
uint32 sf_draft_call(uint32 target, uint32 argc, const uint32 *args);
static __inline uint32 sf_museum2_b6_call8(uint32 target, uint32 argc, uint32 a, uint32 b, uint32 c, uint32 d, uint32 e, uint32 f, uint32 g, uint32 h)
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
#ifndef ObjectDoMovieEx
#define ObjectDoMovieEx(movie, mode, a, b) ((void)sf_museum2_b6_call8(0x8002A2A0u, 4u, (uint32)(uintptr_t)(movie), (uint32)(mode), (uint32)(a), (uint32)(b), 0u, 0u, 0u, 0u))
#endif
#ifndef sub_800CD818
#define sub_800CD818(a) ((void)sf_museum2_b6_call8(0x800CD818u, 1u, (uint32)(a), 0u, 0u, 0u, 0u, 0u, 0u, 0u))
#endif
#ifndef sub_8006C2E4
#define sub_8006C2E4(a) ((void)sf_museum2_b6_call8(0x8006C2E4u, 1u, (uint32)(uintptr_t)(a), 0u, 0u, 0u, 0u, 0u, 0u, 0u))
#endif
#endif

/* Authored names: MUSEUM2 objective-update views. */
#ifdef SF_PS1_MATCHING
extern sint32 sf_museum2_word_80116B2C;
extern sint32 sf_museum2_word_80116B20;
extern sint32 sf_museum2_word_801162E0;
extern sint32 sf_museum2_word_80115FB8;
#else
#ifndef sf_museum2_word_80116B2C
#define sf_museum2_word_80116B2C (*(volatile sint32 *)sf_draft_guest_ptr(0x80116B2Cu))
#endif
#ifndef sf_museum2_word_80116B20
#define sf_museum2_word_80116B20 (*(volatile sint32 *)sf_draft_guest_ptr(0x80116B20u))
#endif
#ifndef sf_museum2_word_801162E0
#define sf_museum2_word_801162E0 (*(volatile sint32 *)sf_draft_guest_ptr(0x801162E0u))
#endif
#ifndef sf_museum2_word_80115FB8
#define sf_museum2_word_80115FB8 (*(volatile sint32 *)sf_draft_guest_ptr(0x80115FB8u))
#endif
#endif
#define SF_MUSEUM2_GUARD_HP() (*(sint16 *)(*(uint8 **)(*(uint8 **)((uint8 *)SF_LEVEL_INVISIBLE_OBJECT(sf_museum2_half_80116AAE) + 0x34) + 0x18) + 8))

/* Call boundaries: MAIN inventory names; sf_museum2_strlen authored for the BIOS A0 strlen stub. */
#ifdef SF_PS1_MATCHING
extern void sub_80017530(sint32 text, sint32 size);
extern sint32 sf_museum2_strlen(sint32 text);
extern void sub_80092808(void);
#else
uint32 sf_draft_call(uint32 target, uint32 argc, const uint32 *args);
static __inline uint32 sf_museum2_b7_call8(uint32 target, uint32 argc, uint32 a, uint32 b, uint32 c, uint32 d, uint32 e, uint32 f, uint32 g, uint32 h)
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
#ifndef sub_80017530
#define sub_80017530(text, size) ((void)sf_museum2_b7_call8(0x80017530u, 2u, (uint32)(text), (uint32)(size), 0u, 0u, 0u, 0u, 0u, 0u))
#endif
#ifndef sf_museum2_strlen
#define sf_museum2_strlen(text) ((sint32)sf_museum2_b7_call8(0x800EC8A4u, 1u, (uint32)(text), 0u, 0u, 0u, 0u, 0u, 0u, 0u))
#endif
#ifndef sub_80092808
#define sub_80092808() ((void)sf_museum2_b7_call8(0x80092808u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u))
#endif
#endif

/* Call boundary: sub_80017970 has no prototype MAP counterpart. */
#ifdef SF_PS1_MATCHING
extern void sub_80017970(sint32 a, sint32 b, sint32 c);
#else
uint32 sf_draft_call(uint32 target, uint32 argc, const uint32 *args);
static __inline uint32 sf_museum2_b8_call8(uint32 target, uint32 argc, uint32 a, uint32 b, uint32 c, uint32 d, uint32 e, uint32 f, uint32 g, uint32 h)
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
#ifndef sub_80017970
#define sub_80017970(a, b, c) ((void)sf_museum2_b8_call8(0x80017970u, 3u, (uint32)(a), (uint32)(b), (uint32)(c), 0u, 0u, 0u, 0u, 0u))
#endif
#endif

#ifndef SF_PROTOTYPE_19981111
SF_API sint32 Museum2LockedMessage(void);
SF_API sint32 sf_Museum2LockedMessage(void);
SF_API void Museum2StopChannel(void);
SF_API void sf_Museum2StopChannel(void);
SF_API void Museum2StartGenerator(void);
SF_API void sf_Museum2StartGenerator(void);
SF_API void Museum2ClearObjectiveFlag(sint16 id);
SF_API void sf_Museum2ClearObjectiveFlag(sint16 id);
SF_API void Museum2InitTextureAnimation5(void);
SF_API void sf_Museum2InitTextureAnimation5(void);
SF_API void Museum2InitTextureAnimation1(void);
SF_API void sf_Museum2InitTextureAnimation1(void);
SF_API void Museum2InitTextureAnimation3(void);
SF_API void sf_Museum2InitTextureAnimation3(void);
SF_API void Museum2InitTextureAnimation2(void);
SF_API void sf_Museum2InitTextureAnimation2(void);
SF_API void Museum2StartAlarm(sint32 mode);
SF_API void sf_Museum2StartAlarm(sint32 mode);
SF_API sint32 Museum2ObjectiveCheck(void);
SF_API sint32 sf_Museum2ObjectiveCheck(void);
SF_API void Museum2GuardHit(sint16 id);
SF_API void sf_Museum2GuardHit(sint16 id);
SF_API void Museum2DisarmGuard(void);
SF_API void sf_Museum2DisarmGuard(void);
SF_API void Museum2GuardDefeated(void);
SF_API void sf_Museum2GuardDefeated(void);
SF_API void Museum2CameraCut(sint16 index);
SF_API void sf_Museum2CameraCut(sint16 index);
SF_API void Museum2ObjectMovie(sint16 index);
SF_API void sf_Museum2ObjectMovie(sint16 index);
SF_API void Museum2TriggerOnId(sint16 id);
SF_API void sf_Museum2TriggerOnId(sint16 id);
SF_API sint32 Museum2ObjectiveOpen(void);
SF_API sint32 sf_Museum2ObjectiveOpen(void);
SF_API sint32 Museum2ObjectiveOpenForId(sint16 id);
SF_API sint32 sf_Museum2ObjectiveOpenForId(sint16 id);
SF_API void Museum2SoundObject(sint32 object);
SF_API void sf_Museum2SoundObject(sint32 object);
SF_API void Museum2UpdateObjective(void);
SF_API void sf_Museum2UpdateObjective(void);
SF_API void Museum2GuardEvent(sint16 id, sint32 flags);
SF_API void sf_Museum2GuardEvent(sint16 id, sint32 flags);
SF_API void Museum2GuardKilled(sint16 index);
SF_API void sf_Museum2GuardKilled(sint16 index);
#endif
#endif
