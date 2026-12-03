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

#ifndef SF_PROTOTYPE_19981111
SF_API sint32 WhouseFenceMessageId(void);
SF_API sint32 sf_WhouseFenceMessageId(void);
SF_API uint8 *WhouseGetData(void);
SF_API uint8 *sf_WhouseGetData(void);
SF_API uint8 *WhouseSelectData(sint32 object, sint16 code);
SF_API uint8 *sf_WhouseSelectData(sint32 object, sint16 code);
#endif
#endif
