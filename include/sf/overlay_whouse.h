#ifndef SF_OVERLAY_WHOUSE_H
#define SF_OVERLAY_WHOUSE_H
#include "sf/recovered.h"
#include "sf/upstream_reuse_context.h"

/* gElectricFenceFlag: prototype SIPHON.MAP name. sf_whouse_* are authored names. */
#ifdef SF_PS1_MATCHING
extern uint8 gElectricFenceFlag;
extern uint8 sf_whouse_data_80146634[];
#else
#define gElectricFenceFlag (*(volatile uint8 *)sf_draft_guest_ptr(0x80116A3Cu))
#define sf_whouse_data_80146634 ((uint8 *)sf_draft_guest_ptr(0x80146634u))
#endif

/* gPowerSwitchMsg: prototype SIPHON.MAP name; sf_whouse_word_80148514 authored. */
#ifdef SF_PS1_MATCHING
extern sint32 gPowerSwitchMsg;
extern sint32 sf_whouse_word_80148514;
#else
#define gPowerSwitchMsg (*(volatile sint32 *)sf_draft_guest_ptr(0x8011630Cu))
#define sf_whouse_word_80148514 (*(volatile sint32 *)sf_draft_guest_ptr(0x80148514u))
#endif

/* Call boundaries: MAIN inventory names. */
#ifdef SF_PS1_MATCHING
extern sint32 sub_8006BC98(sint32 a1, uint32 a2, sint32 a3, uint32 a4);
extern uint32 SysSoundQueueExciteSong(uint32 first, uint32 second);
extern sint32 sub_8006BE10(sint32 a1, sint32 a2);
#else
uint32 sf_draft_call(uint32 target, uint32 argc, const uint32 *args);
static __inline uint32 sf_whouse_call4(uint32 target, uint32 argc, uint32 a, uint32 b, uint32 c, uint32 d)
{
    uint32 words[4];
    words[0] = a;
    words[1] = b;
    words[2] = c;
    words[3] = d;
    return sf_draft_call(target, argc, words);
}
#ifndef sub_8006BC98
#define sub_8006BC98(a1, a2, a3, a4) ((sint32)sf_whouse_call4(0x8006BC98u, 4u, (uint32)(a1), (uint32)(a2), (uint32)(a3), (uint32)(a4)))
#endif
#ifndef SysSoundQueueExciteSong
#define SysSoundQueueExciteSong(first, second) ((uint32)sf_whouse_call4(0x8006D6E0u, 2u, (uint32)(first), (uint32)(second), 0u, 0u))
#endif
#ifndef sub_8006BE10
#define sub_8006BE10(a1, a2) ((sint32)sf_whouse_call4(0x8006BE10u, 2u, (uint32)(a1), (uint32)(a2), 0u, 0u))
#endif
#endif

