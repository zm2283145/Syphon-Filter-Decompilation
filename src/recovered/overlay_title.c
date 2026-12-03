/* Authored TITLE overlay grouping; original translation unit/names unknown.
 * Bodies bind PS1 addresses directly, so they build only for PS1 matching. */
#include "sf/overlay_title.h"

#ifdef SF_PS1_MATCHING
void TitleResetState(void)
{
    TitleShortA = -1;
    TitleShortB = -1;
    mCardSuccessCallback = 0;
    mCardFailedCallback = 0;
}

void TitleShutdown(void)
{
    sub_801486A8();
    SysStatePop();
    sub_800CA750();
}

void TitleEnterMode8(sint32 enable)
{
    if (enable) {
        sub_80147A70();
        mTitleMode = 8;
    }
}

void TitlePopMode(void)
{
    sub_8014785C();
}

void TitleLoadWindow(void)
{
    sub_80016568(&TitleWindow);
}

void TitlePopModeUnlessBusy(void)
{
    if (!TitleBusyFlag)
        sub_8014785C();
}

void TitleSetMode10(void)
{
    sub_80147A70();
    mTitleMode = 10;
}

void TitleQueueMode10(void)
{
    sub_80147C34(TitleMenuTable, 1, 0, TitleSetMode10);
}
#else
typedef int sf_overlay_title_ps1_only;
#endif
