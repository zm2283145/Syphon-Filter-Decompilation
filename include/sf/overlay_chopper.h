#ifndef SF_OVERLAY_CHOPPER_H
#define SF_OVERLAY_CHOPPER_H
#include "sf/recovered.h"
#include "sf/upstream_reuse_context.h"

/* Authored names: CHOPPER static data words. */
#ifdef SF_PS1_MATCHING
extern sint32 sf_chopper_word_8014AF78;
extern sint32 sf_chopper_channel_state;
#else
#ifndef sf_chopper_word_8014AF78
#define sf_chopper_word_8014AF78 (*(volatile sint32 *)sf_draft_guest_ptr(0x8014AF78u))
#endif
#ifndef sf_chopper_channel_state
#define sf_chopper_channel_state (*(volatile sint32 *)sf_draft_guest_ptr(0x8014BBF0u))
#endif
#endif
#ifdef SF_PS1_MATCHING
extern uint8 *sf_chopper_object;
#else
#ifndef sf_chopper_object
#define sf_chopper_object ((uint8 *)sf_draft_guest_ptr(*(volatile uint32 *)sf_draft_guest_ptr(0x8014BA80u)))
#endif
#endif
/* Authored name: CHOPPER flashlight record. */
#ifdef SF_PS1_MATCHING
extern uint8 sf_chopper_light_8014BA84[];
#else
#ifndef sf_chopper_light_8014BA84
#define sf_chopper_light_8014BA84 ((uint8 *)sf_draft_guest_ptr(0x8014BA84u))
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
/* Authored vector views (original types unknown). */
typedef struct SfChopperVec12 { sint32 x, y, z; } SfChopperVec12;
typedef struct SfChopperVec16 { sint32 x, y, z, w; } SfChopperVec16;
#ifdef SF_PS1_MATCHING
extern SfChopperVec16 sf_chopper_origin;
extern SfChopperVec16 sf_chopper_aim;
#else
#define sf_chopper_origin (*(SfChopperVec16 *)sf_draft_guest_ptr(0x8014BC00u))
#define sf_chopper_aim (*(SfChopperVec16 *)sf_draft_guest_ptr(0x8014BAE4u))
#endif
/* Authored names: CHOPPER timer/effect views. */
#ifdef SF_PS1_MATCHING
extern uint8 sf_chopper_byte_8014AFDA;
extern uint8 sf_chopper_text_8014AF5C[];
extern sint32 sf_chopper_word_801162E4;
extern uint8 sf_chopper_byte_8014AFCD;
extern uint32 sf_chopper_flags_80116A88;
extern uint8 sf_chopper_data_8014BC00[];
extern uint8 sf_chopper_data_8010B780[];
#else
#ifndef sf_chopper_byte_8014AFDA
#define sf_chopper_byte_8014AFDA (*(volatile uint8 *)sf_draft_guest_ptr(0x8014AFDAu))
#endif
#ifndef sf_chopper_text_8014AF5C
#define sf_chopper_text_8014AF5C ((uint8 *)sf_draft_guest_ptr(0x8014AF5Cu))
#endif
#ifndef sf_chopper_word_801162E4
#define sf_chopper_word_801162E4 (*(volatile sint32 *)sf_draft_guest_ptr(0x801162E4u))
#endif
#ifndef sf_chopper_byte_8014AFCD
#define sf_chopper_byte_8014AFCD (*(volatile uint8 *)sf_draft_guest_ptr(0x8014AFCDu))
#endif
#ifndef sf_chopper_flags_80116A88
#define sf_chopper_flags_80116A88 (*(volatile uint32 *)sf_draft_guest_ptr(0x80116A88u))
#endif
#ifndef sf_chopper_data_8014BC00
#define sf_chopper_data_8014BC00 ((uint8 *)sf_draft_guest_ptr(0x8014BC00u))
#endif
#ifndef sf_chopper_data_8010B780
#define sf_chopper_data_8010B780 ((uint8 *)sf_draft_guest_ptr(0x8010B780u))
#endif
#endif
#ifdef SF_PS1_MATCHING
extern uint8 *sf_chopper_status_text;
#else
#ifndef sf_chopper_status_text
#define sf_chopper_status_text (*(uint8 * volatile *)sf_draft_guest_ptr(0x801168D4u))
#endif
#endif
/* Authored name: CHOPPER-read MAIN halfword. */
#ifdef SF_PS1_MATCHING
extern sint16 sf_chopper_half_80116AB0;
#else
#ifndef sf_chopper_half_80116AB0
#define sf_chopper_half_80116AB0 (*(volatile sint16 *)sf_draft_guest_ptr(0x80116AB0u))
#endif
#endif

