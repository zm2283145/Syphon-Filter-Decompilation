#include "game_draft.h"
/* Original SDK implementations remain explicit unverified boundaries. */
uint32 sf_multi_get_xy_guest(uint32 sprite,uint32 output)
{
    return sf_EGSTextureGetSpriteXY(sprite,output);
}
uint32 sf_multi_list_add_guest(uint32 head,uint32 sprite)
{
    return sf_EGSListAdd(head,sprite);
}
void sf_multi_arithmetic_trap_guest(uint32 owner,uint32 site)
{
    sf_native_arithmetic_exception(owner,site);
}
