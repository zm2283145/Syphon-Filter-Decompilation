#ifndef SF_OVERLAY_TITLE_H
#define SF_OVERLAY_TITLE_H
#include "sf/recovered.h"
#include "sf/upstream_reuse_context.h"

/* TITLE.OVL (US retail, load 0x80146630). SIPHON.MAP names: mTitleMode,
 * mCardSuccessCallback, mCardFailedCallback, SysStatePop. Other names are
 * authored or follow config/retail_function_inventory.json (sub_). */
#define SF_TITLE_SHORT_A_ADDRESS 0x8014A814u        /* authored view */
#define SF_TITLE_SHORT_B_ADDRESS 0x8014A816u        /* authored view */
#define SF_TITLE_CARD_SUCCESS_ADDRESS 0x8014A8F4u
#define SF_TITLE_CARD_FAILED_ADDRESS 0x8014A8F8u
#define SF_TITLE_MODE_ADDRESS 0x8014A8B0u
#define SF_TITLE_WINDOW_ADDRESS 0x8014A768u         /* authored view */
#define SF_TITLE_BUSY_FLAG_ADDRESS 0x80141A20u      /* authored view */
#define SF_TITLE_MENU_TABLE_ADDRESS 0x80146848u     /* authored view */

#ifdef SF_PS1_MATCHING
/* PS1-matching bindings only; host/port adapters for these callees are pending. */
extern sint16 TitleShortA;
extern sint16 TitleShortB;
extern uint32 mCardSuccessCallback;
extern uint32 mCardFailedCallback;
extern sint32 mTitleMode;
extern uint8 TitleWindow;
extern uint8 TitleBusyFlag;
extern uint8 TitleMenuTable[];
void sub_801486A8(void);
void SysStatePop(void);
void EGSDisplayFadeClear(void);
void sub_80147A70(void);
void sub_8014785C(void);
void sub_80016568(void *window);
void sub_80147C34(void *table, sint32 count, sint32 selection, void (*callback)(void));
void sf_sub_801486A8(void);
void sf_SysStatePop(void);
void sf_EGSDisplayFadeClear(void);
void sf_sub_80147A70(void);
void sf_sub_8014785C(void);
void sf_sub_80016568(uint32 window);
void sf_sub_80147C34(uint32 table, sint32 count, sint32 selection, void (*callback)(void));
/* Guest address values as link-time symbols so PS1 code keeps %hi/%lo forms. */
#define SF_TITLE_WINDOW_GUEST ((uint32)&TitleWindow)
#define SF_TITLE_MENU_TABLE_GUEST ((uint32)TitleMenuTable)
#else
#define SF_TITLE_WINDOW_GUEST SF_TITLE_WINDOW_ADDRESS
#define SF_TITLE_MENU_TABLE_GUEST SF_TITLE_MENU_TABLE_ADDRESS
#endif

#ifndef SF_PROTOTYPE_19981111
SF_API void TitleResetState(void);
SF_API void TitleShutdown(void);
SF_API void TitleEnterMode8(sint32 enable);
SF_API void TitlePopMode(void);
SF_API void TitleLoadWindow(void);
SF_API void TitlePopModeUnlessBusy(void);
SF_API void TitleSetMode10(void);
SF_API void TitleQueueMode10(void);
SF_API void sf_TitleResetState(void);
SF_API void sf_TitleShutdown(void);
SF_API void sf_TitleEnterMode8(sint32 enable);
SF_API void sf_TitlePopMode(void);
SF_API void sf_TitleLoadWindow(void);
SF_API void sf_TitlePopModeUnlessBusy(void);
SF_API void sf_TitleSetMode10(void);
SF_API void sf_TitleQueueMode10(void);
#endif
#endif
