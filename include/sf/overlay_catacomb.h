#ifndef SF_OVERLAY_CATACOMB_H
#define SF_OVERLAY_CATACOMB_H
#include "sf/recovered.h"
#include "sf/upstream_reuse_context.h"

/* Authored names: CATACOMB/MAIN data without confirmed prototype MAP symbols. */
#ifdef SF_PS1_MATCHING
extern uint8 sf_catacomb_movie_80146958[];
extern sint16 sf_catacomb_half_80116AAE;
extern sint16 sf_catacomb_half_80116B00;
#else
#ifndef sf_catacomb_movie_80146958
#define sf_catacomb_movie_80146958 ((uint8 *)sf_draft_guest_ptr(0x80146958u))
#endif
#ifndef sf_catacomb_half_80116AAE
#define sf_catacomb_half_80116AAE (*(volatile sint16 *)sf_draft_guest_ptr(0x80116AAEu))
#endif
#ifndef sf_catacomb_half_80116B00
#define sf_catacomb_half_80116B00 (*(volatile sint16 *)sf_draft_guest_ptr(0x80116B00u))
#endif
#endif
#ifdef SF_PS1_MATCHING
extern sint16 *sf_catacomb_ids_80147CB8;
#else
#define sf_catacomb_ids_80147CB8 ((sint16 *)sf_draft_guest_ptr(*(volatile uint32 *)sf_draft_guest_ptr(0x80147CB8u)))
#endif
/* Authored names: CATACOMB objective views. */
#ifdef SF_PS1_MATCHING
extern uint8 sf_catacomb_movie_80146964[];
extern uint8 sf_catacomb_byte_80116B24;
#else
#ifndef sf_catacomb_movie_80146964
#define sf_catacomb_movie_80146964 ((uint8 *)sf_draft_guest_ptr(0x80146964u))
#endif
#ifndef sf_catacomb_byte_80116B24
#define sf_catacomb_byte_80116B24 (*(volatile uint8 *)sf_draft_guest_ptr(0x80116B24u))
#endif
#endif
/* Authored names: CATACOMB status views. */
#ifdef SF_PS1_MATCHING
extern uint8 sf_catacomb_byte_80116A95;
extern sint32 sf_catacomb_word_801162F0;
extern uint32 sf_catacomb_table_8010C390[];
#else
#ifndef sf_catacomb_byte_80116A95
#define sf_catacomb_byte_80116A95 (*(volatile uint8 *)sf_draft_guest_ptr(0x80116A95u))
#endif
#ifndef sf_catacomb_word_801162F0
#define sf_catacomb_word_801162F0 (*(volatile sint32 *)sf_draft_guest_ptr(0x801162F0u))
#endif
#ifndef sf_catacomb_table_8010C390
#define sf_catacomb_table_8010C390 ((uint32 *)sf_draft_guest_ptr(0x8010C390u))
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

/* Call boundaries: MAIN inventory / prototype MAP (ObjectDoMovieEx) names; CatacombRoutine_* authored. */
#ifdef SF_PS1_MATCHING
extern sint32 sub_8006BC98(sint32 a1, uint32 a2, sint32 a3, uint32 a4);
extern sint32 sub_8006BE10(sint32 a1, sint32 a2);
extern void ObjectDoMovieEx(void *movie, sint32 mode, sint32 a, sint32 b);
#else
uint32 sf_draft_call(uint32 target, uint32 argc, const uint32 *args);
static __inline uint32 sf_catacomb_call8(uint32 target, uint32 argc, uint32 a, uint32 b, uint32 c, uint32 d, uint32 e, uint32 f, uint32 g, uint32 h)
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
#define sub_8006BC98(a1, a2, a3, a4) ((sint32)sf_catacomb_call8(0x8006BC98u, 4u, (uint32)(a1), (uint32)(a2), (uint32)(a3), (uint32)(a4), 0u, 0u, 0u, 0u))
#endif
#ifndef sub_8006BE10
#define sub_8006BE10(a1, a2) ((sint32)sf_catacomb_call8(0x8006BE10u, 2u, (uint32)(a1), (uint32)(a2), 0u, 0u, 0u, 0u, 0u, 0u))
#endif
#ifndef ObjectDoMovieEx
#define ObjectDoMovieEx(movie, mode, a, b) ((void)sf_catacomb_call8(0x8002A2A0u, 4u, (uint32)(uintptr_t)(movie), (uint32)(mode), (uint32)(a), (uint32)(b), 0u, 0u, 0u, 0u))
#endif
#endif

