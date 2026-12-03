/* Authored MOVIE overlay grouping; original translation units/types unknown. */
#include "sf/overlay_movie.h"

sint32 sf_MovieSetStreamBufferNumSectors(sint32 sectors)
{
    *SF_DRAFT_PTR(uint32, SF_MOVIE_STREAM_SECTOR_WORD_ADDRESS) = (uint32)sectors;
    return 0;
}

uint32 sf_Movie_DecDCTBufSize(uint32 payload)
{
    return (uint32)*SF_DRAFT_PTR(uint16, payload);
}

uint32 sf_UserFuncComplete(void)
{
    return *SF_DRAFT_PTR(uint32, SF_MOVIE_USER_INDEX_WORD_ADDRESS) >> 31;
}

uint32 sf_funcEvSpError(void)
{
    *SF_DRAFT_PTR(uint32, SF_MOVIE_EVENT_ERROR_WORD_ADDRESS) = 1u;
    return 0u;
}

uint32 sf_funcEvSpErrorx(void)
{
    *SF_DRAFT_PTR(uint32, SF_MOVIE_EVENT_ERROR_X_WORD_ADDRESS) = 1u;
    return 0u;
}

uint32 sf_funcEvSpIOE(void)
{
    *SF_DRAFT_PTR(uint32, SF_MOVIE_EVENT_IOE_WORD_ADDRESS) = 1u;
    return 0u;
}

uint32 sf_funcEvSpTimeout(void)
{
    *SF_DRAFT_PTR(uint32, SF_MOVIE_EVENT_TIMEOUT_WORD_ADDRESS) = 1u;
    return 0u;
}

uint32 sf_funcEvSpNewcard(void)
{
    *SF_DRAFT_PTR(uint32, SF_MOVIE_EVENT_NEWCARD_WORD_ADDRESS) = 1u;
    return 0u;
}

uint32 sf_funcEvSpIOEx(void)
{
    *SF_DRAFT_PTR(uint32, SF_MOVIE_EVENT_IOEX_WORD_ADDRESS) = 1u;
    return 0u;
}

uint32 sf_funcEvSpTimeoutx(void)
{
    *SF_DRAFT_PTR(uint32, SF_MOVIE_EVENT_TIMEOUTX_WORD_ADDRESS) = 1u;
    return 0u;
}

uint32 sf_funcEvSpNewcardx(void)
{
    *SF_DRAFT_PTR(uint32, SF_MOVIE_EVENT_NEWCARDX_WORD_ADDRESS) = 1u;
    return 0u;
}
