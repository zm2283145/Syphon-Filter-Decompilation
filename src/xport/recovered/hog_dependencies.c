/* Explicit string ABI forwarding, not a BIOS implementation claim. */
#include "game_draft.h"
#include "sf/recovered.h"
void *sf_hog_pointer(uintptr_t address)
{
    uint32_t word;
    if (address>0xffffffffu)return (void *)address;
    word=(uint32_t)address;
    if (word<0x00200000u)word|=0x80000000u;
    return sf_draft_guest_ptr(word);
}
int32_t sf_hog_compare(const char *name,const char *entry)
{
    return sf_strcmp(sf_draft_guest_address(name),sf_draft_guest_address(entry));
}