/* Call boundaries: MAIN inventory names. */
#ifdef SF_PS1_MATCHING
extern void sub_8006C620(sint32 a, uint8 *object, sint32 c);
extern void LevelReportMissionFailed(void);
#else
uint32 sf_draft_call(uint32 target, uint32 argc, const uint32 *args);
static __inline uint32 sf_catacomb_b3_call8(uint32 target, uint32 argc, uint32 a, uint32 b, uint32 c, uint32 d, uint32 e, uint32 f, uint32 g, uint32 h)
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
#define sub_8006C620(a, object, c) ((void)sf_catacomb_b3_call8(0x8006C620u, 3u, (uint32)(a), (uint32)(uintptr_t)(object), (uint32)(c), 0u, 0u, 0u, 0u, 0u))
#endif
#ifndef LevelReportMissionFailed
#define LevelReportMissionFailed() ((void)sf_catacomb_b3_call8(0x80017BB0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u))
#endif
#endif

/* Call boundaries: MAIN inventory / prototype SIPHON.MAP (TextStatusMessage) names. */
#ifdef SF_PS1_MATCHING
extern uint32 TextStatusMessage(sint32 text, sint32 mode);
extern void sub_800861AC(uint16 message, sint32 mode);
extern void sub_8005A17C(void);
extern void sub_80046A54(sint32 a);
extern void sub_80017970(sint32 a, sint32 b, sint32 c);
#else
uint32 sf_draft_call(uint32 target, uint32 argc, const uint32 *args);
static __inline uint32 sf_catacomb_b2_call8(uint32 target, uint32 argc, uint32 a, uint32 b, uint32 c, uint32 d, uint32 e, uint32 f, uint32 g, uint32 h)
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
#define TextStatusMessage(text, mode) ((uint32)sf_catacomb_b2_call8(0x80085D04u, 2u, (uint32)(text), (uint32)(mode), 0u, 0u, 0u, 0u, 0u, 0u))
#endif
#ifndef sub_800861AC
#define sub_800861AC(message, mode) ((void)sf_catacomb_b2_call8(0x800861ACu, 2u, (uint32)(message), (uint32)(mode), 0u, 0u, 0u, 0u, 0u, 0u))
#endif
#ifndef sub_8005A17C
#define sub_8005A17C() ((void)sf_catacomb_b2_call8(0x8005A17Cu, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u))
#endif
#ifndef sub_80046A54
#define sub_80046A54(a) ((void)sf_catacomb_b2_call8(0x80046A54u, 1u, (uint32)(a), 0u, 0u, 0u, 0u, 0u, 0u, 0u))
#endif
#ifndef sub_80017970
#define sub_80017970(a, b, c) ((void)sf_catacomb_b2_call8(0x80017970u, 3u, (uint32)(a), (uint32)(b), (uint32)(c), 0u, 0u, 0u, 0u, 0u))
#endif
#endif

/* Authored names: CATACOMB distance-check messages. */
#ifdef SF_PS1_MATCHING
extern uint8 sf_catacomb_msg_80147B3C[];
extern uint8 sf_catacomb_msg_80147BD4[];
#else
#ifndef sf_catacomb_msg_80147B3C
#define sf_catacomb_msg_80147B3C ((uint8 *)sf_draft_guest_ptr(0x80147B3Cu))
#endif
#ifndef sf_catacomb_msg_80147BD4
#define sf_catacomb_msg_80147BD4 ((uint8 *)sf_draft_guest_ptr(0x80147BD4u))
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
/* Authored 16-byte vector view. */
typedef struct SfCatacombVec16 { sint32 x, y, z, w; } SfCatacombVec16;

/* Call boundaries: MAIN inventory / prototype SIPHON.MAP names. */
#ifdef SF_PS1_MATCHING
extern void EGSGeometry_GetFuzzyXZDistancePoint2Point(SfCatacombVec16 *a, SfCatacombVec16 *b, uint32 *distance);
extern void sub_8006CC94(void *message, uint8 *object);
extern void SysExeTickQueueTimer(void *callback, sint32 a, uint8 *b);
#else
uint32 sf_draft_call(uint32 target, uint32 argc, const uint32 *args);
static __inline uint32 sf_catacomb_b4_call8(uint32 target, uint32 argc, uint32 a, uint32 b, uint32 c, uint32 d, uint32 e, uint32 f, uint32 g, uint32 h)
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
#ifndef EGSGeometry_GetFuzzyXZDistancePoint2Point
#define EGSGeometry_GetFuzzyXZDistancePoint2Point(a, b, distance) ((void)sf_catacomb_b4_call8(0x800E02DCu, 3u, (uint32)(uintptr_t)(a), (uint32)(uintptr_t)(b), (uint32)(uintptr_t)(distance), 0u, 0u, 0u, 0u, 0u))
#endif
#ifndef sub_8006CC94
#define sub_8006CC94(message, object) ((void)sf_catacomb_b4_call8(0x8006CC94u, 2u, (uint32)(uintptr_t)(message), (uint32)(uintptr_t)(object), 0u, 0u, 0u, 0u, 0u, 0u))
#endif
#ifndef SysExeTickQueueTimer
#define SysExeTickQueueTimer(callback, a, b) ((void)sf_catacomb_b4_call8(0x80016834u, 3u, (uint32)(uintptr_t)(callback), (uint32)(a), (uint32)(uintptr_t)(b), 0u, 0u, 0u, 0u, 0u))
#endif
#endif

