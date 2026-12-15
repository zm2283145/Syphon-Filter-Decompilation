/* SF1 unit: sprite_creation part 1 of 2 */
#include "sf/recovered.h"

uint32_t SpriteInitTextureRam(uint32_t archive,uint32_t name,SfSpriteRecord44 *output)
{
    uint8_t found=sf_create_hog_block(archive,name,output)==0;
    if (found==1) {
        if (EGSTextureCreate(output)!=0)
            found=0;
    }
    return found;
}

uint32_t SpriteCreateFootFx(uint32_t archive)
{
    SpriteInitTextureRam(archive,sf_footfx_first_name,&sf_footfx_textures[0]);
    return SpriteInitTextureRam(archive,sf_footfx_second_name,&sf_footfx_textures[1]);
}


/* SF1 unit: multi_sprite */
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

/* SF1 unit: demo_map_matches part 12 of 270 */
/* 0x80039A28: SpriteRecenterMulti (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). Sums each member sprite's EGSTextureGetSpriteXY position relative to sf_multi_origin into the multi-sprite x/y, then divides both by the member count. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void SpriteRecenterMulti(SfSpriteMulti *multi)
{
    SfMultiRecord44 *sprites;
    SfMultiXY position;
    int32_t i;

    for (i = 0; i < multi->count; i++) {
        sprites = (SfMultiRecord44 *)(uintptr_t)multi->sprites;
        EGSTextureGetSpriteXY(&sprites[i], &position);
        multi->x += position.x - sf_multi_origin.x;
        multi->y += position.y - sf_multi_origin.y;
    }
    multi->x /= multi->count;
    multi->y /= multi->count;
}
#endif


/* SF1 unit: counterpart_matches part 40 of 127 */
/* 0x80039CF4: SpriteSetupInterface (prototype MAP name). Loads the 64 interface sprite textures, creates their sprites, applies
   the interface tint and sets transparency (opaque for slots 44-58). */
uint8_t SpriteSetupInterface(uint32_t archive)
{
    typedef struct { uint8_t r, g, b, pad; } SfSpriteRgb;
    extern uint32_t SfSpriteInterfaceNames[64];
    extern SfSpriteRgb SfSpriteInterfaceColor;
    extern void InterfaceHealthMeterTexture(uint8_t *texture);
    SfSpriteRecord44 texture;
    SfSpriteRgb color;
    uint8_t *sprite;
    uint8_t ok;
    int32_t i;

    for (i = 0; i < 64; i++) {
        ok = SpriteInitTextureRam(archive, SfSpriteInterfaceNames[i], &texture);
        if (ok) {
            if (EGSTextureLoad((uint8_t *)&texture) != 0)
                ok = 0;
            sprite = (uint8_t *)&sf_sprite_templates[i];
            if (EGSTextureCreateSprite((uint8_t *)&texture, sprite, 128, 128, 0, 0) != 0)
                ok = 0;
            color = SfSpriteInterfaceColor;
            sprite[20] = color.r;
            sprite[21] = color.g;
            sprite[22] = color.b;
            if (i == 0)
                InterfaceHealthMeterTexture((uint8_t *)&texture);
            if (i >= 44 && i < 59)
                EGSTextureSetSpriteTransparency((SfSprite *)sprite, 0);
            else
                EGSTextureSetSpriteTransparency((SfSprite *)sprite, 4);
        }
    }
    return ok;
}


/* SF1 unit: main_a_retail part 89 of 278 */
/* SetupMultiTextures: retail 0x80039E38, 296 bytes; prototype 0x8003A510 (SIPHON.MAP). */
uint8_t SetupMultiTextures(void * archive, int16_t count, void * list)
{
    typedef struct TextureSet { int16_t count; int16_t pad; uint8_t **names; SfSpriteRecord44 *sprites; } TextureSet;
    TextureSet *set = (TextureSet *)list;
    uint8_t ok = 1;
    int32_t i, j, n;
    for (j = 0; j < count; j++) {
        n = set[j].count;
        for (i = 0; i < n; i++) {
            TextureSet *entry = &set[j];
            if (*entry->names[i] != 0) {
                ok = (uint8_t)SpriteInitTextureRam((uint32_t)(uintptr_t)archive, (uint32_t)(uintptr_t)entry->names[i], &entry->sprites[i]);
                if (ok) {
                    if (EGSTextureLoad((uint8_t *)&entry->sprites[i]))
                        ok = 0;
                }
            }
        }
    }
    return ok;
}


