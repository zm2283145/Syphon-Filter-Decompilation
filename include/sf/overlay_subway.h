#ifndef SF_OVERLAY_SUBWAY_H
#define SF_OVERLAY_SUBWAY_H
#include "sf/recovered.h"
#include "sf/upstream_reuse_context.h"

/* SUBWAY.OVL (US retail, load 0x80146630). LevelSetObjectiveInstructionsCallback,
 * gObjectiveInstructionsMsg and gLockedMsg are SIPHON.MAP names; Subway* names
 * are authored. */
#define SF_SUBWAY_OBJECTIVE_INSTRUCTIONS_MSG_ADDRESS 0x80116250u
#define SF_SUBWAY_LOCKED_MSG_ADDRESS 0x801162FCu

#ifdef SF_PS1_MATCHING
/* PS1-matching bindings only; host/port adapters for these callees are pending. */
extern uint32 gObjectiveInstructionsMsg;
extern uint32 gLockedMsg;
/* LevelSetObjectiveInstructionsCallback is declared by sf/main_a_retail.h. */
void SysStopSong(sint32 kind, sint32 channel);
void sf_LevelSetObjectiveInstructionsCallback(sint32 callback);
void sf_SysStopSong(sint32 kind, sint32 channel);
#endif

#ifndef SF_PROTOTYPE_19981111
SF_API void SubwayStopSongs(void);
SF_API uint32 SubwayObjectiveInstructions(void);
SF_API uint32 SubwayLockedMessage(sint32 entity, sint16 action);
SF_API void sf_SubwayStopSongs(void);
SF_API uint32 sf_SubwayObjectiveInstructions(void);
SF_API uint32 sf_SubwayLockedMessage(sint32 entity, sint16 action);
#endif
#endif
