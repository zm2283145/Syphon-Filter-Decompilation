/* Authored host views and conditional assertion response; no original pool. */
#include "game_draft.h"
#include "sf/recovered.h"
_Alignas(4) uint8_t sf_list_native_state_storage[0x100];
static SfListAssertHook assert_hook;
static uint32_t assert_errors;
void *sf_list_native_pointer(uintptr_t address)
{
    uint32_t word,state;
    if (address>0xffffffffu)return (void *)address;
    word=(uint32_t)address;
    if (word<0x00200000u)word|=0x80000000u;
#ifdef SF_PROTOTYPE_19981111
    state=0x8010FF38u;
#else
    state=0x801165F8u;
#endif
    if (word>=state-0x40u && word<state+0xc0u)
        return sf_list_native_state_storage+(word-(state-0x40u));
    return sf_draft_guest_ptr(word);
}
uintptr_t sf_test_list_state_address(void){return (uintptr_t)(sf_list_native_state_storage+0x40);}
uint32_t sf_test_list_assert_errors(void){return assert_errors;}
void sf_test_list_set_assert_hook(SfListAssertHook hook){assert_hook=hook;assert_errors=0;}
void sf_list_add_assert(uint8_t failed,const char *message,const char *filename,int32_t line)
{
    if (assert_hook==NULL){++assert_errors;return;}
    assert_hook(failed,(uintptr_t)message,(uintptr_t)filename,line);
}
void sf_list_add_assert_guest(uint32 failed,uint32 message,uint32 filename,sint32 line)
{
    if (assert_hook==NULL){++assert_errors;return;}
    assert_hook(failed,(uintptr_t)message,(uintptr_t)SF_DRAFT_PTR(char,filename),line);
}
