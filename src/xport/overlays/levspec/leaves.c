/* Authored LEVSPEC overlay grouping; original translation units/types unknown. */
#include "sf/overlay_levspec.h"

/* Authored name; prototype static helper has no MAP symbol. */
sint32 sf_LevspecLockedMessage(sint32 object, sint16 code)
{
    sint32 msg;
    (void)object;
    if (code == 10)
        msg = gElectronicallyLockedMsg;
    else
        msg = gLockCodeRequiredMsg;
    return msg;
}

/* Authored name; prototype static helper has no MAP symbol. */
sint32 sf_LevspecSelectWord(sint32 object, sint16 code)
{
    sint32 word;
    (void)object;
    if (code == 3)
        word = sf_levspec_selected_word;
    else
        word = sf_levspec_default_word;
    return word;
}
