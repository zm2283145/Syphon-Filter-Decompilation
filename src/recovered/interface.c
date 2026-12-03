#include "sf/recovered.h"

void sub_80040328(uint32_t weapon)
{
#ifndef SF_PROTOTYPE_19981111
    static const char filename[16] = "s/intrface.c";
#endif
    int32_t i, j, count, x;
    uint32_t *destination, *source;
    const SfUiDescription *description;
    SfUiMulti *multi;
    for (i = 2; i != -1; --i)
        weapon = sf_ui_previous_id(weapon);
    for (i = 0, x = -294; i < 7; ++i, x += 98) {
        description = &sf_ui_descriptions[sf_ui_weapon_view[weapon << 5]];
        destination = sf_ui_allocate(6);
#ifndef SF_PROTOTYPE_19981111
        if (destination == NULL)
            sf_ui_assert(1, NULL, filename, SF_INTRFACE_LINE(2847));
#endif
        source = sf_ui_sprite_get(description->sprite_id);
#ifndef SF_PS1_MATCHING
        count = description->count;
#endif
        for (j = 0; j <
#ifdef SF_PS1_MATCHING
             description->count
#else
             count
#endif
             ; ++j) {
#ifdef SF_PS1_MATCHING
            ((SfUiSprite44 *)destination)[j] = ((const SfUiSprite44 *)source)[j];
#else
            uint32_t *output = destination + 11u*(uint32_t)j;
            const uint32_t *input = source + 11u*(uint32_t)j;
            uint32_t block;
            for (block = 0; block < 8; block += 4) {
                uint32_t a = input[block], b = input[block+1];
                uint32_t c = input[block+2], d = input[block+3];
                output[block] = a;
                output[block+1] = b;
                output[block+2] = c;
                output[block+3] = d;
            }
            {
                uint32_t a = input[8], b = input[9], c = input[10];
                output[8] = a;
                output[9] = b;
                output[10] = c;
            }
#endif
            destination[11u*(uint32_t)j + 9u] = 0;
            destination[11u*(uint32_t)j + 10u] = 0;
        }
        multi = &sf_ui_groups[i];
        sf_ui_multi_create(multi, j, destination);
        sf_ui_multi_show(sf_ui_window, multi);
        sf_ui_multi_set_xy(multi, x, -80);
        weapon = sf_ui_next_id(weapon);
    }
}
