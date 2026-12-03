#include "sf/recovered.h"

#ifndef SF_PS1_MATCHING
static void sf_ui_direction_copy44(SfUiDirectionSprite *output, const SfUiDirectionSprite *input)
{
    uint32_t block;
    volatile uint32_t *destination = output->word;
    const volatile uint32_t *source = input->word;
    for (block = 0; block < 8; block += 4) {
        uint32_t a = source[block], b = source[block+1];
        uint32_t c = source[block+2], d = source[block+3];
        destination[block] = a;
        destination[block+1] = b;
        destination[block+2] = c;
        destination[block+3] = d;
    }
    {
        uint32_t a = source[8], b = source[9], c = source[10];
        destination[8] = a;
        destination[9] = b;
        destination[10] = c;
    }
}
#endif

void iSetupDirectionSprites(int32_t mode)
{
#ifndef SF_PROTOTYPE_19981111
    static const char filename[16] = "s/intrface.c";
#endif
    int32_t x, y, i;
#ifndef SF_PS1_MATCHING
    SfUiDirectionSprite *source, *sprites, *record;
    uint32_t link;
#endif
    switch (mode) {
    case 2:
        y = sf_ui_direction_view.y + sf_ui_direction_view.height + 25;
        x = sf_ui_direction_view.x - 27;
        break;
    case 3:
        y = -60;
        x = 150;
        break;
    default:
        return;
    }
    sf_ui_direction_first = (SfUiDirectionSprite *)sf_ui_allocate(5);
#ifndef SF_PROTOTYPE_19981111
    if (sf_ui_direction_first == NULL)
        sf_ui_assert(1, NULL, filename, SF_INTRFACE_LINE(3149));
#endif
#ifdef SF_PS1_MATCHING
    sf_ui_direction_first[0] = sf_ui_direction_first[4] = *(const SfUiDirectionSprite *)sf_ui_sprite_get(53);
    sf_ui_direction_first[1] = sf_ui_direction_first[3] = *(const SfUiDirectionSprite *)sf_ui_sprite_get(52);
    sf_ui_direction_first[2] = *(const SfUiDirectionSprite *)sf_ui_sprite_get(51);
#else
    source = (SfUiDirectionSprite *)sf_ui_sprite_get(53);
    sprites = sf_ui_direction_first;
    sf_ui_direction_copy44(sprites+4, source);
    sf_ui_direction_copy44(sprites, sprites+4);
    source = (SfUiDirectionSprite *)sf_ui_sprite_get(52);
    sprites = sf_ui_direction_first;
    sf_ui_direction_copy44(sprites+3, source);
    sf_ui_direction_copy44(sprites+1, sprites+3);
    source = (SfUiDirectionSprite *)sf_ui_sprite_get(51);
    sprites = sf_ui_direction_first;
    sf_ui_direction_copy44(sprites+2, source);
#endif
    for (i = 0; i < 5; ++i) {
#ifdef SF_PS1_MATCHING
        sf_ui_direction_first[i].field.link = sf_ui_list_add(sf_ui_window + 144, &sf_ui_direction_first[i]);
        sf_ui_direction_first[i].field.x = (int16_t)x;
#else
        link = sf_ui_list_add(sf_ui_window + 144, &sf_ui_direction_first[i]);
        record = &sf_ui_direction_first[i];
        record->field.link = link;
        record->field.x = (int16_t)x;
#endif
    }
    for (i = 0; i < 8; ++i) {
#ifdef SF_PS1_MATCHING
        sf_ui_direction_second[i].field.link = sf_ui_list_add(sf_ui_window + 144, &sf_ui_direction_second[i]);
        sf_ui_direction_second[i].field.y = (int16_t)y;
#else
        link = sf_ui_list_add(sf_ui_window + 144, &sf_ui_direction_second[i]);
        record = &sf_ui_direction_second[i];
        record->field.link = link;
        record->field.y = (int16_t)y;
#endif
    }
}
