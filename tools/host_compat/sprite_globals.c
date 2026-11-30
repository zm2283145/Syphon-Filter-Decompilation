#include "game_draft.h"
#include "sf/recovered.h"

/* Authored test views only. No original sprite or allocator data is embedded. */
SfSpriteRecord44 sf_sprite_templates[1];
SfSpriteRecord44 sf_sprite_temporary[42];
int32_t sf_sprite_temporary_lengths[42];

uintptr_t sf_test_sprite_global(uint32_t index)
{
    switch (index) {
    case 0: return (uintptr_t)sf_sprite_templates;
    case 1: return (uintptr_t)sf_sprite_temporary;
    default: return (uintptr_t)sf_sprite_temporary_lengths;
    }
}
