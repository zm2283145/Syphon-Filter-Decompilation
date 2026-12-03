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

/* gPowerSwitchMsg: prototype SIPHON.MAP name; sf_whouse_word_80148514 authored. */
#ifdef SF_PS1_MATCHING
extern sint32 gPowerSwitchMsg;
extern sint32 sf_whouse_word_80148514;
#else
#define gPowerSwitchMsg (*(volatile sint32 *)sf_draft_guest_ptr(0x8011630Cu))
#define sf_whouse_word_80148514 (*(volatile sint32 *)sf_draft_guest_ptr(0x80148514u))
#endif

/* Call boundaries: MAIN inventory names. */
#ifdef SF_PS1_MATCHING
extern sint32 sub_8006BC98(sint32 a1, uint32 a2, sint32 a3, uint32 a4);
extern uint32 sub_8006D6E0(uint32 first, uint32 second);
extern sint32 sub_8006BE10(sint32 a1, sint32 a2);
#else
uint32 sf_draft_call(uint32 target, uint32 argc, const uint32 *args);
static __inline uint32 sf_whouse_call4(uint32 target, uint32 argc, uint32 a, uint32 b, uint32 c, uint32 d)
{
    uint32 words[4];
    words[0] = a;
    words[1] = b;
    words[2] = c;
    words[3] = d;
    return sf_draft_call(target, argc, words);
}
#define sub_8006BC98(a1, a2, a3, a4) ((sint32)sf_whouse_call4(0x8006BC98u, 4u, (uint32)(a1), (uint32)(a2), (uint32)(a3), (uint32)(a4)))
#define sub_8006D6E0(first, second) ((uint32)sf_whouse_call4(0x8006D6E0u, 2u, (uint32)(first), (uint32)(second), 0u, 0u))
sint32 sub_8006BE10(sint32 a1, sint32 a2);
#endif

#ifndef SF_PROTOTYPE_19981111
SF_API sint32 WhouseFenceMessageId(void);
SF_API sint32 sf_WhouseFenceMessageId(void);
SF_API uint8 *WhouseGetData(void);
SF_API uint8 *sf_WhouseGetData(void);
SF_API uint8 *WhouseSelectData(sint32 object, sint16 code);
SF_API uint8 *sf_WhouseSelectData(sint32 object, sint16 code);
SF_API void WhouseStartGenerators(void);
SF_API void sf_WhouseStartGenerators(void);
SF_API void WhouseStopChannels(void);
SF_API void sf_WhouseStopChannels(void);
SF_API sint32 WhouseSelectMessage(sint32 object, sint16 code);
SF_API sint32 sf_WhouseSelectMessage(sint32 object, sint16 code);
#endif
#endif
