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



uint32 sf_BulletTextureGet(uint32 type)
{
    FUNCTION_MARKER(0x80039F84u,"SCUS_942.40");
#ifdef SF_PROTOTYPE_19981111
    const uint32 ids=0x80105E44u,base=0x80116B50u;
#else
    const uint32 ids=0x8010C27Cu,base=0x8011A9C8u;
#endif
    uint32 index=type<26u ? SF_DRAFT_PTR(uint32,ids)[type] : 2u;
    return index!=0 ? base+44u*index : 0;
}

uint32 sf_SpriteFootFxTextureGet(uint32 index)
{
    FUNCTION_MARKER(0x8003A02Cu,"SCUS_942.40");
#ifdef SF_PROTOTYPE_19981111
    return 0x80116C58u+44u*index;
#else
    return 0x8011AAD0u+44u*index;
#endif
}

void sf_SpriteInitTemporary(void)
{
    FUNCTION_MARKER(0x8003A050u,"SCUS_942.40");
#ifdef SF_PROTOTYPE_19981111
    const uint32 pool=0x80116CB0u,table=0x801173E8u;
#else
    const uint32 pool=0x8011AB28u,table=0x8011B260u;
#endif
    uint32 i;
    for (i=0;i<42u;++i) {
        *SF_DRAFT_PTR(uint32,pool+44u*i+40u)=0;
        SF_DRAFT_PTR(sint32,table)[i]=-1;
    }
}

sint32 sf_SpriteDisposeTemporary(uint32 sprite)
{
    FUNCTION_MARKER(0x8003A1A8u,"SCUS_942.40");
#ifdef SF_PROTOTYPE_19981111
    const uint32 pool=0x80116CB0u,table=0x801173E8u;
#else
    const uint32 pool=0x8011AB28u,table=0x8011B260u;
#endif
    uint32 index=(uint32)((sint32)((sprite-pool)*0xba2e8ba3u)>>2),count;
    if (index>=42u)
        return 2;
    if (SF_DRAFT_PTR(sint32,table)[index]<=0)
        return 3;
    for (count=1u;(sint32)count<SF_DRAFT_PTR(sint32,table)[index];++count) {
        if (SF_DRAFT_PTR(sint32,table)[index+count]!=0)
            goto invalid;
        SF_DRAFT_PTR(sint32,table)[index+count]=-1;
    }
    if (SF_DRAFT_PTR(sint32,table)[index+count]!=0)
        goto invalid;
    SF_DRAFT_PTR(sint32,table)[index]=-1;
    return 0;
invalid:
    SF_DRAFT_PTR(sint32,table)[index]=-1;
    return 3;
}
