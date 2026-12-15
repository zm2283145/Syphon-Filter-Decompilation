#ifndef SF_OVERLAY_SUBWAY_H
#define SF_OVERLAY_SUBWAY_H
#include "sf/recovered.h"
#include "sf/upstream_reuse_context.h"

/* SUBWAY.OVL (US retail, load 0x80146630). LevelSetObjectiveInstructionsCallback,
 * gObjectiveInstructionsMsg and gLockedMsg are SIPHON.MAP names; Subway* names
 * are authored. */
#define SF_SUBWAY_OBJECTIVE_INSTRUCTIONS_MSG_ADDRESS 0x80116250u
#define SF_SUBWAY_LOCKED_MSG_ADDRESS 0x801162FCu
#define SF_SUBWAY_EXIT_WINDOW_ADDRESS 0x80149914u   /* authored view */
#define SF_SUBWAY_EXIT_HOOK_ADDRESS 0x80115C80u     /* authored view */

#ifdef SF_PS1_MATCHING
/* PS1-matching bindings only; host/port adapters for these callees are pending. */
extern uint32 gObjectiveInstructionsMsg;
extern uint32 gLockedMsg;
/* LevelSetObjectiveInstructionsCallback is declared by sf/main_a_retail.h. */
void SysStopSong(sint32 kind, sint32 channel);
void sf_LevelSetObjectiveInstructionsCallback(sint32 callback);
extern uint8 SubwayExitWindow[];   /* authored */
extern void *SubwayExitHook;       /* authored; MAIN word 0x80115C80 */
sint16 SubwayObjectiveResult(sint32 objective);   /* authored; SUBWAY 0x80147D88 (retail: 32-bit objective) */
void SubwayExitCallback(void);                    /* authored; SUBWAY 0x80148AC0 */
void SysPlayXA(sint32 track, sint32 entity, sint32 force);
void LevelObjectiveComplete(sint32 objective);
void sub_8003B030(void);
void EGSDisplayFadeClear(void);
void SysStatePop(void);
void sub_80016568(void *window);
sint16 sf_SubwayObjectiveResult(sint32 objective);
void sf_SubwayExitCallback(void);
void sf_SysPlayXA(sint32 track, sint32 entity, sint32 force);
void sf_LevelObjectiveComplete(sint32 objective);
void sf_sub_8003B030(void);
void sf_EGSDisplayFadeClear(void);
void sf_SysStatePop(void);
void sf_sub_80016568(uint32 window);
#define SF_SUBWAY_EXIT_WINDOW_GUEST ((uint32)SubwayExitWindow)
#define SF_SUBWAY_EXIT_HOOK_VIEW (*(uint32 *)&SubwayExitHook)
#define SF_SUBWAY_EXIT_CALLBACK_GUEST ((uint32)sf_SubwayExitCallback)
void sf_SysStopSong(sint32 kind, sint32 channel);
#else
#define SF_SUBWAY_EXIT_WINDOW_GUEST SF_SUBWAY_EXIT_WINDOW_ADDRESS
#define SF_SUBWAY_EXIT_HOOK_VIEW (*SF_DRAFT_PTR(uint32, SF_SUBWAY_EXIT_HOOK_ADDRESS))
#define SF_SUBWAY_EXIT_CALLBACK_GUEST 0x80148AC0u
#endif

#ifndef SF_PROTOTYPE_19981111
SF_API void SubwayStopSongs(void);
SF_API uint32 SubwayObjectiveInstructions(void);
SF_API uint32 SubwayLockedMessage(sint32 entity, sint16 action);
SF_API void SubwayCompleteObjective(sint16 objective);
SF_API void SubwayShutdown(void);
SF_API void sf_SubwayStopSongs(void);
SF_API uint32 sf_SubwayObjectiveInstructions(void);
SF_API uint32 sf_SubwayLockedMessage(sint32 entity, sint16 action);
SF_API void sf_SubwayCompleteObjective(sint16 objective);
SF_API void sf_SubwayShutdown(void);
#endif
#endif
