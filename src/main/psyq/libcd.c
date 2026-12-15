/* SF1 unit: cd_sync_callback */
#include "sf/recovered.h"
uint32_t CdSyncCallback(uint32_t callback_word)
{
    uint32_t previous=SF_SDK_CD_SYNC;
    SF_SDK_CD_SYNC=callback_word;
    return previous;
}

/* SF1 unit: sdk_scalar_getters part 2 of 2 */
uint32_t CdStatus(void){return SF_SDK_CD_STATUS;}

/* SF1 unit: main_a_retail_state part 2 of 15 */
int32_t CdPosToInt(void * a0)
{
    uint32_t args[1];
    args[0] = (uint32_t)(uintptr_t)a0;
    return (int32_t)(uintptr_t)sf_draft_call(0x800EDB24u, 1u, args);
}

