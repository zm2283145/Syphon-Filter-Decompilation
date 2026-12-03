#ifndef SF_OVERLAY_SUBWAY3_H
#define SF_OVERLAY_SUBWAY3_H
#include "sf/recovered.h"
#include "sf/upstream_reuse_context.h"

/* SUBWAY3.OVL (US retail, load 0x80146630). SysPlayXA and SysExeTickQueueTimer
 * are SIPHON.MAP names; Subway3* names are authored. */
#define SF_SUBWAY3_XA_ENTITY_ADDRESS 0x80148B7Cu   /* authored view */

#ifdef SF_PS1_MATCHING
/* PS1-matching bindings only; host/port adapters for these callees are pending. */
extern uint32 Subway3XAEntity;   /* authored */
void SysPlayXA(sint32 track, uint32 entity, sint32 force);
void SysExeTickQueueTimer(void (*callback)(void), sint32 ticks, sint32 argument);
void SysStopSong(sint32 kind, sint32 channel);
void sf_SysPlayXA(sint32 track, uint32 entity, sint32 force);
void sf_SysExeTickQueueTimer(void (*callback)(void), sint32 ticks, sint32 argument);
void sf_SysStopSong(sint32 kind, sint32 channel);
#endif

#ifndef SF_PROTOTYPE_19981111
SF_API void Subway3PlayXA225(void);
SF_API void Subway3QueuePlayXA225(void);
SF_API void Subway3StopSong24(void);
SF_API void sf_Subway3PlayXA225(void);
SF_API void sf_Subway3QueuePlayXA225(void);
SF_API void sf_Subway3StopSong24(void);
#endif
#endif
