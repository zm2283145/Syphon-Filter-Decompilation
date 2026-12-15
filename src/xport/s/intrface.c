#include "game_draft.h"


/* Authored adapter in directly evidenced original relative path s/intrface.c.
 * The first function name and all type/local names remain unavailable;
 * iSetupDirectionSprites is transferred from its named prototype counterpart. Dependencies retain
 * their observed address/argument contracts; their implementations are separate. */
sint32 sf_InterfaceBuildWeaponStrip(uint32 weapon)
{
    uint32 arguments[4];
    uint32 description, destination, source, multi, count, j, block;
    sint32 i, x;
#ifdef SF_PROTOTYPE_19981111
    const uint32 weapon_view = 0x80105F54u, descriptions = 0x80011BA0u;
    const uint32 groups = 0x80118A1Cu, group_stride = 8u;
    const uint32 gp = 0x8010F600u, window_slot = 0xCDCu;
    const uint32 previous_id = 0x800469F8u, next_id = 0x80046A84u;
    const uint32 allocate = 0x8003A768u, sprite_get = 0x8003A638u;
    const uint32 create = 0x80039E4Cu, show = 0x8003A060u, set_xy = 0x8003A008u;
#else
    const uint32 weapon_view = 0x8010C38Cu, descriptions = 0x80011B38u;
    const uint32 groups = 0x8011C8F0u, group_stride = 12u;
    const uint32 gp = 0x80115C68u, window_slot = 0xD30u;
    const uint32 previous_id = 0x800459F8u, next_id = 0x80045A84u;
    const uint32 allocate = 0x8003A090u, sprite_get = 0x80039F60u;
    const uint32 create = 0x80039778u, show = 0x80039920u, set_xy = 0x800398A8u;
#endif
    FUNCTION_MARKER(0x80040328u, "SCUS_942.40");
    for (i = 2; i != -1; --i) {
        arguments[0] = weapon;
        weapon = sf_draft_call(previous_id, 1u, arguments);
    }
    for (i = 0, x = -294; i < 7; ++i, x += 98) {
        description = descriptions + 2u * *SF_DRAFT_PTR(uint8, weapon_view + (weapon << 5));
        arguments[0] = 6u;
        destination = sf_draft_call(allocate, 1u, arguments);
#ifndef SF_PROTOTYPE_19981111
        if (destination == 0u) {
            arguments[0] = 1u;
            arguments[1] = 0u;
            arguments[2] = 0x80011CC4u;
            arguments[3] = 2847u;
            (void)sf_draft_call(0x800DDC34u, 4u, arguments);
        }
#endif
        arguments[0] = *SF_DRAFT_PTR(uint8, description);
        source = sf_draft_call(sprite_get, 1u, arguments);
        count = *SF_DRAFT_PTR(uint8, description + 1u);
        for (j = 0u; j < count; ++j) {
            uint32 output = destination + 44u*j;
            uint32 input = source + 44u*j;
            for (block = 0u; block < 32u; block += 16u) {
                uint32 a = *SF_DRAFT_PTR(uint32, input + block);
                uint32 b = *SF_DRAFT_PTR(uint32, input + block + 4u);
                uint32 c = *SF_DRAFT_PTR(uint32, input + block + 8u);
                uint32 d = *SF_DRAFT_PTR(uint32, input + block + 12u);
                *SF_DRAFT_PTR(uint32, output + block) = a;
                *SF_DRAFT_PTR(uint32, output + block + 4u) = b;
                *SF_DRAFT_PTR(uint32, output + block + 8u) = c;
                *SF_DRAFT_PTR(uint32, output + block + 12u) = d;
            }
            {
                uint32 a = *SF_DRAFT_PTR(uint32, input + 32u);
                uint32 b = *SF_DRAFT_PTR(uint32, input + 36u);
                uint32 c = *SF_DRAFT_PTR(uint32, input + 40u);
                *SF_DRAFT_PTR(uint32, output + 32u) = a;
                *SF_DRAFT_PTR(uint32, output + 36u) = b;
                *SF_DRAFT_PTR(uint32, output + 40u) = c;
            }
            *SF_DRAFT_PTR(uint32, output + 36u) = 0u;
            *SF_DRAFT_PTR(uint32, output + 40u) = 0u;
        }
        multi = groups + group_stride*(uint32)i;
        arguments[0] = multi;
        arguments[1] = j;
        arguments[2] = destination;
        (void)sf_draft_call(create, 3u, arguments);
        arguments[0] = *SF_DRAFT_PTR(uint32, gp + window_slot);
        arguments[1] = multi;
        (void)sf_draft_call(show, 2u, arguments);
        arguments[0] = multi;
        arguments[1] = (uint32)x;
        arguments[2] = (uint32)-80;
        (void)sf_draft_call(set_xy, 3u, arguments);
        arguments[0] = weapon;
        weapon = sf_draft_call(next_id, 1u, arguments);
    }
    return 0;
}


