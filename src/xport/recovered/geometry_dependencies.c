/* Typed production boundary to the existing, still-unverified SDK draft.
 * The separate host test provider supplies explicit scalar atan responses. */
#include "game_draft.h"

sint32 sf_ratan2(sint32 first, sint32 second)
{
    return sub_800EC124(first, second);
}
