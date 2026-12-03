/* Authored WHOUSE overlay grouping; original translation units/types unknown. */
#include "sf/overlay_whouse.h"

/* Authored name; no prototype MAP counterpart. */
sint32 sf_WhouseFenceMessageId(void)
{
    sint32 r = -1;
    if (gElectricFenceFlag)
        r = 0x21;
    return r;
}

/* Authored name; no prototype MAP counterpart. */
uint8 *sf_WhouseGetData(void)
{
    return sf_whouse_data_80146634;
}

/* Authored name; no prototype MAP counterpart. */
uint8 *sf_WhouseSelectData(sint32 object, sint16 code)
{
    uint8 *p = sf_whouse_data_80146634;
    (void)object;
    if (code)
        p = 0;
    return p;
}

/* Authored name; no prototype MAP counterpart. */
void sf_WhouseStartGenerators(void)
{
    sub_8006BC98(0, 7, 0, 0);
    sub_8006D6E0(0, 0x18);
}

/* Authored name; no prototype MAP counterpart. */
void sf_WhouseStopChannels(void)
{
    sub_8006BE10(0, 7);
    sub_8006BE10(0, 0x18);
}

/* Authored name; no prototype MAP counterpart. */
sint32 sf_WhouseSelectMessage(sint32 object, sint16 code)
{
    (void)object;
    if (code == 0)
        return (sint32)(uintptr_t)sf_whouse_data_80146634;
    if (code == 3)
        return sf_whouse_word_80148514;
    if (code == 4)
        return gPowerSwitchMsg;
    return 0;
}
