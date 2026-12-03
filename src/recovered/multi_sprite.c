#include "sf/recovered.h"

#ifndef SF_PROTOTYPE_19981111
void SpriteSuperSetXY(SfMultiRecord44 *sprites, int32_t count, uint32_t x, uint32_t y)
{
    if (count == 2) {
        SF_SUPER_SPRITE(sprites,0).field.x = (int16_t)(x - (SF_SUPER_WIDTH(sprites,0) >> 1));
        SF_SUPER_SPRITE(sprites,1).field.x = (int16_t)(x + (SF_SUPER_WIDTH(sprites,1) >> 1));
        SF_SUPER_SPRITE(sprites,0).field.y = (int16_t)y;
        SF_SUPER_SPRITE(sprites,1).field.y = (int16_t)y;
    } else if (count == 3) {
        uint32_t center_half_width = SF_SUPER_WIDTH(sprites,1) >> 1;
        SF_SUPER_SPRITE(sprites,0).field.x = (int16_t)(x - (SF_SUPER_WIDTH(sprites,0) >> 1) - center_half_width);
        SF_SUPER_SPRITE(sprites,2).field.x = (int16_t)(x + (SF_SUPER_WIDTH(sprites,2) >> 1) + center_half_width);
        SF_SUPER_SPRITE(sprites,0).field.y = (int16_t)y;
        SF_SUPER_SPRITE(sprites,1).field.x = (int16_t)x;
        SF_SUPER_SPRITE(sprites,1).field.y = (int16_t)y;
        SF_SUPER_SPRITE(sprites,2).field.y = (int16_t)y;
    } else if (count == 1) {
        SF_SUPER_SPRITE(sprites,0).field.x = (int16_t)x;
        SF_SUPER_SPRITE(sprites,0).field.y = (int16_t)y;
    } else if (count == 4) {
        SF_SUPER_SPRITE(sprites,0).field.x = (int16_t)(x - (SF_SUPER_WIDTH(sprites,0) >> 1) - SF_SUPER_WIDTH(sprites,1));
        SF_SUPER_SPRITE(sprites,1).field.x = (int16_t)(x - (SF_SUPER_WIDTH(sprites,1) >> 1));
        SF_SUPER_SPRITE(sprites,2).field.x = (int16_t)(x + (SF_SUPER_WIDTH(sprites,2) >> 1));
        SF_SUPER_SPRITE(sprites,3).field.x = (int16_t)(x + (SF_SUPER_WIDTH(sprites,3) >> 1) + SF_SUPER_WIDTH(sprites,2));
        SF_SUPER_SPRITE(sprites,0).field.y = (int16_t)y;
        SF_SUPER_SPRITE(sprites,1).field.y = (int16_t)y;
        SF_SUPER_SPRITE(sprites,2).field.y = (int16_t)y;
        SF_SUPER_SPRITE(sprites,3).field.y = (int16_t)y;
    } else if (count == 5) {
        SF_SUPER_SPRITE(sprites,0).field.x = (int16_t)(x - (SF_SUPER_WIDTH(sprites,0) >> 1) - SF_SUPER_WIDTH(sprites,1) - (SF_SUPER_WIDTH(sprites,2) >> 1));
        SF_SUPER_SPRITE(sprites,1).field.x = (int16_t)(x - (SF_SUPER_WIDTH(sprites,1) >> 1) - (SF_SUPER_WIDTH(sprites,2) >> 1));
        SF_SUPER_SPRITE(sprites,3).field.x = (int16_t)(x + (SF_SUPER_WIDTH(sprites,3) >> 1) + (SF_SUPER_WIDTH(sprites,2) >> 1));
        SF_SUPER_SPRITE(sprites,4).field.x = (int16_t)(x + (SF_SUPER_WIDTH(sprites,2) >> 1) + SF_SUPER_WIDTH(sprites,3) + (SF_SUPER_WIDTH(sprites,4) >> 1));
        SF_SUPER_SPRITE(sprites,0).field.y = (int16_t)y;
        SF_SUPER_SPRITE(sprites,1).field.y = (int16_t)y;
        SF_SUPER_SPRITE(sprites,2).field.x = (int16_t)x;
        SF_SUPER_SPRITE(sprites,2).field.y = (int16_t)y;
        SF_SUPER_SPRITE(sprites,3).field.y = (int16_t)y;
        SF_SUPER_SPRITE(sprites,4).field.y = (int16_t)y;
    }
}
#endif

