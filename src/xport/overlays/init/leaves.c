/* Authored INIT overlay guest grouping. */
#include "sf/overlay_init.h"

void sf_InitClearObjectives(void)
{
    *SF_GUEST_VIEW(uint32, SF_INIT_BRIEFINGS_ADDRESS, gBriefings) = 0;
    *SF_GUEST_VIEW(uint32, SF_INIT_OBJECTIVES_ADDRESS, gObjectives) = 0;
}

void sf_InitResetObject(uint32 object)
{
    SfInitObjectView *view = SF_DRAFT_PTR(SfInitObjectView, object);
    view->state_22 = 0;
    sf_sub_8014C94C(view->model_02, 0);
    view->flags_00 &= ~0x40;
}

void sf_InitClearRecords(uint32 records, sint32 count)
{
    SfInitRecord32 *view = SF_DRAFT_PTR(SfInitRecord32, records);
    sint32 i;
    for (i = 0; i < count; i++) {
        view[i].flag_00 = 0;
        view[i].word_0c = 0;
        view[i].word_10 = 0;
        view[i].word_04 = 0;
        view[i].word_08 = 0;
        view[i].word_18 = 0;
        view[i].word_1c = 0;
    }
}

void sf_InitSetReadyFlag(void)
{
    *SF_GUEST_VIEW(uint8, SF_INIT_READY_FLAG_ADDRESS, InitReadyFlag) = 1;
}
