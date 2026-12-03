/* Authored INIT overlay grouping; original translation unit/names unknown.
 * Bodies bind PS1 addresses directly, so they build only for PS1 matching. */
#include "sf/overlay_init.h"

#ifdef SF_PS1_MATCHING
void InitClearObjectives(void)
{
    gBriefings = 0;
    gObjectives = 0;
}

void InitResetObject(SfInitObjectView *object)
{
    object->state_22 = 0;
    sub_8014C94C(object->model_02, 0);
    object->flags_00 &= ~0x40;
}

void InitClearRecords(SfInitRecord32 *records, sint32 count)
{
    sint32 i;
    for (i = 0; i < count; i++) {
        records[i].flag_00 = 0;
        records[i].word_0c = 0;
        records[i].word_10 = 0;
        records[i].word_04 = 0;
        records[i].word_08 = 0;
        records[i].word_18 = 0;
        records[i].word_1c = 0;
    }
}

void InitSetReadyFlag(void)
{
    InitReadyFlag = 1;
}
#else
typedef int sf_overlay_init_ps1_only;
#endif
