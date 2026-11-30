#include "sf/recovered.h"

uint32_t SpriteInitTextureRam(uint32_t archive,uint32_t name,SfSpriteRecord44 *output)
{
    uint8_t found=sf_create_hog_block(archive,name,output)==0;
    if (found==1) {
        if (EGSTextureCreate(output)!=0)
            found=0;
    }
    return found;
}

uint32_t SpriteCreateFootFx(uint32_t archive)
{
    SpriteInitTextureRam(archive,sf_footfx_first_name,&sf_footfx_textures[0]);
    return SpriteInitTextureRam(archive,sf_footfx_second_name,&sf_footfx_textures[1]);
}

uint32_t EGSTextureCreate(SfSpriteRecord44 *texture)
{
    uint32_t *data=(uint32_t *)(uintptr_t)SF_CREATE_RECORD(texture)->word[0];
    uint32_t *info=SF_CREATE_INFO(texture);
    if (data==0 || SF_CREATE_WORD(data)[0]!=16)
        return 19;
    sf_create_tim_info(SF_CREATE_DATA_NEXT(data),info);
    SF_CREATE_RECORD(texture)->word[10]=0;
    SF_CREATE_BYTE(texture)[9]=0;
    SF_CREATE_BYTE(texture)[8]=0;
    return 0;
}
