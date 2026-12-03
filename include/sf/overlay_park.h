#ifndef SF_OVERLAY_PARK_H
#define SF_OVERLAY_PARK_H
#include "sf/recovered.h"
#include "sf/upstream_reuse_context.h"

/* PARK.OVL (US retail, load 0x80146630). LevelObjectiveComplete, SysStopSong,
 * SysPlaySong, SysSoundPlayPeriodicSong and gCommArrayMsg are SIPHON.MAP names; Park* names are authored. */
#define SF_PARK_COMM_ARRAY_MSG_ADDRESS 0x80116310u
#define SF_PARK_OBJECT_ADDRESS 0x80149E00u   /* authored view */
#define SF_PARK_BUSY_ADDRESS 0x80149E14u     /* authored view */

#ifdef SF_PS1_MATCHING
/* PS1-matching bindings only; host/port adapters for these callees are pending. */
extern uint32 gCommArrayMsg;
extern uint8 *ParkObject;   /* authored */
extern uint8 ParkBusy;      /* authored */
/* NPCCombatModeCallback is declared by sf/recovered.h. */
void NPCShootHostage(sint32 npc);
void sf_NPCCombatModeCallback(sint32 mode);
void sf_NPCShootHostage(sint32 npc);
void LevelObjectiveComplete(sint32 objective);
void SysStopSong(sint32 kind, sint32 channel);
void sub_8005653C(sint32 value, sint32 byte);
void SysPlaySong(sint32 song, sint32 channel, sint32 first, sint32 second);
void SysSoundPlayPeriodicSong(sint32 song, sint32 channel);
void sf_LevelObjectiveComplete(sint32 objective);
void sf_SysStopSong(sint32 kind, sint32 channel);
void sf_sub_8005653C(sint32 value, sint32 byte);
void sf_SysPlaySong(sint32 song, sint32 channel, sint32 first, sint32 second);
void sf_SysSoundPlayPeriodicSong(sint32 song, sint32 channel);
#define SF_PARK_OBJECT_HALVES ((sint16 *)ParkObject)
#else
#define SF_PARK_OBJECT_HALVES SF_DRAFT_PTR(sint16, *SF_DRAFT_PTR(uint32, SF_PARK_OBJECT_ADDRESS))
#endif

#ifndef SF_PROTOTYPE_19981111
SF_API void ParkCompleteObjective1(void);
SF_API void ParkStopSongs22_23(void);
SF_API void ParkForwardByteArg(sint32 value, uint8 byte);
SF_API uint32 ParkCommArrayMessage(sint32 entity, sint16 action);
SF_API void ParkPlaySongs22_23(void);
SF_API void ParkNpcTrigger(sint16 entity);
SF_API void sf_ParkCompleteObjective1(void);
SF_API void sf_ParkStopSongs22_23(void);
SF_API void sf_ParkForwardByteArg(sint32 value, uint8 byte);
SF_API uint32 sf_ParkCommArrayMessage(sint32 entity, sint16 action);
SF_API void sf_ParkPlaySongs22_23(void);
SF_API void sf_ParkNpcTrigger(sint16 entity);
#endif
#endif
