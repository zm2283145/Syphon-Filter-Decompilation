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

uint32 sf_MovieSetLoopFlag(uint8 flag)
{
    *SF_DRAFT_PTR(uint8, SF_MOVIE_LOOP_FLAG_BYTE_ADDRESS) = flag;
    return 0u;
}

uint32 sf_MovieSetDoubleDecodeBuffers(uint8 enable)
{
    sf_movie_decode_buffer_count = (enable == 1) ? 2 : 1;
    return 1u;
}

uint32 sf_MovieUnpause(void)
{
    if (!sf_movie_open)
        return 0x1Cu;
    if (!sf_movie_paused)
        return 0u;
    sf_movie_unpause_request = 1;
    sf_movie_paused = 0;
    return 0u;
}

/* Authored name; prototype MAP has no symbol for this static helper. */
uint32 sf_MovieGetDecodeWord(void)
{
    return **SF_DRAFT_PTR(uint32 *, SF_MOVIE_DECODE_POINTER_WORD_ADDRESS);
}

uint32 sf__chk_card_event(void)
{
    return *SF_DRAFT_PTR(uint32, SF_MOVIE_EVENT_IOE_WORD_ADDRESS)
         + (*SF_DRAFT_PTR(uint32, SF_MOVIE_EVENT_ERROR_WORD_ADDRESS) << 1)
         + (*SF_DRAFT_PTR(uint32, SF_MOVIE_EVENT_TIMEOUT_WORD_ADDRESS) << 2)
         + (*SF_DRAFT_PTR(uint32, SF_MOVIE_EVENT_NEWCARD_WORD_ADDRESS) << 3);
}

uint32 sf__chk_card_event_x(void)
{
    return *SF_DRAFT_PTR(uint32, SF_MOVIE_EVENT_IOEX_WORD_ADDRESS)
         + (*SF_DRAFT_PTR(uint32, SF_MOVIE_EVENT_ERROR_X_WORD_ADDRESS) << 1)
         + (*SF_DRAFT_PTR(uint32, SF_MOVIE_EVENT_TIMEOUTX_WORD_ADDRESS) << 2)
         + (*SF_DRAFT_PTR(uint32, SF_MOVIE_EVENT_NEWCARDX_WORD_ADDRESS) << 3);
}
