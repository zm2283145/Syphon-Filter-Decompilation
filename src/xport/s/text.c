/* Confirmed path s/text.c; this function's placement uses name-prefix inference.
 * Function identity and behavior are checked separately against game code. */
#include "game_draft.h"

sint32 sf_TextComputeChecksum(uint32 text)
{
    uint32 checksum = 0;
    uint32 character;
    FUNCTION_MARKER(0x800865BCu, "SCUS_942.40");
    character = *SF_DRAFT_PTR(uint8, text);
    while (character != 0u) {
        checksum = character + checksum;
        ++text;
        character = *SF_DRAFT_PTR(uint8, text);
    }
    return (uint8)checksum;
}
