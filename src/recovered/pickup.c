#include "sf/recovered.h"

uint32_t PickupSetDataIDs(uint32_t packed_id, uint16_t *category_id, uint16_t *item_id)
{
    uint8_t item_bits = (uint8_t)packed_id;
    if ((packed_id & 0x80u) != 0)
        *category_id = 1;
    else
        *category_id = 0;
    *item_id = (uint16_t)(item_bits & 0x3fu);
    return item_bits & 0x3fu;
}