/* Authored names: CATACOMB trigger table. */
#ifdef SF_PS1_MATCHING
extern uint8 sf_catacomb_byte_80147CCC;
extern uint8 sf_catacomb_byte_80147CD0;
extern sint32 sf_catacomb_word_80147CC4;
extern sint32 sf_catacomb_word_80147CC8;
#else
#ifndef sf_catacomb_byte_80147CCC
#define sf_catacomb_byte_80147CCC (*(volatile uint8 *)sf_draft_guest_ptr(0x80147CCCu))
#endif
#ifndef sf_catacomb_byte_80147CD0
#define sf_catacomb_byte_80147CD0 (*(volatile uint8 *)sf_draft_guest_ptr(0x80147CD0u))
#endif
#ifndef sf_catacomb_word_80147CC4
#define sf_catacomb_word_80147CC4 (*(volatile sint32 *)sf_draft_guest_ptr(0x80147CC4u))
#endif
#ifndef sf_catacomb_word_80147CC8
#define sf_catacomb_word_80147CC8 (*(volatile sint32 *)sf_draft_guest_ptr(0x80147CC8u))
#endif
#endif
#ifdef SF_PS1_MATCHING
extern sint16 *sf_catacomb_ids_80147CBC;
extern sint16 *sf_catacomb_ids_80147CC0;
#else
#define sf_catacomb_ids_80147CBC ((sint16 *)sf_draft_guest_ptr(*(volatile uint32 *)sf_draft_guest_ptr(0x80147CBCu)))
#define sf_catacomb_ids_80147CC0 ((sint16 *)sf_draft_guest_ptr(*(volatile uint32 *)sf_draft_guest_ptr(0x80147CC0u)))
#endif

/* Call boundary: sub_8003B020 has no prototype MAP counterpart. */
#ifdef SF_PS1_MATCHING
extern void sub_8003B020(sint32 a);
#else
uint32 sf_draft_call(uint32 target, uint32 argc, const uint32 *args);
static __inline uint32 sf_catacomb_b5_call8(uint32 target, uint32 argc, uint32 a, uint32 b, uint32 c, uint32 d, uint32 e, uint32 f, uint32 g, uint32 h)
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
#ifndef sub_8003B020
#define sub_8003B020(a) ((void)sf_catacomb_b5_call8(0x8003B020u, 1u, (uint32)(a), 0u, 0u, 0u, 0u, 0u, 0u, 0u))
#endif
#endif

/* Call boundary: prototype SIPHON.MAP rand. */
#ifdef SF_PS1_MATCHING
extern sint32 rand(void);
#else
uint32 sf_draft_call(uint32 target, uint32 argc, const uint32 *args);
static __inline uint32 sf_catacomb_b6_call8(uint32 target, uint32 argc, uint32 a, uint32 b, uint32 c, uint32 d, uint32 e, uint32 f, uint32 g, uint32 h)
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
#define rand() ((sint32)sf_catacomb_b6_call8(0x800EC8F4u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u))
#endif
#endif
/* Authored names: CATACOMB guard dialogue records and level word 0x80116AB0 (no MAP counterpart). */
#ifdef SF_PS1_MATCHING
extern uint8 sf_catacomb_msg_80147B88[];
extern uint8 sf_catacomb_msg_80147C20[];
extern uint8 sf_catacomb_msg_80147C6C[];
extern sint32 sf_catacomb_word_80116AB0;
#else
#ifndef sf_catacomb_msg_80147B88
#define sf_catacomb_msg_80147B88 ((uint8 *)sf_draft_guest_ptr(0x80147B88u))
#endif
#ifndef sf_catacomb_msg_80147C20
#define sf_catacomb_msg_80147C20 ((uint8 *)sf_draft_guest_ptr(0x80147C20u))
#endif
#ifndef sf_catacomb_msg_80147C6C
#define sf_catacomb_msg_80147C6C ((uint8 *)sf_draft_guest_ptr(0x80147C6Cu))
#endif
#ifndef sf_catacomb_word_80116AB0
#define sf_catacomb_word_80116AB0 (*(volatile sint32 *)sf_draft_guest_ptr(0x80116AB0u))
#endif
#endif