/* Call boundaries: MAIN inventory names; SysPostMessage: prototype SIPHON.MAP name. */
#ifdef SF_PS1_MATCHING
extern sint32 sub_8006BC98(sint32 a1, uint32 a2, sint32 a3, uint32 a4);
extern sint32 sub_8006BE10(sint32 a1, sint32 a2);
extern void sub_80073DF8(uint8 *object);
extern sint32 NPCCheckGenerators(void);
extern void sub_80069CB0(sint32 a, sint32 b, sint32 c, sint32 d, sint32 e);
extern void SysPostMessage(sint32 a, sint32 b, sint32 c, sint32 d, sint32 e, sint32 f, sint32 g, sint32 h);
#else
uint32 sf_draft_call(uint32 target, uint32 argc, const uint32 *args);
static __inline uint32 sf_chopper_call8(uint32 target, uint32 argc, uint32 a, uint32 b, uint32 c, uint32 d, uint32 e, uint32 f, uint32 g, uint32 h)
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
#define sub_8006BC98(a1, a2, a3, a4) ((sint32)sf_chopper_call8(0x8006BC98u, 4u, (uint32)(a1), (uint32)(a2), (uint32)(a3), (uint32)(a4), 0u, 0u, 0u, 0u))
#endif
#ifndef sub_8006BE10
#define sub_8006BE10(a1, a2) ((sint32)sf_chopper_call8(0x8006BE10u, 2u, (uint32)(a1), (uint32)(a2), 0u, 0u, 0u, 0u, 0u, 0u))
#endif
#ifndef sub_80073DF8
#define sub_80073DF8(object) ((void)sf_chopper_call8(0x80073DF8u, 1u, (uint32)(uintptr_t)(object), 0u, 0u, 0u, 0u, 0u, 0u, 0u))
#endif
#ifndef NPCCheckGenerators
#define NPCCheckGenerators() ((sint32)sf_chopper_call8(0x8005F834u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u))
#endif
#ifndef sub_80069CB0
#define sub_80069CB0(a, b, c, d, e) ((void)sf_chopper_call8(0x80069CB0u, 5u, (uint32)(a), (uint32)(b), (uint32)(c), (uint32)(d), (uint32)(e), 0u, 0u, 0u))
#endif
#ifndef SysPostMessage
#define SysPostMessage(a, b, c, d, e, f, g, h) ((void)sf_chopper_call8(0x80015364u, 8u, (uint32)(a), (uint32)(b), (uint32)(c), (uint32)(d), (uint32)(e), (uint32)(f), (uint32)(g), (uint32)(h)))
#endif
#endif

/* Call boundaries: MAIN inventory / prototype SIPHON.MAP names. */
#ifdef SF_PS1_MATCHING
extern void sub_8006C620(sint32 object, sint32 a, sint32 b);
extern void LevelObjectiveAdd(sint32 a, sint32 b);
extern void LevelObjectiveComplete(sint32 objective);
#else
uint32 sf_draft_call(uint32 target, uint32 argc, const uint32 *args);
static __inline uint32 sf_chopper_b3_call8(uint32 target, uint32 argc, uint32 a, uint32 b, uint32 c, uint32 d, uint32 e, uint32 f, uint32 g, uint32 h)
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
#define sub_8006C620(object, a, b) ((void)sf_chopper_b3_call8(0x8006C620u, 3u, (uint32)(object), (uint32)(a), (uint32)(b), 0u, 0u, 0u, 0u, 0u))
#endif
#ifndef LevelObjectiveAdd
#define LevelObjectiveAdd(a, b) ((void)sf_chopper_b3_call8(0x80017ED8u, 2u, (uint32)(a), (uint32)(b), 0u, 0u, 0u, 0u, 0u, 0u))
#endif
#ifndef LevelObjectiveComplete
#define LevelObjectiveComplete(objective) ((void)sf_chopper_b3_call8(0x80017C24u, 1u, (uint32)(objective), 0u, 0u, 0u, 0u, 0u, 0u, 0u))
#endif
#endif

/* Call boundaries: MAIN inventory names. */
#ifdef SF_PS1_MATCHING
extern void sub_80048108(uint8 *object, SfChopperVec12 *point, sint32 mode);
extern void sub_800C720C(SfChopperVec16 *in, SfChopperVec16 *out);
#else
uint32 sf_draft_call(uint32 target, uint32 argc, const uint32 *args);
static __inline uint32 sf_chopper_b4_call8(uint32 target, uint32 argc, uint32 a, uint32 b, uint32 c, uint32 d, uint32 e, uint32 f, uint32 g, uint32 h)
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
#ifndef sub_80048108
#define sub_80048108(object, point, mode) ((void)sf_chopper_b4_call8(0x80048108u, 3u, (uint32)(uintptr_t)(object), (uint32)(uintptr_t)(point), (uint32)(mode), 0u, 0u, 0u, 0u, 0u))
#endif
#ifndef sub_800C720C
#define sub_800C720C(in, out) ((void)sf_chopper_b4_call8(0x800C720Cu, 2u, (uint32)(uintptr_t)(in), (uint32)(uintptr_t)(out), 0u, 0u, 0u, 0u, 0u, 0u))
#endif
#endif

