#include "game_draft.h"

void sf_SpriteCreateMulti(uint32 multi,sint32 count,uint32 sprites)
{
    FUNCTION_MARKER(0x80039778u,"SCUS_942.40");
    uint16 position[2];
    uint32 remaining, cursor, position_token;
    sint32 x,y;
#ifdef SF_PROTOTYPE_19981111
    const uint32 origin=0x8012C7F8u;
#else
    const uint32 origin=0x8012C7B0u;
#endif
    *SF_DRAFT_PTR(uint16,multi+2u)=0;
    *SF_DRAFT_PTR(uint16,multi)=0;
#ifdef SF_PROTOTYPE_19981111
    *SF_DRAFT_PTR(uint32,multi+4u)=0;
    cursor=sprites;
    for (remaining=(uint32)count;remaining!=0;--remaining) {
        (void)sf_multi_list_add_guest(multi+4u,cursor);
        cursor+=44u;
    }
#else
    *SF_DRAFT_PTR(uint32,multi+8u)=sprites;
    *SF_DRAFT_PTR(uint32,multi+4u)=(uint32)count;
#endif
    position_token=sf_draft_guest_address(position);
    cursor=sprites;
    for (remaining=(uint32)count;remaining!=0;--remaining) {
        (void)sf_multi_get_xy_guest(cursor,position_token);
        cursor+=44u;
        *SF_DRAFT_PTR(uint16,multi)=(uint16)(*SF_DRAFT_PTR(uint16,multi)+(uint32)position[0]-*SF_DRAFT_PTR(uint16,origin));
        *SF_DRAFT_PTR(uint16,multi+2u)=(uint16)(*SF_DRAFT_PTR(uint16,multi+2u)+(uint32)position[1]-*SF_DRAFT_PTR(uint16,origin+2u));
    }
    if (count==0) {
#ifdef SF_PROTOTYPE_19981111
        sf_multi_arithmetic_trap_guest(0x80039E4Cu,0x80039F30u);
#else
        sf_multi_arithmetic_trap_guest(0x80039778u,0x80039820u);
#endif
        return;
    }
    x=((sint32)(*SF_DRAFT_PTR(uint16,multi)^0x8000u)-32768)/count;
    y=((sint32)(*SF_DRAFT_PTR(uint16,multi+2u)^0x8000u)-32768)/count;
    *SF_DRAFT_PTR(uint16,multi)=(uint16)x;
    *SF_DRAFT_PTR(uint16,multi+2u)=(uint16)y;
}

void sf_SpriteSetMultiXY(uint32 multi,sint32 x,sint32 y)
{
    FUNCTION_MARKER(0x800398A8u,"SCUS_942.40");
    uint32 sprite;
    uint32 delta_x=(uint32)x-(uint32)((sint32)(*SF_DRAFT_PTR(uint16,multi)^0x8000u)-32768);
    uint32 delta_y=(uint32)y-(uint32)((sint32)(*SF_DRAFT_PTR(uint16,multi+2u)^0x8000u)-32768);
#ifdef SF_PROTOTYPE_19981111
    uint32 node=*SF_DRAFT_PTR(uint32,multi+4u);
    while (node!=0) {
        uint16 old_x,old_y;
        sprite=*SF_DRAFT_PTR(uint32,node);
        old_x=*SF_DRAFT_PTR(uint16,sprite+4u);
        old_y=*SF_DRAFT_PTR(uint16,sprite+6u);
        *SF_DRAFT_PTR(uint16,sprite+4u)=(uint16)(old_x+delta_x);
        *SF_DRAFT_PTR(uint16,sprite+6u)=(uint16)(old_y+delta_y);
        node=*SF_DRAFT_PTR(uint32,node+8u);
    }
#else
    sint32 i;
    for (i=0;i<(sint32)*SF_DRAFT_PTR(uint32,multi+4u);++i) {
        uint16 old_x,old_y;
        sprite=*SF_DRAFT_PTR(uint32,multi+8u)+44u*(uint32)i;
        old_x=*SF_DRAFT_PTR(uint16,sprite+4u);
        old_y=*SF_DRAFT_PTR(uint16,sprite+6u);
        *SF_DRAFT_PTR(uint16,sprite+4u)=(uint16)(old_x+delta_x);
        *SF_DRAFT_PTR(uint16,sprite+6u)=(uint16)(old_y+delta_y);
    }
#endif
    *SF_DRAFT_PTR(uint16,multi)=(uint16)x;
    *SF_DRAFT_PTR(uint16,multi+2u)=(uint16)y;
}

void sf_SpriteShowMulti(uint32 window,uint32 multi)
{
    FUNCTION_MARKER(0x80039920u,"SCUS_942.40");
#ifdef SF_PROTOTYPE_19981111
    uint32 node=*SF_DRAFT_PTR(uint32,multi+4u);
    while (node!=0) {
        uint32 sprite=*SF_DRAFT_PTR(uint32,node);
        uint32 link=sf_multi_list_add_guest(window+144u,sprite);
        *SF_DRAFT_PTR(uint32,sprite+40u)=link;
        node=*SF_DRAFT_PTR(uint32,node+8u);
    }
#else
    sint32 i;
    for (i=0;i<(sint32)*SF_DRAFT_PTR(uint32,multi+4u);++i) {
        uint32 sprite=*SF_DRAFT_PTR(uint32,multi+8u)+44u*(uint32)i;
        uint32 link=sf_multi_list_add_guest(window+144u,sprite);
        *SF_DRAFT_PTR(uint32,sprite+40u)=link;
    }
#endif
}

void sf_SpriteDestroyMulti(uint32 multi)
{
    FUNCTION_MARKER(0x800398A0u,"SCUS_942.40");
#define SF_DESTROY_RAM(a) ((uint32)(a)<0x00200000u ? ((uint32)(a)|0x80000000u) : (uint32)(a))
#define SF_DESTROY_WORD(a) (*SF_DRAFT_PTR(uint32,SF_DESTROY_RAM(a)))
#ifdef SF_PROTOTYPE_19981111
    while (SF_DESTROY_WORD(multi+4u)!=0)
        sf_texture_list_remove_guest(multi+4u,SF_DESTROY_WORD(multi+4u));
#else
    SF_DESTROY_WORD(multi+4u)=0;
#endif
#undef SF_DESTROY_WORD
#undef SF_DESTROY_RAM
}

void sf_SpriteHideMulti(uint32 window,uint32 multi)
{
    FUNCTION_MARKER(0x800399ACu,"SCUS_942.40");
#define SF_HIDE_RAM(a) ((uint32)(a)<0x00200000u ? ((uint32)(a)|0x80000000u) : (uint32)(a))
#define SF_HIDE_WORD(a) (*SF_DRAFT_PTR(uint32,SF_HIDE_RAM(a)))
#ifdef SF_PROTOTYPE_19981111
    uint32 node=SF_HIDE_WORD(multi+4u);
    while (node!=0) {
        sf_texture_delete_sprite_guest(window,SF_HIDE_WORD(node));
        node=SF_HIDE_WORD(node+8u);
    }
#else
    uint32 i;
    for (i=0;(sint32)i<(sint32)SF_HIDE_WORD(multi+4u);++i)
        sf_texture_delete_sprite_guest(window,SF_HIDE_WORD(multi+8u)+44u*i);
#endif
#undef SF_HIDE_WORD
#undef SF_HIDE_RAM
}
