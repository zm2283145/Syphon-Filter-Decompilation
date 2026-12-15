/* Authored TITLE overlay guest grouping. */
#include "sf/overlay_title.h"

void sf_TitleResetState(void)
{
    *SF_DRAFT_PTR(sint16, SF_TITLE_SHORT_A_ADDRESS) = -1;
    *SF_DRAFT_PTR(sint16, SF_TITLE_SHORT_B_ADDRESS) = -1;
    *SF_DRAFT_PTR(uint32, SF_TITLE_CARD_SUCCESS_ADDRESS) = 0;
    *SF_DRAFT_PTR(uint32, SF_TITLE_CARD_FAILED_ADDRESS) = 0;
}

void sf_TitleShutdown(void)
{
    sf_sub_801486A8();
    sf_SysStatePop();
    sf_EGSDisplayFadeClear();
}

void sf_TitleEnterMode8(sint32 enable)
{
    if (enable) {
        sf_sub_80147A70();
        *SF_DRAFT_PTR(sint32, SF_TITLE_MODE_ADDRESS) = 8;
    }
}

void sf_TitlePopMode(void)
{
    sf_sub_8014785C();
}

void sf_TitleLoadWindow(void)
{
    sf_sub_80016568(SF_TITLE_WINDOW_GUEST);
}

void sf_TitlePopModeUnlessBusy(void)
{
    if (!*SF_DRAFT_PTR(uint8, SF_TITLE_BUSY_FLAG_ADDRESS))
        sf_sub_8014785C();
}

void sf_TitleSetMode10(void)
{
    sf_sub_80147A70();
    *SF_DRAFT_PTR(sint32, SF_TITLE_MODE_ADDRESS) = 10;
}

void sf_TitleQueueMode10(void)
{
    sf_sub_80147C34(SF_TITLE_MENU_TABLE_GUEST, 1, 0, sf_TitleSetMode10);
}