/* Authored names: WHOUSE objective-count views. */
#ifdef SF_PS1_MATCHING
extern uint8 sf_whouse_data_80148578[];
extern sint32 sf_whouse_word_8014850C;
extern sint32 sf_whouse_word_80116318;
extern sint16 sf_whouse_half_80148610;
extern sint16 sf_whouse_half_8014860C;
#else
#ifndef sf_whouse_data_80148578
#define sf_whouse_data_80148578 ((uint8 *)sf_draft_guest_ptr(0x80148578u))
#endif
#ifndef sf_whouse_word_8014850C
#define sf_whouse_word_8014850C (*(volatile sint32 *)sf_draft_guest_ptr(0x8014850Cu))
#endif
#ifndef sf_whouse_word_80116318
#define sf_whouse_word_80116318 (*(volatile sint32 *)sf_draft_guest_ptr(0x80116318u))
#endif
#ifndef sf_whouse_half_80148610
#define sf_whouse_half_80148610 (*(volatile sint16 *)sf_draft_guest_ptr(0x80148610u))
#endif
#ifndef sf_whouse_half_8014860C
#define sf_whouse_half_8014860C (*(volatile sint16 *)sf_draft_guest_ptr(0x8014860Cu))
#endif
#endif
/* Authored names: WHOUSE finish views. */
#ifdef SF_PS1_MATCHING
extern sint16 sf_whouse_half_80148608;
extern sint16 sf_whouse_half_80116946;
#else
#ifndef sf_whouse_half_80148608
#define sf_whouse_half_80148608 (*(volatile sint16 *)sf_draft_guest_ptr(0x80148608u))
#endif
#ifndef sf_whouse_half_80116946
#define sf_whouse_half_80116946 (*(volatile sint16 *)sf_draft_guest_ptr(0x80116946u))
#endif
#endif
/* Authored names: WHOUSE trigger views. */
#ifdef SF_PS1_MATCHING
extern sint16 sf_whouse_half_80116AAE;
extern uint8 sf_whouse_movie_80146E44[];
extern sint32 sf_whouse_word_80116AB0;
extern uint8 sf_whouse_alarm_started;
#else
#ifndef sf_whouse_half_80116AAE
#define sf_whouse_half_80116AAE (*(volatile sint16 *)sf_draft_guest_ptr(0x80116AAEu))
#endif
#ifndef sf_whouse_movie_80146E44
#define sf_whouse_movie_80146E44 ((uint8 *)sf_draft_guest_ptr(0x80146E44u))
#endif
#ifndef sf_whouse_word_80116AB0
#define sf_whouse_word_80116AB0 (*(volatile sint32 *)sf_draft_guest_ptr(0x80116AB0u))
#endif
#ifndef sf_whouse_alarm_started
#define sf_whouse_alarm_started (*(volatile uint8 *)sf_draft_guest_ptr(0x80148614u))
#endif
#endif
/* gObjectives: prototype SIPHON.MAP name; sf_whouse_byte_80116B24 authored. */
#ifdef SF_PS1_MATCHING
extern uint8 sf_whouse_byte_80116B24;
#else
#ifndef sf_whouse_byte_80116B24
#define sf_whouse_byte_80116B24 (*(volatile uint8 *)sf_draft_guest_ptr(0x80116B24u))
#endif
#endif
#ifdef SF_PS1_MATCHING
extern uint8 *gObjectives;
#else
#ifndef gObjectives
#define gObjectives ((uint8 *)sf_draft_guest_ptr(*(volatile uint32 *)sf_draft_guest_ptr(0x8011699Cu)))
#endif
#endif

/* Call boundary: MAIN inventory name. */
#ifdef SF_PS1_MATCHING
extern void sub_8006C620(sint32 object, sint32 a, sint32 b);
extern void LevelReportMissionFailed(void);
extern void ObjectDoMovieEx(void *movie, sint32 mode, sint32 a, sint32 b);
extern void StringObjectiveObjectsRemaining2(void *text, sint32 a, sint32 b, void *format, sint32 c, sint32 d);
#else
uint32 sf_draft_call(uint32 target, uint32 argc, const uint32 *args);
static __inline uint32 sf_whouse_b2_call8(uint32 target, uint32 argc, uint32 a, uint32 b, uint32 c, uint32 d, uint32 e, uint32 f, uint32 g, uint32 h)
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
#define sub_8006C620(object, a, b) ((void)sf_whouse_b2_call8(0x8006C620u, 3u, (uint32)(object), (uint32)(a), (uint32)(b), 0u, 0u, 0u, 0u, 0u))
#endif
#ifndef LevelReportMissionFailed
#define LevelReportMissionFailed() ((void)sf_whouse_b2_call8(0x80017BB0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u))
#endif
#ifndef ObjectDoMovieEx
#define ObjectDoMovieEx(movie, mode, a, b) ((void)sf_whouse_b2_call8(0x8002A2A0u, 4u, (uint32)(uintptr_t)(movie), (uint32)(mode), (uint32)(a), (uint32)(b), 0u, 0u, 0u, 0u))
#endif
#ifndef StringObjectiveObjectsRemaining2
#define StringObjectiveObjectsRemaining2(text, a, b, format, c, d) ((void)sf_whouse_b2_call8(0x8008BAB8u, 6u, (uint32)(uintptr_t)(text), (uint32)(a), (uint32)(b), (uint32)(uintptr_t)(format), (uint32)(c), (uint32)(d), 0u, 0u))
#endif
#endif