void SpriteCreateMulti(SfSpriteMulti *multi,int32_t count,SfMultiRecord44 *sprites)
{
    SfMultiXY position;
    SfMultiCounter j=(SfMultiCounter)count;
#ifdef SF_PROTOTYPE_19981111
    SfMultiCounter i=(SfMultiCounter)count;
    SfMultiRecord44 *cursor=sprites;
#endif
    SF_MULTI_ACCESS(multi)->y=0;
    SF_MULTI_ACCESS(multi)->x=0;
#ifdef SF_PROTOTYPE_19981111
    SF_MULTI_ACCESS(multi)->head=0;
    for (--i;i!=(SfMultiCounter)-1;--i)
        sf_multi_list_add(&multi->head,cursor++);
#else
    SF_MULTI_ACCESS(multi)->sprites=(uint32_t)(uintptr_t)sprites;
    SF_MULTI_ACCESS(multi)->count=count;
#endif
    for (--j;j!=(SfMultiCounter)-1;--j) {
        sf_multi_get_xy(sprites++,&position);
        SF_MULTI_ACCESS(multi)->x+=position.x-sf_multi_origin.x;
        SF_MULTI_ACCESS(multi)->y+=position.y-sf_multi_origin.y;
    }
#ifndef SF_PS1_MATCHING
    if (count==0) {
        sf_multi_zero_count_trap();
        return;
    }
#endif
    SF_MULTI_ACCESS(multi)->x=(int16_t)(SF_MULTI_ACCESS(multi)->x/count);
    SF_MULTI_ACCESS(multi)->y=(int16_t)(SF_MULTI_ACCESS(multi)->y/count);
}

void SpriteSetMultiXY(SfSpriteMulti *multi,int32_t x,int32_t y)
{
    SfMultiDelta delta_x=(SfMultiDelta)x-(SfMultiDelta)SF_MULTI_ACCESS(multi)->x;
    SfMultiDelta delta_y=(SfMultiDelta)y-(SfMultiDelta)SF_MULTI_ACCESS(multi)->y;
#ifdef SF_PROTOTYPE_19981111
    SfMultiNode32 *node=(SfMultiNode32 *)(uintptr_t)SF_MULTI_ACCESS(multi)->head;
    while (node!=NULL) {
        SfMultiRecord44 *sprite=(SfMultiRecord44 *)(uintptr_t)SF_MULTI_NODE(node)->data;
        SF_MULTI_SPRITE(sprite)->field.x=(int16_t)(SF_MULTI_SPRITE(sprite)->field.x+delta_x);
        SF_MULTI_SPRITE(sprite)->field.y=(int16_t)(SF_MULTI_SPRITE(sprite)->field.y+delta_y);
        node=(SfMultiNode32 *)(uintptr_t)SF_MULTI_NODE(node)->next;
    }
#else
    int32_t i;
    for (i=0;i<SF_MULTI_ACCESS(multi)->count;++i) {
        SfMultiRecord44 *sprite=(SfMultiRecord44 *)(uintptr_t)SF_MULTI_ACCESS(multi)->sprites+i;
        SF_MULTI_SPRITE(sprite)->field.x=(int16_t)(SF_MULTI_SPRITE(sprite)->field.x+delta_x);
        SF_MULTI_SPRITE(sprite)->field.y=(int16_t)(SF_MULTI_SPRITE(sprite)->field.y+delta_y);
    }
#endif
    SF_MULTI_ACCESS(multi)->x=(int16_t)x;
    SF_MULTI_ACCESS(multi)->y=(int16_t)y;
}

void SpriteShowMulti(uint32_t window,SfSpriteMulti *multi)
{
#ifdef SF_PROTOTYPE_19981111
    SfMultiNode32 *node=(SfMultiNode32 *)(uintptr_t)SF_MULTI_ACCESS(multi)->head;
    while (node!=NULL) {
        SfMultiRecord44 *sprite=(SfMultiRecord44 *)(uintptr_t)SF_MULTI_NODE(node)->data;
        SF_MULTI_SPRITE(sprite)->field.link=sf_multi_list_add((uint32_t *)(uintptr_t)(window+144u),sprite);
        node=(SfMultiNode32 *)(uintptr_t)SF_MULTI_NODE(node)->next;
    }
#else
    int32_t i;
    for (i=0;i<SF_MULTI_ACCESS(multi)->count;++i) {
        SfMultiRecord44 *sprite=(SfMultiRecord44 *)(uintptr_t)SF_MULTI_ACCESS(multi)->sprites+i;
        SF_MULTI_SPRITE(sprite)->field.link=sf_multi_list_add((uint32_t *)(uintptr_t)(window+144u),sprite);
    }
#endif
}

void SpriteDestroyMulti(SfSpriteMulti *multi)
{
#ifdef SF_PROTOTYPE_19981111
    while (SF_TEXTURE_MULTI(multi)->head!=0)
        sf_texture_list_remove((uint32_t *)SF_TEXTURE_OFFSET(multi,4u),SF_TEXTURE_MULTI(multi)->head);
#else
    SF_TEXTURE_MULTI(multi)->count=0;
#endif
}

void SpriteHideMulti(uint32_t window,SfSpriteMulti *multi)
{
#ifdef SF_PROTOTYPE_19981111
    SfMultiNode32 *node=(SfMultiNode32 *)(uintptr_t)SF_TEXTURE_MULTI(multi)->head;
    while (node!=NULL) {
        sf_texture_delete_sprite(window,(SfMultiRecord44 *)(uintptr_t)SF_TEXTURE_NODE(node)->data);
        node=(SfMultiNode32 *)(uintptr_t)SF_TEXTURE_NODE(node)->next;
    }
#else
    int32_t i;
    for (i=0;i<SF_TEXTURE_MULTI(multi)->count;++i)
        sf_texture_delete_sprite(window,SF_TEXTURE_ELEMENT(SF_TEXTURE_MULTI(multi)->sprites,i));
#endif
}
