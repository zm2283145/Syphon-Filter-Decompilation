#ifndef SF_OVERLAY_CAVE_H
#define SF_OVERLAY_CAVE_H
#include "sf/recovered.h"
#include "sf/upstream_reuse_context.h"

/* CAVE.OVL (US retail, load 0x80146630). SIPHON.MAP names: iObjectFindNearbyLight, SysStopSong, SysPlaySong, SysExeTickQueueTimer,
 * LevelMissionFailed, ObjectRefMultiSYSPOSTMSG0, gObjectives, gMissionFailed,
 * gElevatorCallSwitchMsg, gObjectivesIncompleteMsg. MAIN 0x8002C2E8 has no
 * prototype counterpart and keeps its inventory name. Cave* names are authored. */
#define SF_CAVE_OBJECTIVES_ADDRESS 0x8011699Cu
#define SF_CAVE_MISSION_FAILED_ADDRESS 0x80116B24u
#define SF_CAVE_ELEVATOR_MSG_ADDRESS 0x80116308u
#define SF_CAVE_OBJECTIVES_INCOMPLETE_MSG_ADDRESS 0x80116304u
#define SF_CAVE_STATE_WORD_ADDRESS 0x80149CC8u   /* authored view */
#define SF_CAVE_ACTION_MSG_ADDRESS 0x80149CE0u   /* authored view */
#define SF_CAVE_OBJECT_REF_ADDRESS 0x80149E50u   /* authored view */
#define SF_CAVE_XA_TIMER_ARG_ADDRESS 0x80149DA8u /* authored view */

typedef struct SfCaveObjectiveView { uint8 opaque00[16]; uint32 flags_10; } SfCaveObjectiveView;

/* Authored minimum view of the 76-byte gameObjectsInfo record: link index at
 * +0x30 (-1 = none) and its object pointer at +0x34; mode word at +0x28. */
typedef struct SfOverlayObject76 { uint8 opaque00[40]; sint32 mode_28; uint8 opaque2c[4]; sint32 link_30; uint32 gobj_34; uint8 opaque38[20]; } SfOverlayObject76;
typedef struct SfCaveGobjSub { uint8 opaque00[8]; sint16 value_08; } SfCaveGobjSub;
typedef struct SfCaveGobj { uint8 opaque00[24]; uint32 sub_18; } SfCaveGobj;
#define SF_CAVE_OBJECTS_INFO_ADDRESS 0x80115CCCu

#ifdef SF_PS1_MATCHING
/* PS1-matching bindings only; host/port adapters for these callees are pending. */
extern SfCaveObjectiveView *gObjectives;
extern uint8 gMissionFailed;
extern uint32 gElevatorCallSwitchMsg;
extern uint32 gObjectivesIncompleteMsg;
extern uint32 CaveStateWord;   /* authored */
extern uint32 CaveActionMsg;   /* authored */
extern sint16 CaveObjectRef;   /* authored */
extern uint8 CaveXATimerArg[]; /* authored */
void CaveTimerCallback(void);  /* authored; CAVE 0x801481F4 */
void sub_8006C2E4(void);
void SysExeTickQueueTimer(void (*callback)(void), sint32 ticks, void *argument);
void SysPlaySong(sint32 song, sint32 channel, sint32 first, sint32 second);
void *iObjectFindNearbyLight(void *object, sint32 value);
void sub_8002C2E8(void *found, void *object, uint32 mode);
void SysStopSong(sint32 kind, sint32 channel);
void LevelMissionFailed(sint32 reason, sint32 message, sint32 mode);
void ObjectRefMultiSYSPOSTMSG0(sint32 object, sint32 message, sint32 mode);
uint32 sf_iObjectFindNearbyLight(uint32 object, sint32 value);
void sf_sub_8002C2E8(uint32 found, uint32 object, uint32 mode);
void sf_SysStopSong(sint32 kind, sint32 channel);
void sf_LevelMissionFailed(sint32 reason, sint32 message, sint32 mode);
void sf_ObjectRefMultiSYSPOSTMSG0(sint32 object, sint32 message, sint32 mode);
void sf_CaveTimerCallback(void);
void sf_sub_8006C2E4(void);
void sf_SysExeTickQueueTimer(void (*callback)(void), sint32 ticks, uint32 argument);
void sf_SysPlaySong(sint32 song, sint32 channel, sint32 first, sint32 second);
#define SF_CAVE_XA_TIMER_ARG_GUEST ((uint32)CaveXATimerArg)
#else
#define SF_CAVE_XA_TIMER_ARG_GUEST SF_CAVE_XA_TIMER_ARG_ADDRESS
#endif

#ifndef SF_PROTOTYPE_19981111
SF_API void *CaveApplyClass111(void *object, uint32 mode);
SF_API void CaveStopSongs24_9_12(void);
SF_API sint32 CaveReturnMinus1A(void);
SF_API uint32 CaveGetStateWord(void);
SF_API void CaveNoOp(void);
SF_API uint32 CaveElevatorMessage(sint32 entity, sint16 action);
SF_API void CavePostObjectMessage24(void);
SF_API void CaveCheckObjectiveFailed(void);
SF_API sint32 CaveObjectiveOpen(void);
SF_API void CaveStopSongs9_12(void);
SF_API sint32 CaveReturnMinus1B(void);
SF_API uint32 CaveActionMessage(sint32 entity, sint16 action);
SF_API void CaveStopSong12(void);
SF_API void CavePlaySong12A(void);
SF_API void CavePlaySong12B(void);
SF_API void CaveQueueXATimers(void);
SF_API sint32 CaveLinkedObjectActive(sint16 index);
SF_API sint32 CaveLinkedObjectiveOpen(sint16 index);
SF_API uint32 sf_CaveApplyClass111(uint32 object, uint32 mode);
SF_API void sf_CaveStopSongs24_9_12(void);
SF_API sint32 sf_CaveReturnMinus1A(void);
SF_API uint32 sf_CaveGetStateWord(void);
SF_API void sf_CaveNoOp(void);
SF_API uint32 sf_CaveElevatorMessage(sint32 entity, sint16 action);
SF_API void sf_CavePostObjectMessage24(void);
SF_API void sf_CaveCheckObjectiveFailed(void);
SF_API sint32 sf_CaveObjectiveOpen(void);
SF_API void sf_CaveStopSongs9_12(void);
SF_API sint32 sf_CaveReturnMinus1B(void);
SF_API uint32 sf_CaveActionMessage(sint32 entity, sint16 action);
SF_API void sf_CaveStopSong12(void);
SF_API void sf_CavePlaySong12A(void);
SF_API void sf_CavePlaySong12B(void);
SF_API void sf_CaveQueueXATimers(void);
SF_API sint32 sf_CaveLinkedObjectActive(sint16 index);
SF_API sint32 sf_CaveLinkedObjectiveOpen(sint16 index);
#endif
#endif
