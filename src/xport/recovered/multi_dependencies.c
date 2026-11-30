#include "game_draft.h"
/* Original SDK implementations remain explicit unverified boundaries. */
uint32 sf_multi_get_xy_guest(uint32 sprite,uint32 output)
{
    const uint32 args[2]={sprite,output};
#ifdef SF_PROTOTYPE_19981111
    return sf_draft_call(0x800D7EFCu,2,args);
#else
    return sf_draft_call(0x800DE2DCu,2,args);
#endif
}
uint32 sf_multi_list_add_guest(uint32 head,uint32 sprite)
{
    return sf_EGSListAdd(head,sprite);
}
void sf_multi_arithmetic_trap_guest(uint32 owner,uint32 site)
{
    sf_native_arithmetic_exception(owner,site);
}