/* SF1 unit: sprite_helpers */
#include "sf/recovered.h"

SfSpriteRecord44 *SpriteGet(uint32_t sprite)
{
#ifdef SF_PS1_MATCHING
    return &sf_sprite_templates[sprite];
#else
    /* PS1 word arithmetic wraps before adding the externally bound base.
     * The native view is a pointer identity; out-of-range IDs are not read. */
    return (SfSpriteRecord44 *)((uintptr_t)sf_sprite_templates + (uint32_t)(44u * sprite));
#endif
}

SfSpriteRecord44 *SpriteGetTemporary(int32_t count)
{
    int32_t i, j;
    for (i = 0; i + count < 42; i += sf_sprite_temporary_lengths[i]) {
        if (sf_sprite_temporary_lengths[i] <= 0) {
            for (j = i; sf_sprite_temporary_lengths[j] < 0 && j < i + count; ++j)
                ;
            if (j == i + count)
                break;
            i = j;
        }
    }
    if (i + count > 42)
        return NULL;
    sf_sprite_temporary_lengths[i] = count;
    for (j = i + 1; j < i + count; ++j)
#ifdef SF_PS1_MATCHING
        sf_sprite_temporary_lengths[j] = 0;
#else
        *((volatile int32_t *)sf_sprite_temporary_lengths + j) = 0;
#endif
    return &sf_sprite_temporary[i];
}



SfSpriteRecord44 *BulletTextureGet(uint32_t type)
{
    uint32_t index;
    SfSpriteRecord44 *result;
    if (type<26u)
        index=sf_bullet_texture_ids[type];
    else
        index=2;
    if (index!=0) {
#ifdef SF_PS1_MATCHING
        result=&sf_bullet_textures[index];
#else
        result=(SfSpriteRecord44 *)((uintptr_t)sf_bullet_textures+(uint32_t)(44u*index));
#endif
    } else {
        result=NULL;
    }
    return result;
}

SfSpriteRecord44 *SpriteFootFxTextureGet(uint32_t index)
{
#ifdef SF_PS1_MATCHING
    return &sf_footfx_textures[index];
#else
    return (SfSpriteRecord44 *)((uintptr_t)sf_footfx_textures+(uint32_t)(44u*index));
#endif
}

void SpriteInitTemporary(void)
{
    int32_t i=0;
    int32_t available=-1;
    int32_t *length=sf_sprite_temporary_lengths;
    do {
        sf_sprite_temporary[i].word[10]=0;
        *length++=available;
    } while (++i<42);
}

int32_t SpriteDisposeTemporary(SfSpriteRecord44 *sprite)
{
    int32_t index;
    int32_t count;
    int32_t result=0;
#ifdef SF_PS1_MATCHING
    index=(int32_t)(sprite-sf_sprite_temporary);
#else
    /* PS1 exact pointer-difference arithmetic, including malformed addresses. */
    index=(int32_t)((uint32_t)((uintptr_t)sprite-(uintptr_t)sf_sprite_temporary)*0xba2e8ba3u)>>2;
#endif
    if ((uint32_t)index>=42u)
        return 2;
    if (sf_sprite_temporary_lengths[index]<=0)
        return 3;
    count=1;
    if (count<sf_sprite_temporary_lengths[index]) {
        do {
            if (sf_sprite_temporary_lengths[count+index]!=0) {
                goto invalid;
            }
            sf_sprite_temporary_lengths[count+index]=-1;
            ++count;
        } while (count<sf_sprite_temporary_lengths[index]);
    }
    if (sf_sprite_temporary_lengths[count+index]==0)
        goto released;
invalid:
    result=3;
released:
    sf_sprite_temporary_lengths[index]=-1;
    return result;
}

