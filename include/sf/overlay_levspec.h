#ifndef SF_OVERLAY_LEVSPEC_H
#define SF_OVERLAY_LEVSPEC_H
#include "sf/recovered.h"
#include "sf/upstream_reuse_context.h"

/* Prototype SIPHON.MAP main-data message words. */
/* Authored names: LEVSPEC static data words have no prototype MAP symbol. */

#ifdef SF_PS1_MATCHING
extern sint32 gElectronicallyLockedMsg;
extern sint32 gLockCodeRequiredMsg;
extern sint32 sf_levspec_selected_word;
extern sint32 sf_levspec_default_word;
#else
#define gElectronicallyLockedMsg (*(volatile sint32 *)sf_draft_guest_ptr(0x80116300u))
#define gLockCodeRequiredMsg (*(volatile sint32 *)sf_draft_guest_ptr(0x80116304u))
#define sf_levspec_selected_word (*(volatile sint32 *)sf_draft_guest_ptr(0x801475FCu))
#define sf_levspec_default_word (*(volatile sint32 *)sf_draft_guest_ptr(0x80147600u))
#endif

/* Authored names: LEVSPEC objective/text views (sf_levspec_word_80116318 MAIN). */
#ifdef SF_PS1_MATCHING
extern sint32 sf_levspec_word_80147604;
extern sint32 sf_levspec_word_801475EC;
extern sint32 sf_levspec_word_801475F0;
extern sint32 sf_levspec_word_80116318;
extern sint32 sf_levspec_word_801476B0;
extern sint32 sf_levspec_word_801476B4;
extern sint32 sf_levspec_word_801476B8;
extern sint32 sf_levspec_word_801476BC;
extern uint8 sf_levspec_text_80147630[];
extern uint8 sf_levspec_text_80147670[];
extern uint8 sf_levspec_format_80146634[];
extern uint8 sf_levspec_byte_80116B24;
#else
#ifndef sf_levspec_word_80147604
#define sf_levspec_word_80147604 (*(volatile sint32 *)sf_draft_guest_ptr(0x80147604u))
#endif
#ifndef sf_levspec_word_801475EC
#define sf_levspec_word_801475EC (*(volatile sint32 *)sf_draft_guest_ptr(0x801475ECu))
#endif
#ifndef sf_levspec_word_801475F0
#define sf_levspec_word_801475F0 (*(volatile sint32 *)sf_draft_guest_ptr(0x801475F0u))
#endif
#ifndef sf_levspec_word_80116318
#define sf_levspec_word_80116318 (*(volatile sint32 *)sf_draft_guest_ptr(0x80116318u))
#endif
#ifndef sf_levspec_word_801476B0
#define sf_levspec_word_801476B0 (*(volatile sint32 *)sf_draft_guest_ptr(0x801476B0u))
#endif
#ifndef sf_levspec_word_801476B4
#define sf_levspec_word_801476B4 (*(volatile sint32 *)sf_draft_guest_ptr(0x801476B4u))
#endif
#ifndef sf_levspec_word_801476B8
#define sf_levspec_word_801476B8 (*(volatile sint32 *)sf_draft_guest_ptr(0x801476B8u))
#endif
#ifndef sf_levspec_word_801476BC
#define sf_levspec_word_801476BC (*(volatile sint32 *)sf_draft_guest_ptr(0x801476BCu))
#endif
#ifndef sf_levspec_text_80147630
#define sf_levspec_text_80147630 ((uint8 *)sf_draft_guest_ptr(0x80147630u))
#endif
#ifndef sf_levspec_text_80147670
#define sf_levspec_text_80147670 ((uint8 *)sf_draft_guest_ptr(0x80147670u))
#endif
#ifndef sf_levspec_format_80146634
#define sf_levspec_format_80146634 ((uint8 *)sf_draft_guest_ptr(0x80146634u))
#endif
#ifndef sf_levspec_byte_80116B24
#define sf_levspec_byte_80116B24 (*(volatile uint8 *)sf_draft_guest_ptr(0x80116B24u))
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

