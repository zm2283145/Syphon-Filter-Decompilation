/* Parameter-window forwarding does not verify SDK or archive implementation. */
#include "game_draft.h"
#include "sf/recovered.h"
void *sf_create_pointer(uintptr_t address)
{
    uint32_t word,base;
    if (address>0xffffffffu)return (void *)address;
    word=(uint32_t)address;
    if (word<0x00200000u)word|=0x80000000u;
#ifdef SF_PROTOTYPE_19981111
    base=0x80116C58u;
#else
    base=0x8011AAD0u;
#endif
    if (word>=base && word-base<88u)
        return (uint8_t *)(void *)sf_footfx_textures+(word-base);
    return sf_draft_guest_ptr(word);
}
static uint32 sf_create_argument_address(const void *pointer)
{
    uintptr_t address=(uintptr_t)pointer;
    uint32 word,base;
    if (address>0xffffffffu)return sf_draft_guest_address(pointer);
    word=(uint32)address;
    if (word<0x00200000u)word|=0x80000000u;
#ifdef SF_PROTOTYPE_19981111
    base=0x80116C58u;
#else
    base=0x8011AAD0u;
#endif
    if (word>=base && word-base<88u)
        return sf_draft_guest_address(sf_create_pointer(word));
    return (uint32)address;
}
uint32_t sf_create_hog_block(uint32_t archive,uint32_t name,SfSpriteRecord44 *output)
{
    return (uint32_t)sf_texture_hog_get_block_by_name_guest((sint32)archive,(sint32)name,sf_create_argument_address(output));
}
void sf_create_tim_info(uint32_t *data,uint32_t *output)
{
    (void)sf_GsGetTimInfo(sf_create_argument_address(data),sf_create_argument_address(output));
}
