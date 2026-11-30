#include "game_draft.h"

uint32 sf_SpriteInitTextureRam(uint32 archive,uint32 name,uint32 output)
{
    FUNCTION_MARKER(0x80039718u,"SCUS_942.40");
    uint8 found=sf_texture_hog_get_block_by_name_guest((sint32)archive,(sint32)name,output)==0;
    if (found==1) {
        if (sf_EGSTextureCreate(output)!=0)
            found=0;
    }
    return found;
}

uint32 sf_SpriteCreateFootFx(uint32 archive)
{
    FUNCTION_MARKER(0x80039FDCu,"SCUS_942.40");
#ifdef SF_PROTOTYPE_19981111
    const uint32 names=0x8010F864u,textures=0x80116C58u;
#else
    const uint32 names=0x80115EF4u,textures=0x8011AAD0u;
#endif
    sf_SpriteInitTextureRam(archive,*SF_DRAFT_PTR(volatile uint32,names),textures);
    return sf_SpriteInitTextureRam(archive,*SF_DRAFT_PTR(volatile uint32,names+4u),textures+44u);
}