/* Call boundaries: prototype SIPHON.MAP LevelObjectiveComplete; sub_80082044/sub_8002CFAC/LevelObjectiveAdd have no MAP counterpart. */
#ifdef SF_PS1_MATCHING
extern sint32 sub_80082044(void *name);
extern void sub_8002CFAC(sint16 a, sint32 b);
extern void LevelObjectiveAdd(sint32 a, sint32 b);
extern void LevelObjectiveComplete(sint32 objective);
#else
uint32 sf_draft_call(uint32 target, uint32 argc, const uint32 *args);
static __inline uint32 sf_catacomb_b7_call8(uint32 target, uint32 argc, uint32 a, uint32 b, uint32 c, uint32 d, uint32 e, uint32 f, uint32 g, uint32 h)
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
#define sub_80082044(name) ((sint32)sf_catacomb_b7_call8(0x80082044u, 1u, (uint32)(uintptr_t)(name), 0u, 0u, 0u, 0u, 0u, 0u, 0u))
#endif
#ifndef sub_8002CFAC
#define sub_8002CFAC(a, b) ((void)sf_catacomb_b7_call8(0x8002CFACu, 2u, (uint32)(a), (uint32)(b), 0u, 0u, 0u, 0u, 0u, 0u))
#endif
#ifndef LevelObjectiveAdd
#define LevelObjectiveAdd(a, b) ((void)sf_catacomb_b7_call8(0x80017ED8u, 2u, (uint32)(a), (uint32)(b), 0u, 0u, 0u, 0u, 0u, 0u))
#endif
#ifndef LevelObjectiveComplete
#define LevelObjectiveComplete(objective) ((void)sf_catacomb_b7_call8(0x80017C24u, 1u, (uint32)(objective), 0u, 0u, 0u, 0u, 0u, 0u, 0u))
#endif
#endif
/* Authored names: CATACOMB sound names (no MAP counterpart). */
#ifdef SF_PS1_MATCHING
extern uint8 sf_catacomb_name_8014696C[];
extern uint8 sf_catacomb_name_80146970[];
#else
#ifndef sf_catacomb_name_8014696C
#define sf_catacomb_name_8014696C ((uint8 *)sf_draft_guest_ptr(0x8014696Cu))
#endif
#ifndef sf_catacomb_name_80146970
#define sf_catacomb_name_80146970 ((uint8 *)sf_draft_guest_ptr(0x80146970u))
#endif
#endif

#ifndef SF_PROTOTYPE_19981111
SF_API void CatacombStopChannel(void);
SF_API void sf_CatacombStopChannel(void);
SF_API void CatacombStartGenerator(void);
SF_API void sf_CatacombStartGenerator(void);
SF_API void CatacombPlayMovie(sint32 value);
SF_API void sf_CatacombPlayMovie(sint32 value);
SF_API void CatacombDestroyOnId(sint16 id);
SF_API void sf_CatacombDestroyOnId(sint16 id);
SF_API void CatacombDestroyOnId2(sint16 id);
SF_API void sf_CatacombDestroyOnId2(sint16 id);
SF_API void CatacombTriggerOnId(sint16 id);
SF_API void sf_CatacombTriggerOnId(sint16 id);
SF_API void CatacombShowStatus(void);
SF_API void sf_CatacombShowStatus(void);
SF_API void CatacombMarkObjective(void);
SF_API void sf_CatacombMarkObjective(void);
SF_API void CatacombCheckFlag(sint32 object, sint16 id);
SF_API void sf_CatacombCheckFlag(sint32 object, sint16 id);
SF_API void CatacombPlayMovieAndFlag(sint32 value);
SF_API void sf_CatacombPlayMovieAndFlag(sint32 value);
SF_API sint32 CatacombObjectivesDone(void);
SF_API sint32 sf_CatacombObjectivesDone(void);
SF_API void CatacombObjectEvent(sint16 index);
SF_API void sf_CatacombObjectEvent(sint16 index);
SF_API void CatacombDistanceCheck(uint8 *object);
SF_API void sf_CatacombDistanceCheck(uint8 *object);
SF_API sint32 CatacombTriggerMovies(sint16 id);
SF_API sint32 sf_CatacombTriggerMovies(sint16 id);
SF_API void CatacombGuardActivate(sint16 index);
SF_API void sf_CatacombGuardActivate(sint16 index);
SF_API void CatacombGuardHit(sint16 index, sint16 killer);
SF_API void sf_CatacombGuardHit(sint16 index, sint16 killer);
SF_API void CatacombDoorEvent(sint16 index);
SF_API void sf_CatacombDoorEvent(sint16 index);
SF_API void CatacombGuardReleased(sint16 index);
SF_API void sf_CatacombGuardReleased(sint16 index);
#endif
#endif