/* Call boundaries: MAIN inventory / prototype SIPHON.MAP names. */
#ifdef SF_PS1_MATCHING
extern uint32 TextStatusMessage(sint32 text, sint32 mode);
extern void ObjectRefMultiSYSPOSTMSG0(sint16 id, sint32 message, sint32 count);
extern void StringObjectiveObjectsRemaining2(void *text, sint32 a, sint32 b, void *format, sint32 c, sint32 d);
extern void LevelReportMissionFailed(void);
#else
uint32 sf_draft_call(uint32 target, uint32 argc, const uint32 *args);
static __inline uint32 sf_levspec_call8(uint32 target, uint32 argc, uint32 a, uint32 b, uint32 c, uint32 d, uint32 e, uint32 f, uint32 g, uint32 h)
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
#ifndef TextStatusMessage
#define TextStatusMessage(text, mode) ((uint32)sf_levspec_call8(0x80085D04u, 2u, (uint32)(text), (uint32)(mode), 0u, 0u, 0u, 0u, 0u, 0u))
#endif
#ifndef ObjectRefMultiSYSPOSTMSG0
#define ObjectRefMultiSYSPOSTMSG0(id, message, count) ((void)sf_levspec_call8(0x8002A890u, 3u, (uint32)(id), (uint32)(message), (uint32)(count), 0u, 0u, 0u, 0u, 0u))
#endif
#ifndef StringObjectiveObjectsRemaining2
#define StringObjectiveObjectsRemaining2(text, a, b, format, c, d) ((void)sf_levspec_call8(0x8008BAB8u, 6u, (uint32)(uintptr_t)(text), (uint32)(a), (uint32)(b), (uint32)(uintptr_t)(format), (uint32)(c), (uint32)(d), 0u, 0u))
#endif
#ifndef LevelReportMissionFailed
#define LevelReportMissionFailed() ((void)sf_levspec_call8(0x80017BB0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u))
#endif
#endif

/* Authored names: LEVSPEC objective update views. */
#ifdef SF_PS1_MATCHING
extern uint8 sf_levspec_movie_80146B58[];
extern sint32 sf_levspec_word_80116B2C;
extern sint32 sf_levspec_word_80116B20;
extern sint32 sf_levspec_word_801162E0;
#else
#ifndef sf_levspec_movie_80146B58
#define sf_levspec_movie_80146B58 ((uint8 *)sf_draft_guest_ptr(0x80146B58u))
#endif
#ifndef sf_levspec_word_80116B2C
#define sf_levspec_word_80116B2C (*(volatile sint32 *)sf_draft_guest_ptr(0x80116B2Cu))
#endif
#ifndef sf_levspec_word_80116B20
#define sf_levspec_word_80116B20 (*(volatile sint32 *)sf_draft_guest_ptr(0x80116B20u))
#endif
#ifndef sf_levspec_word_801162E0
#define sf_levspec_word_801162E0 (*(volatile sint32 *)sf_draft_guest_ptr(0x801162E0u))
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

/* Call boundaries: MAIN inventory / prototype SIPHON.MAP names; sf_levspec_strlen authored for the BIOS A0 strlen stub. */
#ifdef SF_PS1_MATCHING
extern void ObjectDoMovieEx(void *movie, sint32 mode, sint32 a, sint32 b);
extern void sub_80017530(sint32 text, sint32 size);
extern sint32 sf_levspec_strlen(sint32 text);
extern void sub_80092808(void);
extern void LevelObjectiveComplete(sint32 objective);
#else
uint32 sf_draft_call(uint32 target, uint32 argc, const uint32 *args);
static __inline uint32 sf_levspec_b2_call8(uint32 target, uint32 argc, uint32 a, uint32 b, uint32 c, uint32 d, uint32 e, uint32 f, uint32 g, uint32 h)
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
#define ObjectDoMovieEx(movie, mode, a, b) ((void)sf_levspec_b2_call8(0x8002A2A0u, 4u, (uint32)(uintptr_t)(movie), (uint32)(mode), (uint32)(a), (uint32)(b), 0u, 0u, 0u, 0u))
#endif
#ifndef sub_80017530
#define sub_80017530(text, size) ((void)sf_levspec_b2_call8(0x80017530u, 2u, (uint32)(text), (uint32)(size), 0u, 0u, 0u, 0u, 0u, 0u))
#endif
#ifndef sf_levspec_strlen
#define sf_levspec_strlen(text) ((sint32)sf_levspec_b2_call8(0x800EC8A4u, 1u, (uint32)(text), 0u, 0u, 0u, 0u, 0u, 0u, 0u))
#endif
#ifndef sub_80092808
#define sub_80092808() ((void)sf_levspec_b2_call8(0x80092808u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u))
#endif
#ifndef LevelObjectiveComplete
#define LevelObjectiveComplete(objective) ((void)sf_levspec_b2_call8(0x80017C24u, 1u, (uint32)(objective), 0u, 0u, 0u, 0u, 0u, 0u, 0u))
#endif
#endif

