#ifndef SF_OVERLAY_INIT_H
#define SF_OVERLAY_INIT_H
#include "sf/recovered.h"
#include "sf/upstream_reuse_context.h"

/* INIT.OVL (US retail, load 0x8014C0A8). gBriefings and gObjectives are
 * SIPHON.MAP names; Init* names are authored, sub_ names follow the retail
 * inventory convention. */
#define SF_INIT_BRIEFINGS_ADDRESS 0x801168D4u
#define SF_INIT_OBJECTIVES_ADDRESS 0x8011699Cu
#define SF_INIT_READY_FLAG_ADDRESS 0x80116074u   /* authored view */

typedef struct SfInitObjectView { uint8 flags_00; uint8 opaque01; sint16 model_02; uint8 opaque04[30]; uint8 state_22; } SfInitObjectView;
typedef struct SfInitRecord32 { uint8 flag_00; uint8 opaque01[3]; uint32 word_04; uint32 word_08; uint32 word_0c; uint32 word_10; uint32 word_14; uint32 word_18; uint32 word_1c; } SfInitRecord32;

#ifdef SF_PS1_MATCHING
/* PS1-matching bindings only; host/port adapters for these callees are pending. */
extern uint32 gBriefings;
extern uint32 gObjectives;
extern uint8 InitReadyFlag;   /* authored */
void sub_8014C94C(sint32 model, sint32 mode);
void sf_sub_8014C94C(sint32 model, sint32 mode);
#endif

#ifndef SF_PROTOTYPE_19981111
SF_API void InitClearObjectives(void);
SF_API void InitResetObject(SfInitObjectView *object);
SF_API void InitClearRecords(SfInitRecord32 *records, sint32 count);
SF_API void InitSetReadyFlag(void);
SF_API void sf_InitClearObjectives(void);
SF_API void sf_InitResetObject(uint32 object);
SF_API void sf_InitClearRecords(uint32 records, sint32 count);
SF_API void sf_InitSetReadyFlag(void);
#endif
#endif