/* Call boundaries: MAIN inventory / prototype SIPHON.MAP names. */
#ifdef SF_PS1_MATCHING
extern void sub_8006C7CC(void);
extern void sub_80017970(sint32 a, sint32 b, sint32 c);
extern void sub_8002CFAC(sint16 a, sint16 b);
extern void CASRequestAction(sint32 id, sint32 action);
extern void LevelObjectiveComplete(sint32 objective);
#else
uint32 sf_draft_call(uint32 target, uint32 argc, const uint32 *args);
static __inline uint32 sf_whouse_b3_call8(uint32 target, uint32 argc, uint32 a, uint32 b, uint32 c, uint32 d, uint32 e, uint32 f, uint32 g, uint32 h)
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
#define sub_8006C7CC() ((void)sf_whouse_b3_call8(0x8006C7CCu, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u))
#endif
#ifndef sub_80017970
#define sub_80017970(a, b, c) ((void)sf_whouse_b3_call8(0x80017970u, 3u, (uint32)(a), (uint32)(b), (uint32)(c), 0u, 0u, 0u, 0u, 0u))
#endif
#ifndef sub_8002CFAC
#define sub_8002CFAC(a, b) ((void)sf_whouse_b3_call8(0x8002CFACu, 2u, (uint32)(a), (uint32)(b), 0u, 0u, 0u, 0u, 0u, 0u))
#endif
#ifndef CASRequestAction
#define CASRequestAction(id, action) ((void)sf_whouse_b3_call8(0x80028F3Cu, 2u, (uint32)(id), (uint32)(action), 0u, 0u, 0u, 0u, 0u, 0u))
#endif
#ifndef LevelObjectiveComplete
#define LevelObjectiveComplete(objective) ((void)sf_whouse_b3_call8(0x80017C24u, 1u, (uint32)(objective), 0u, 0u, 0u, 0u, 0u, 0u, 0u))
#endif
#endif

/* Call boundary: prototype SIPHON.MAP SysPostMessage. */
#ifdef SF_PS1_MATCHING
extern void SysPostMessage(sint32 a, sint32 b, sint32 c, sint32 d, sint32 e, sint32 f, sint32 g, sint32 h);
#else
uint32 sf_draft_call(uint32 target, uint32 argc, const uint32 *args);
static __inline uint32 sf_whouse_b4_call8(uint32 target, uint32 argc, uint32 a, uint32 b, uint32 c, uint32 d, uint32 e, uint32 f, uint32 g, uint32 h)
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
#ifndef SysPostMessage
#define SysPostMessage(a, b, c, d, e, f, g, h) ((void)sf_whouse_b4_call8(0x80015364u, 8u, (uint32)(a), (uint32)(b), (uint32)(c), (uint32)(d), (uint32)(e), (uint32)(f), (uint32)(g), (uint32)(h)))
#endif
#endif

