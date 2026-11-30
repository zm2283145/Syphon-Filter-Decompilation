/* Isolated host contracts, not production algorithms or exception handlers. */
#include "game_draft.h"
#include "sf/recovered.h"
/* Authored backing only: original global extent and neighboring values unknown. */
_Alignas(4) uint8_t sf_multi_origin_storage[0x80];
typedef uint32_t (*SfMultiHook)(uint32_t,uintptr_t,uintptr_t);
static SfMultiHook multi_hook;
static uint32_t multi_errors;
void sf_test_multi_set_hook(SfMultiHook hook){multi_hook=hook;multi_errors=0;}
uint32_t sf_test_multi_errors(void){return multi_errors;}
uintptr_t sf_test_multi_origin_address(void){return (uintptr_t)&sf_multi_origin;}
static uint32_t invoke(uint32_t kind,uintptr_t a,uintptr_t b)
{
    if (multi_hook==NULL){++multi_errors;return 0;}
    return multi_hook(kind,a,b);
}
uint32_t sf_multi_get_xy(SfMultiRecord44 *sprite,SfMultiXY *output)
{
#ifdef SF_REAL_SPRITE_XY_TEST
    return EGSTextureGetSpriteXY(sprite,output);
#else
    return invoke(1,(uintptr_t)sprite,(uintptr_t)output);
#endif
}
uint32_t sf_multi_list_add(uint32_t *head,SfMultiRecord44 *sprite)
{return invoke(2,(uintptr_t)head,(uintptr_t)sprite);}
void sf_multi_zero_count_trap(void)
{
#ifdef SF_PROTOTYPE_19981111
    (void)invoke(3,0x80039E4Cu,0x80039F30u);
#else
    (void)invoke(3,0x80039778u,0x80039820u);
#endif
}
uint32 sf_multi_get_xy_guest(uint32 sprite,uint32 output)
{
#ifdef SF_REAL_SPRITE_XY_TEST
    return sf_EGSTextureGetSpriteXY(sprite,output);
#else
    return invoke(0x101u,(uintptr_t)SF_DRAFT_PTR(void,sprite),(uintptr_t)SF_DRAFT_PTR(void,output));
#endif
}
uint32 sf_multi_list_add_guest(uint32 head,uint32 sprite)
{return invoke(0x102u,(uintptr_t)SF_DRAFT_PTR(void,head),(uintptr_t)SF_DRAFT_PTR(void,sprite));}
void sf_multi_arithmetic_trap_guest(uint32 owner,uint32 site)
{(void)invoke(0x103u,owner,site);}
