#include "game_draft.h"

sint32 sf_EGSTextureSetSpriteDimensions(uint32 sprite, uint32 width, uint32 height)
{
    FUNCTION_MARKER(0x800DE2BCu, "SCUS_942.40");
    if (sprite == 0u)
        return 0x16;
    *SF_DRAFT_PTR(uint16, sprite + 8u) = (uint16)width;
    *SF_DRAFT_PTR(uint16, sprite + 10u) = (uint16)height;
    return 0;
}