/* Call boundaries: prototype SIPHON.MAP GameSysSetLetterBoxMode; sf_whouse_strlen is the libc strlen at 0x800EC8A4 (authored alias); others have no MAP counterpart. */
#ifdef SF_PS1_MATCHING
extern void sub_8008B9B4(sint32 text, sint32 count);
extern void sub_8006C9D4(sint32 a, sint32 b);
extern void GameSysSetLetterBoxMode(sint32 mode);
extern void sub_800354E8(void);
extern void sub_80017530(sint32 text, sint32 size);
extern sint32 sf_whouse_strlen(sint32 text);
extern void sub_80092808(void);
#else
uint32 sf_draft_call(uint32 target, uint32 argc, const uint32 *args);
static __inline uint32 sf_whouse_b5_call8(uint32 target, uint32 argc, uint32 a, uint32 b, uint32 c, uint32 d, uint32 e, uint32 f, uint32 g, uint32 h)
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
#ifndef sub_8008B9B4
#define sub_8008B9B4(text, count) ((void)sf_whouse_b5_call8(0x8008B9B4u, 2u, (uint32)(text), (uint32)(count), 0u, 0u, 0u, 0u, 0u, 0u))
#endif
#ifndef sub_8006C9D4
#define sub_8006C9D4(a, b) ((void)sf_whouse_b5_call8(0x8006C9D4u, 2u, (uint32)(a), (uint32)(b), 0u, 0u, 0u, 0u, 0u, 0u))
#endif
#ifndef GameSysSetLetterBoxMode
#define GameSysSetLetterBoxMode(mode) ((void)sf_whouse_b5_call8(0x80016F90u, 1u, (uint32)(mode), 0u, 0u, 0u, 0u, 0u, 0u, 0u))
#endif
#ifndef sub_800354E8
#define sub_800354E8() ((void)sf_whouse_b5_call8(0x800354E8u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u))
#endif
#ifndef sub_80017530
#define sub_80017530(text, size) ((void)sf_whouse_b5_call8(0x80017530u, 2u, (uint32)(text), (uint32)(size), 0u, 0u, 0u, 0u, 0u, 0u))
#endif
#ifndef sf_whouse_strlen
#define sf_whouse_strlen(text) ((sint32)sf_whouse_b5_call8(0x800EC8A4u, 1u, (uint32)(text), 0u, 0u, 0u, 0u, 0u, 0u, 0u))
#endif
#ifndef sub_80092808
#define sub_80092808() ((void)sf_whouse_b5_call8(0x80092808u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u))
#endif
#endif
/* Authored names: WHOUSE objective counters/text and level words (no MAP counterpart). */
#ifdef SF_PS1_MATCHING
extern sint32 sf_whouse_word_80148510;
extern sint32 sf_whouse_word_801162E0;
extern uint8 sf_whouse_byte_80116944;
extern sint16 sf_whouse_half_80130C88;
#else
#ifndef sf_whouse_word_80148510
#define sf_whouse_word_80148510 (*(volatile sint32 *)sf_draft_guest_ptr(0x80148510u))
#endif
#ifndef sf_whouse_word_801162E0
#define sf_whouse_word_801162E0 (*(volatile sint32 *)sf_draft_guest_ptr(0x801162E0u))
#endif
#ifndef sf_whouse_byte_80116944
#define sf_whouse_byte_80116944 (*(volatile uint8 *)sf_draft_guest_ptr(0x80116944u))
#endif
#ifndef sf_whouse_half_80130C88
#define sf_whouse_half_80130C88 (*(volatile sint16 *)sf_draft_guest_ptr(0x80130C88u))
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

#ifndef SF_PROTOTYPE_19981111
SF_API sint32 WhouseFenceMessageId(void);
SF_API sint32 sf_WhouseFenceMessageId(void);
SF_API uint8 *WhouseGetData(void);
SF_API uint8 *sf_WhouseGetData(void);
SF_API uint8 *WhouseSelectData(sint32 object, sint16 code);
SF_API uint8 *sf_WhouseSelectData(sint32 object, sint16 code);
SF_API void WhouseStartGenerators(void);
SF_API void sf_WhouseStartGenerators(void);
SF_API void WhouseStopChannels(void);
SF_API void sf_WhouseStopChannels(void);
SF_API sint32 WhouseSelectMessage(sint32 object, sint16 code);
SF_API sint32 sf_WhouseSelectMessage(sint32 object, sint16 code);
SF_API void WhouseShowObjectiveCount(void);
SF_API void sf_WhouseShowObjectiveCount(void);
SF_API sint32 WhouseObjectiveFlag4(void);
SF_API sint32 sf_WhouseObjectiveFlag4(void);
SF_API sint32 WhouseObjectiveFlags5(void);
SF_API sint32 sf_WhouseObjectiveFlags5(void);
SF_API void WhouseMovieOnId(sint16 index);
SF_API void sf_WhouseMovieOnId(sint16 index);
SF_API void WhouseAlarmOnId(sint16 a, sint16 id);
SF_API void sf_WhouseAlarmOnId(sint16 a, sint16 id);
SF_API void WhouseAlarmTriggered(sint16 id);
SF_API void sf_WhouseAlarmTriggered(sint16 id);
SF_API void WhouseFinishObjective(void);
SF_API void sf_WhouseFinishObjective(void);
SF_API sint32 WhouseFenceShutdown(sint16 index);
SF_API sint32 sf_WhouseFenceShutdown(sint16 index);
SF_API void WhouseCrateDestroyed(sint16 index);
SF_API void sf_WhouseCrateDestroyed(sint16 index);
#endif
#endif
