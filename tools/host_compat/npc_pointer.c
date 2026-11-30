/* Host-only native test adapter; do not add this file to the port project. */
#include "game_draft.h"
void *sf_npc_pointer(uintptr_t address)
{
    uint32_t word;
    if (address>0xffffffffu)return (void *)address;
    word=(uint32_t)address;
    if (word<0x00200000u)word|=0x80000000u;
    return sf_draft_guest_ptr(word);
}
