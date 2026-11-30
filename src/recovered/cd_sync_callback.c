#include "sf/recovered.h"
uint32_t CdSyncCallback(uint32_t callback_word)
{
    uint32_t previous=SF_SDK_CD_SYNC;
    SF_SDK_CD_SYNC=callback_word;
    return previous;
}