/* Call boundaries: MAIN inventory / prototype SIPHON.MAP (SysExeTickQueueTimer, TextStatusMessage) names; ChopperRoutine_* authored. */
#ifdef SF_PS1_MATCHING
extern void SysExeTickQueueTimer(void *callback, sint32 a, sint32 b);
extern uint32 TextStatusMessage(sint32 text, sint32 mode);
extern void sub_800861AC(uint16 message, sint32 mode);
extern void ChopperRoutine_80146BBC(void);
extern void EGSDisplayFlashlightOff(void *light);
extern void sub_80073CD8(uint8 *object, sint32 a, sint32 b, sint32 c);
extern void sub_8004FB1C(sint32 a, void *b, void *c, sint32 d, sint32 e);
extern void sub_8004F6DC(sint32 a, void *b, void *c, sint32 d, sint32 e);
#else
uint32 sf_draft_call(uint32 target, uint32 argc, const uint32 *args);
static __inline uint32 sf_chopper_b2_call8(uint32 target, uint32 argc, uint32 a, uint32 b, uint32 c, uint32 d, uint32 e, uint32 f, uint32 g, uint32 h)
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
#ifndef SysExeTickQueueTimer
#define SysExeTickQueueTimer(callback, a, b) ((void)sf_chopper_b2_call8(0x80016834u, 3u, (uint32)(uintptr_t)(callback), (uint32)(a), (uint32)(b), 0u, 0u, 0u, 0u, 0u))
#endif
#ifndef TextStatusMessage
#define TextStatusMessage(text, mode) ((uint32)sf_chopper_b2_call8(0x80085D04u, 2u, (uint32)(text), (uint32)(mode), 0u, 0u, 0u, 0u, 0u, 0u))
#endif
#ifndef sub_800861AC
#define sub_800861AC(message, mode) ((void)sf_chopper_b2_call8(0x800861ACu, 2u, (uint32)(message), (uint32)(mode), 0u, 0u, 0u, 0u, 0u, 0u))
#endif
#ifndef ChopperRoutine_80146BBC
#define ChopperRoutine_80146BBC() ((void)sf_chopper_b2_call8(0x80146BBCu, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u))
#endif
#ifndef EGSDisplayFlashlightOff
#define EGSDisplayFlashlightOff(light) ((void)sf_chopper_b2_call8(0x800CD790u, 1u, (uint32)(uintptr_t)(light), 0u, 0u, 0u, 0u, 0u, 0u, 0u))
#endif
#ifndef sub_80073CD8
#define sub_80073CD8(object, a, b, c) ((void)sf_chopper_b2_call8(0x80073CD8u, 4u, (uint32)(uintptr_t)(object), (uint32)(a), (uint32)(b), (uint32)(c), 0u, 0u, 0u, 0u))
#endif
#ifndef sub_8004FB1C
#define sub_8004FB1C(a, b, c, d, e) ((void)sf_chopper_b2_call8(0x8004FB1Cu, 5u, (uint32)(a), (uint32)(uintptr_t)(b), (uint32)(uintptr_t)(c), (uint32)(d), (uint32)(e), 0u, 0u, 0u))
#endif
#ifndef sub_8004F6DC
#define sub_8004F6DC(a, b, c, d, e) ((void)sf_chopper_b2_call8(0x8004F6DCu, 5u, (uint32)(a), (uint32)(uintptr_t)(b), (uint32)(uintptr_t)(c), (uint32)(d), (uint32)(e), 0u, 0u, 0u))
#endif
#endif