/* Directly attributed original file: s/intrface.c. Prototype MAP confirms
 * iSetupDirectionSprites at its exact separately bounded counterpart entry. */
sint32 sf_iSetupDirectionSprites(sint32 mode)
{
    FUNCTION_MARKER(0x80040BA8u, "SCUS_942.40");
    uint32 arguments[4], first_slot, second_slot, view, window_slot;
    uint32 allocate, sprite_get, list_add;
    uint32 base, source, output, input, block, copy, copies, i, link;
    sint32 x, y;
#ifdef SF_PROTOTYPE_19981111
    view = 0x8010F89Cu;
    first_slot = 0x8010F8B8u;
    second_slot = 0x8010F8BCu;
    window_slot = 0x801102DCu;
    allocate = 0x8003A768u;
    sprite_get = 0x8003A638u;
    list_add = 0x800D8200u;
#else
    view = 0x80115F2Cu;
    first_slot = 0x80115F48u;
    second_slot = 0x80115F4Cu;
    window_slot = 0x80116998u;
    allocate = 0x8003A090u;
    sprite_get = 0x80039F60u;
    list_add = 0x800DE5E0u;
#endif
    switch (mode) {
    case 2:
        y = *SF_DRAFT_PTR(sint16, view + 2u);
        y += *SF_DRAFT_PTR(sint16, view + 6u);
        x = *SF_DRAFT_PTR(sint16, view);
        y += 25;
        x -= 27;
        break;
    case 3:
        y = -60;
        x = 150;
        break;
    default:
        return 3;
    }
    arguments[0] = 5;
    base = sf_draft_call(allocate, 1, arguments);
    *SF_DRAFT_PTR(uint32, first_slot) = base;
#ifndef SF_PROTOTYPE_19981111
    if (base == 0) {
        arguments[0] = 1;
        arguments[1] = 0;
        arguments[2] = 0x80011CC4u;
        arguments[3] = 3149;
        (void)sf_draft_call(0x800DDC34u, 4, arguments);
    }
#endif
    for (i = 0; i < 3; ++i) {
        arguments[0] = 53u - i;
        source = sf_draft_call(sprite_get, 1, arguments);
        base = *SF_DRAFT_PTR(uint32, first_slot);
        copies = i < 2 ? 2u : 1u;
        for (copy = 0; copy < copies; ++copy) {
            input = copy ? base + 44u * (4u-i) : source;
            output = base + 44u * (copy ? i : 4u-i);
            for (block = 0; block < 8; block += 4) {
                uint32 a = *SF_DRAFT_PTR(uint32, input + 4u*block);
                uint32 b = *SF_DRAFT_PTR(uint32, input + 4u*(block+1u));
                uint32 c = *SF_DRAFT_PTR(uint32, input + 4u*(block+2u));
                uint32 d = *SF_DRAFT_PTR(uint32, input + 4u*(block+3u));
                *SF_DRAFT_PTR(uint32, output + 4u*block) = a;
                *SF_DRAFT_PTR(uint32, output + 4u*(block+1u)) = b;
                *SF_DRAFT_PTR(uint32, output + 4u*(block+2u)) = c;
                *SF_DRAFT_PTR(uint32, output + 4u*(block+3u)) = d;
            }
            {
                uint32 a = *SF_DRAFT_PTR(uint32, input + 32u);
                uint32 b = *SF_DRAFT_PTR(uint32, input + 36u);
                uint32 c = *SF_DRAFT_PTR(uint32, input + 40u);
                *SF_DRAFT_PTR(uint32, output + 32u) = a;
                *SF_DRAFT_PTR(uint32, output + 36u) = b;
                *SF_DRAFT_PTR(uint32, output + 40u) = c;
            }
        }
    }
    for (i = 0; i < 5; ++i) {
        arguments[0] = *SF_DRAFT_PTR(uint32, window_slot) + 144u;
        arguments[1] = *SF_DRAFT_PTR(uint32, first_slot) + 44u*i;
        link = sf_draft_call(list_add, 2, arguments);
        base = *SF_DRAFT_PTR(uint32, first_slot) + 44u*i;
        *SF_DRAFT_PTR(uint32, base + 40u) = link;
        *SF_DRAFT_PTR(uint16, base + 4u) = (uint16)x;
    }
    for (i = 0; i < 8; ++i) {
        arguments[0] = *SF_DRAFT_PTR(uint32, window_slot) + 144u;
        arguments[1] = *SF_DRAFT_PTR(uint32, second_slot) + 44u*i;
        link = sf_draft_call(list_add, 2, arguments);
        base = *SF_DRAFT_PTR(uint32, second_slot) + 44u*i;
        *SF_DRAFT_PTR(uint32, base + 40u) = link;
        *SF_DRAFT_PTR(uint16, base + 6u) = (uint16)y;
    }
    return 0;
}
