#include "game_draft.h"

/* Existing retained US backend, not a byte-matched solver reconstruction. */
uint32 sf_math_linear3_provider(uint32 *coefficients, uint32 forwarded_word)
{
    return (uint32)sub_800DA628(
        sf_draft_guest_address(coefficients), forwarded_word);
}
