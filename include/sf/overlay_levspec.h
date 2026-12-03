#ifndef SF_OVERLAY_LEVSPEC_H
#define SF_OVERLAY_LEVSPEC_H
#include "sf/recovered.h"
#include "sf/upstream_reuse_context.h"

/* Prototype SIPHON.MAP main-data message words. */
extern sint32 gElectronicallyLockedMsg;
extern sint32 gLockCodeRequiredMsg;
/* Authored names: LEVSPEC static data words have no prototype MAP symbol. */
extern sint32 sf_levspec_selected_word;
extern sint32 sf_levspec_default_word;

#ifndef SF_PROTOTYPE_19981111
SF_API sint32 LevspecLockedMessage(sint32 object, sint16 code);
SF_API sint32 LevspecSelectWord(sint32 object, sint16 code);
SF_API sint32 sf_LevspecLockedMessage(sint32 object, sint16 code);
SF_API sint32 sf_LevspecSelectWord(sint32 object, sint16 code);
#endif
#endif