/* Call boundaries: prototype SIPHON.MAP EGSDisplayRegisterDamage/DamageTerrain; sub_800CCC08/sub_80046A3C have no MAP counterpart. */
#ifdef SF_PS1_MATCHING
extern void sub_800CCC08(sint32 a, sint32 b);
extern sint32 sub_80046A3C(sint32 a);
extern void EGSDisplayRegisterDamage(void *a, void *b, void *c, void *sprite, sint32 e);
extern void DamageTerrain(sint32 id, void *a, void *b, void *c, sint32 kind);
#else
uint32 sf_draft_call(uint32 target, uint32 argc, const uint32 *args);
static __inline uint32 sf_chopper_b5_call8(uint32 target, uint32 argc, uint32 a, uint32 b, uint32 c, uint32 d, uint32 e, uint32 f, uint32 g, uint32 h)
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
#ifndef sub_800CCC08
#define sub_800CCC08(a, b) ((void)sf_chopper_b5_call8(0x800CCC08u, 2u, (uint32)(a), (uint32)(b), 0u, 0u, 0u, 0u, 0u, 0u))
#endif
#ifndef sub_80046A3C
#define sub_80046A3C(a) ((sint32)sf_chopper_b5_call8(0x80046A3Cu, 1u, (uint32)(a), 0u, 0u, 0u, 0u, 0u, 0u, 0u))
#endif
#ifndef EGSDisplayRegisterDamage
#define EGSDisplayRegisterDamage(a, b, c, sprite, e) ((void)sf_chopper_b5_call8(0x800CCDD0u, 5u, (uint32)(uintptr_t)(a), (uint32)(uintptr_t)(b), (uint32)(uintptr_t)(c), (uint32)(uintptr_t)(sprite), (uint32)(e), 0u, 0u, 0u))
#endif
#ifndef DamageTerrain
#define DamageTerrain(id, a, b, c, kind) ((void)sf_chopper_b5_call8(0x80069A40u, 5u, (uint32)(id), (uint32)(uintptr_t)(a), (uint32)(uintptr_t)(b), (uint32)(uintptr_t)(c), (uint32)(kind), 0u, 0u, 0u))
#endif
#endif
/* Authored names: CHOPPER fire flag/damage word, fire timer and MAIN frame word (no MAP counterpart). */
#ifdef SF_PS1_MATCHING
extern uint8 sf_chopper_byte_8014AFDB;
extern sint16 sf_chopper_half_8014AFDC;
extern sint32 sf_chopper_timer_8014B9FC[];
extern uint32 sf_chopper_word_8010C658;
#else
#ifndef sf_chopper_byte_8014AFDB
#define sf_chopper_byte_8014AFDB (*(volatile uint8 *)sf_draft_guest_ptr(0x8014AFDBu))
#endif
#ifndef sf_chopper_half_8014AFDC
#define sf_chopper_half_8014AFDC (*(volatile sint16 *)sf_draft_guest_ptr(0x8014AFDCu))
#endif
#ifndef sf_chopper_timer_8014B9FC
#define sf_chopper_timer_8014B9FC ((sint32 *)sf_draft_guest_ptr(0x8014B9FCu))
#endif
#ifndef sf_chopper_word_8010C658
#define sf_chopper_word_8010C658 (*(volatile uint32 *)sf_draft_guest_ptr(0x8010C658u))
#endif
#endif

#ifndef SF_PROTOTYPE_19981111
SF_API sint32 ChopperGetWord(void);
SF_API sint32 sf_ChopperGetWord(void);
SF_API void ChopperStopChannel13(void);
SF_API void sf_ChopperStopChannel13(void);
SF_API void ChopperStartGenerator13(void);
SF_API void sf_ChopperStartGenerator13(void);
SF_API void ChopperStopChannels(void);
SF_API void sf_ChopperStopChannels(void);
SF_API void ChopperStopAll(void);
SF_API void sf_ChopperStopAll(void);
SF_API void ChopperPostMessage(void);
SF_API void sf_ChopperPostMessage(void);
SF_API void ChopperSetObjectFlags(void);
SF_API void sf_ChopperSetObjectFlags(void);
SF_API uint8 ChopperCheckGenerator(sint32 index);
SF_API uint8 sf_ChopperCheckGenerator(sint32 index);
SF_API sint32 ChopperDamageObject(sint16 index);
SF_API sint32 sf_ChopperDamageObject(sint16 index);
SF_API void ChopperStartTimer(void);
SF_API void sf_ChopperStartTimer(void);
SF_API void ChopperSpawnEffect(void);
SF_API void sf_ChopperSpawnEffect(void);
SF_API void ChopperTimerTick(void);
SF_API void sf_ChopperTimerTick(void);
SF_API void ChopperResumeState(void);
SF_API void sf_ChopperResumeState(void);
SF_API void ChopperDestroyObjective(sint16 id);
SF_API void sf_ChopperDestroyObjective(sint16 id);
SF_API void ChopperAimAtPoint(SfChopperVec12 *point);
SF_API void sf_ChopperAimAtPoint(SfChopperVec12 *point);
SF_API void ChopperFireGun(void);
SF_API void sf_ChopperFireGun(void);
#endif
#endif
