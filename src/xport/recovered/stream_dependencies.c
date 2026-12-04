/* Thin bindings; CdControlF remains an unverified driver dependency. */
#include "game_draft.h"
#include "sf/recovered.h"
uint32 sf_CdControlF(uint8 command,uint32 parameter);
void *sf_stream_native_pointer(uintptr_t address)
{
    uint32_t word;
    if (address>0xffffffffu)return (void *)address;
    word=(uint32_t)address;
    if (word<0x00200000u)word|=0x80000000u;
    return sf_draft_guest_ptr(word);
}
int32_t sf_stream_cd_control(uint32_t command,uint32_t parameter)
{
    return (int32_t)sf_CdControlF((uint8)command,parameter);
}
int32_t sfXAControlWithPosition(uint8_t mode, uint8_t *position)
{
    return sf_stream_cd_control(mode, sf_draft_guest_address(position));
}
#ifndef SF_STREAM_REMOVE_CONTRACT_TEST
void sf_stream_list_remove(uint32_t *head,uint32_t node)
{
    sf_EGSListRemove(sf_draft_guest_address(head),node);
}

void sf_stream_list_remove_guest(uint32 head,uint32 node)
{
    sf_EGSListRemove(head,node);
}
#endif
