#include "game_draft.h"
#include "sf/recovered.h"

/* Authored test views only. No original sprite or allocator data is embedded. */
SfSpriteRecord44 sf_sprite_templates[1];
SfSpriteRecord44 sf_sprite_temporary[42];
int32_t sf_sprite_temporary_lengths[43];

uintptr_t sf_test_sprite_global(uint32_t index)
{
    switch (index) {
    case 0: return (uintptr_t)sf_sprite_templates;
    case 1: return (uintptr_t)sf_sprite_temporary;
    default: return (uintptr_t)sf_sprite_temporary_lengths;
    }
}

/* Authored bounded sprite views; original assets and full extents stay external. */
uint32_t sf_bullet_texture_ids[26];
SfSpriteRecord44 sf_bullet_textures[1],sf_footfx_textures[2];
uintptr_t sf_test_sprite_followup_global(uint32_t index)
{
    switch(index){
    case 0:return (uintptr_t)sf_bullet_texture_ids;
    case 1:return (uintptr_t)sf_bullet_textures;
    case 2:return (uintptr_t)sf_footfx_textures;
    case 3:return (uintptr_t)sf_sprite_temporary;
    default:return (uintptr_t)sf_sprite_temporary_lengths;
    }
}