/* Authored name: LEVSPEC camera name data. */
#ifdef SF_PS1_MATCHING
extern uint8 sf_levspec_name_80146B60[];
#else
#ifndef sf_levspec_name_80146B60
#define sf_levspec_name_80146B60 ((uint8 *)sf_draft_guest_ptr(0x80146B60u))
#endif
#endif

/* Call boundaries: MAIN inventory names. */
#ifdef SF_PS1_MATCHING
extern sint32 sub_80082044(void *name);
extern void sub_8002CFAC(sint16 a, sint32 b);
extern void ObjectRemoveAndIgnoreBulletHoles(uint8 *object);
#else
uint32 sf_draft_call(uint32 target, uint32 argc, const uint32 *args);
static __inline uint32 sf_levspec_b3_call8(uint32 target, uint32 argc, uint32 a, uint32 b, uint32 c, uint32 d, uint32 e, uint32 f, uint32 g, uint32 h)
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
#define sub_80082044(name) ((sint32)sf_levspec_b3_call8(0x80082044u, 1u, (uint32)(uintptr_t)(name), 0u, 0u, 0u, 0u, 0u, 0u, 0u))
#endif
#ifndef sub_8002CFAC
#define sub_8002CFAC(a, b) ((void)sf_levspec_b3_call8(0x8002CFACu, 2u, (uint32)(a), (uint32)(b), 0u, 0u, 0u, 0u, 0u, 0u))
#endif
#ifndef ObjectRemoveAndIgnoreBulletHoles
#define ObjectRemoveAndIgnoreBulletHoles(object) ((void)sf_levspec_b3_call8(0x8002A404u, 1u, (uint32)(uintptr_t)(object), 0u, 0u, 0u, 0u, 0u, 0u, 0u))
#endif
#endif

/* Authored name: LEVSPEC objective text word. */
#ifdef SF_PS1_MATCHING
extern sint32 sf_levspec_word_801475F8;
#else
#ifndef sf_levspec_word_801475F8
#define sf_levspec_word_801475F8 (*(volatile sint32 *)sf_draft_guest_ptr(0x801475F8u))
#endif
#endif

/* Call boundaries: MAIN inventory names. */
#ifdef SF_PS1_MATCHING
extern sint32 sub_8006BC98(sint32 a1, uint32 a2, sint32 a3, uint32 a4);
extern void sub_8008B9B4(sint32 text, sint32 count);
extern void CASRequestAction(sint16 id, sint32 action);
#else
uint32 sf_draft_call(uint32 target, uint32 argc, const uint32 *args);
static __inline uint32 sf_levspec_b4_call8(uint32 target, uint32 argc, uint32 a, uint32 b, uint32 c, uint32 d, uint32 e, uint32 f, uint32 g, uint32 h)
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
#define sub_8006BC98(a1, a2, a3, a4) ((sint32)sf_levspec_b4_call8(0x8006BC98u, 4u, (uint32)(a1), (uint32)(a2), (uint32)(a3), (uint32)(a4), 0u, 0u, 0u, 0u))
#endif
#ifndef sub_8008B9B4
#define sub_8008B9B4(text, count) ((void)sf_levspec_b4_call8(0x8008B9B4u, 2u, (uint32)(text), (uint32)(count), 0u, 0u, 0u, 0u, 0u, 0u))
#endif
#ifndef CASRequestAction
#define CASRequestAction(id, action) ((void)sf_levspec_b4_call8(0x80028F3Cu, 2u, (uint32)(id), (uint32)(action), 0u, 0u, 0u, 0u, 0u, 0u))
#endif
#endif

