/* Isolated authored origin backing and arbitrary dependency contracts. */
#include "game_draft.h"
#include "sf/recovered.h"
static SfTextureHook texture_hook;
static uint32_t texture_errors;
void sf_test_texture_set_hook(SfTextureHook hook){texture_hook=hook;texture_errors=0;}
uint32_t sf_test_texture_errors(void){return texture_errors;}

void *sf_texture_pointer(uintptr_t address)
{
    uint32_t word,origin;
    if (address>0xffffffffu)return (void *)address;
    word=(uint32_t)address;
    if (word<0x00200000u)word|=0x80000000u;
#ifdef SF_PROTOTYPE_19981111
    origin=0x8012C7F8u;
#else
    origin=0x8012C7B0u;
#endif
    if (word>=origin-0x40u && word<origin+0x40u)
        return sf_multi_origin_storage+(word-(origin-0x40u));
    return sf_draft_guest_ptr(word);
}
static void invoke(uint32_t kind,uintptr_t a,uintptr_t b)
{
    if (texture_hook==NULL){++texture_errors;return;}
    (void)texture_hook(kind,a,b);
}
void sf_texture_list_remove(uint32_t *head,uint32_t node){invoke(1,(uintptr_t)head,node);}
void sf_texture_delete_sprite(uint32_t window,SfMultiRecord44 *sprite){invoke(2,window,(uintptr_t)sprite);}
void sf_texture_list_remove_guest(uint32 head,uint32 node){invoke(1,head,node);}
void sf_texture_delete_sprite_guest(uint32 window,uint32 sprite){invoke(2,window,sprite);}
