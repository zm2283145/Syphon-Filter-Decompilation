#include "sf/recovered.h"
int32_t CobjAddCollisionBoxGobj(SfCollisionBoxOwner12 *owner,uint32_t unused_1,uint32_t unused_2,uint8_t enable_bit_1,uint8_t enable_bit_2)
{
    (void)unused_1;
    (void)unused_2;
    if(enable_bit_1)SF_COBJ_FLAGS(owner)->flags_0b|=2u;
    if(enable_bit_2)SF_COBJ_FLAGS(owner)->flags_0b|=4u;
    return 1;
}
int32_t CobjRemoveCollisionBoxGobj(SfCollisionBoxOwner12 *owner)
{
    SF_COBJ_FLAGS(owner)->flags_0b&=0xf9u;
    return 1;
}