/* Call boundaries: prototype SIPHON.MAP SysPostMessage; sub_8008C464/sub_80017970 have no MAP counterpart. */
#ifdef SF_PS1_MATCHING
extern void SysPostMessage(sint32 a, sint32 b, sint32 c, sint32 d, sint32 e, sint32 f, sint32 g, sint32 h);
extern void sub_8008C464(sint32 index);
extern void sub_80017970(sint32 a, sint32 b, sint32 c);
#else
uint32 sf_draft_call(uint32 target, uint32 argc, const uint32 *args);
static __inline uint32 sf_levspec_b5_call8(uint32 target, uint32 argc, uint32 a, uint32 b, uint32 c, uint32 d, uint32 e, uint32 f, uint32 g, uint32 h)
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
#define SysPostMessage(a, b, c, d, e, f, g, h) ((void)sf_levspec_b5_call8(0x80015364u, 8u, (uint32)(a), (uint32)(b), (uint32)(c), (uint32)(d), (uint32)(e), (uint32)(f), (uint32)(g), (uint32)(h)))
#endif
#ifndef sub_8008C464
#define sub_8008C464(index) ((void)sf_levspec_b5_call8(0x8008C464u, 1u, (uint32)(index), 0u, 0u, 0u, 0u, 0u, 0u, 0u))
#endif
#ifndef sub_80017970
#define sub_80017970(a, b, c) ((void)sf_levspec_b5_call8(0x80017970u, 3u, (uint32)(a), (uint32)(b), (uint32)(c), 0u, 0u, 0u, 0u, 0u))
#endif
#endif

/* Authored names: LEVSPEC objective text word and level word 0x80116AB0 (no MAP counterpart). */
#ifdef SF_PS1_MATCHING
extern sint32 sf_levspec_word_801475F4;
extern sint32 sf_levspec_word_80116AB0;
#else
#ifndef sf_levspec_word_801475F4
#define sf_levspec_word_801475F4 (*(volatile sint32 *)sf_draft_guest_ptr(0x801475F4u))
#endif
#ifndef sf_levspec_word_80116AB0
#define sf_levspec_word_80116AB0 (*(volatile sint32 *)sf_draft_guest_ptr(0x80116AB0u))
#endif
#endif

#ifndef SF_PROTOTYPE_19981111
SF_API sint32 LevspecLockedMessage(sint32 object, sint16 code);
SF_API sint32 LevspecSelectWord(sint32 object, sint16 code);
SF_API sint32 sf_LevspecLockedMessage(sint32 object, sint16 code);
SF_API sint32 sf_LevspecSelectWord(sint32 object, sint16 code);
SF_API sint32 LevspecStatusMessage(sint16 id);
SF_API sint32 sf_LevspecStatusMessage(sint16 id);
SF_API void LevspecObjectiveCount1(void);
SF_API void sf_LevspecObjectiveCount1(void);
SF_API void LevspecObjectiveCount2(void);
SF_API void sf_LevspecObjectiveCount2(void);
SF_API sint32 LevspecObjectivesDone(void);
SF_API sint32 sf_LevspecObjectivesDone(void);
SF_API void LevspecObjectMovie(sint16 index);
SF_API void sf_LevspecObjectMovie(sint16 index);
SF_API void LevspecUpdateObjective(void);
SF_API void sf_LevspecUpdateObjective(void);
SF_API void LevspecCameraCut(sint16 index);
SF_API void sf_LevspecCameraCut(sint16 index);
SF_API void LevspecObjectHit(sint16 index);
SF_API void sf_LevspecObjectHit(sint16 index);
SF_API void LevspecObjectKilled(sint16 index, sint16 killer);
SF_API void sf_LevspecObjectKilled(sint16 index, sint16 killer);
#endif
#endif
