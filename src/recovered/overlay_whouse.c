/* Authored WHOUSE overlay grouping; original translation units/types unknown. */
#include "sf/overlay_whouse.h"

/* Authored name; no prototype MAP counterpart. */
sint32 WhouseFenceMessageId(void)
{
    sint32 r = -1;
    if (gElectricFenceFlag)
        r = 0x21;
    return r;
}

/* Authored name; no prototype MAP counterpart. */
uint8 *WhouseGetData(void)
{
    return sf_whouse_data_80146634;
}

/* Authored name; no prototype MAP counterpart. */
uint8 *WhouseSelectData(sint32 object, sint16 code)
{
    uint8 *p = sf_whouse_data_80146634;
    (void)object;
    if (code)
        p = 0;
    return p;
}
