#ifndef SF_OVERLAY_LEVSPEC_H
#define SF_OVERLAY_LEVSPEC_H
#include "sf/recovered.h"
#include "sf/upstream_reuse_context.h"

/* Prototype SIPHON.MAP main-data message words. */
/* Authored names: LEVSPEC static data words have no prototype MAP symbol. */

#ifdef SF_PS1_MATCHING
extern sint32 gElectronicallyLockedMsg;
extern sint32 gLockCodeRequiredMsg;
extern sint32 sf_levspec_selected_word;
extern sint32 sf_levspec_default_word;
#else
#define gElectronicallyLockedMsg (*(volatile sint32 *)sf_draft_guest_ptr(0x80116300u))
#define gLockCodeRequiredMsg (*(volatile sint32 *)sf_draft_guest_ptr(0x80116304u))
#define sf_levspec_selected_word (*(volatile sint32 *)sf_draft_guest_ptr(0x801475FCu))
#define sf_levspec_default_word (*(volatile sint32 *)sf_draft_guest_ptr(0x80147600u))
#endif

#ifndef SF_PROTOTYPE_19981111
SF_API sint32 LevspecLockedMessage(sint32 object, sint16 code);
SF_API sint32 LevspecSelectWord(sint32 object, sint16 code);
SF_API sint32 sf_LevspecLockedMessage(sint32 object, sint16 code);
SF_API sint32 sf_LevspecSelectWord(sint32 object, sint16 code);
#endif
#endif
