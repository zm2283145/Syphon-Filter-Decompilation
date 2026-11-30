#include "game_draft.h"

uint32 sf_SpriteGet(uint32 sprite)
{
    FUNCTION_MARKER(0x80039F60u,"SCUS_942.40");
#ifdef SF_PROTOTYPE_19981111
    return 0x80115760u + 44u * sprite;
#else
    return 0x801195D8u + 44u * sprite;
#endif
}

uint32 sf_SpriteGetTemporary(sint32 count)
{
    FUNCTION_MARKER(0x8003A090u,"SCUS_942.40");
    uint32 lengths, sprites, offset, end;
    sint32 i = 0, j, length;
#ifdef SF_PROTOTYPE_19981111
    lengths = 0x801173E8u;
    sprites = 0x80116CB0u;
#else
    lengths = 0x8011B260u;
    sprites = 0x8011AB28u;
#endif
    while ((sint32)((uint32)i + (uint32)count) < 42) {
        offset = lengths + 4u * (uint32)i;
        length = (sint32)*SF_DRAFT_PTR(uint32, offset);
        if (length <= 0) {
            j = i;
            if (length < 0) {
                end = (uint32)i + (uint32)count;
                while (j < (sint32)end) {
                    offset += 4u;
                    length = (sint32)*SF_DRAFT_PTR(uint32, offset);
                    j = (sint32)((uint32)j + 1u);
                    if (length >= 0)
                        break;
                }
            }
            if (j == (sint32)((uint32)i + (uint32)count))
                break;
            i = j;
        }
        length = (sint32)*SF_DRAFT_PTR(uint32, lengths + 4u * (uint32)i);
        i = (sint32)((uint32)i + (uint32)length);
    }
    end = (uint32)i + (uint32)count;
    if ((sint32)end > 42)
        return 0;
    *SF_DRAFT_PTR(uint32, lengths + 4u * (uint32)i) = (uint32)count;
    for (j = (sint32)((uint32)i + 1u); j < (sint32)end; j = (sint32)((uint32)j + 1u))
        *SF_DRAFT_PTR(uint32, lengths + 4u * (uint32)j) = 0;
    return sprites + 44u * (uint32)i;
}
