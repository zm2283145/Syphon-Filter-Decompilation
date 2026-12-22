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
    extern uint8 SfMovieLoopFlag; /* authored name */

    *SF_GUEST_VIEW(uint8, SF_MOVIE_LOOP_FLAG_BYTE_ADDRESS, SfMovieLoopFlag) = flag;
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

void sf_DecDCTout(uint32 *buffer, sint32 size)
{
    MovieMdecOut(buffer, size);
}

void sf__card_close(void)
{
    StopCARD();
}

void sf_MemCardEnd(void)
{
    _card_close();
}

sint32 sf_DecDCTinCallback(void *func)
{
    return DMACallback(0, func);
}

sint32 sf_DecDCToutCallback(void *func)
{
    return DMACallback(1, func);
}

sint32 sf_DecDCTinSync(sint32 mode)
{
    if (mode)
        return (MovieGetDecodeWord() >> 29) & 1;
    return MovieMdecInSync();
}

sint32 sf_DecDCToutSync(sint32 mode)
{
    if (mode)
        return (MovieGetDecodeWord() >> 24) & 1;
    return MovieMdecOutSync();
}

void sf__card_open(sint32 value)
{
    InitCARD(value);
    StartCARD();
    _bu_init();
}

void sf_StartCARD(void)
{
    EnterCriticalSection();
    StartCARD2();
    ChangeClearPAD(0);
    ExitCriticalSection();
}

void sf_StopCARD(void)
{
    StopCARD2();
    _ExitCard();
}

uint32 sf_MoviePause(void)
{
    if (!sf_movie_open)
        return 0x1Cu;
    if (sf_movie_paused)
        return 0u;
    StSetMask(1, 0, sf_movie_stream_end);
    EGSFileStreamPause(1);
    sf_movie_paused = 1;
    return 0u;
}

uint32 sf_MovieClose(void)
{
    if (sf_movie_open) {
        MoviePause();
        StUnSetRing();
        DecDCTReset(0);
        DecDCToutCallback(0);
        EGSFileClose((uint32 *)&sf_movie_file);
        sf_movie_open = 0;
    }
    return 0u;
}

/* Authored name; prototype static movie.c helper has no MAP symbol. */
uint32 sf_MovieRestartStream(void)
{
    EGSFileStreamPlay(sf_movie_file, 0, 0);
    StSetMask(0, 1, sf_movie_stream_end);
    sf_movie_unpause_request = 0;
    return 0u;
}

/* Authored name; prototype static movie.c helper has no MAP symbol. */
sint32 sf_MovieStreamStart(sint32 file)
{
    sint32 r = EGSFileRewind(sf_movie_file);
    (void)file;
    if (r != 0) {
        MovieClose();
        return r;
    }
    StSetMask(1, 1, sf_movie_stream_end);
    StClearRing();
    sf_movie_unpause_request = 1;
    return 0;
}

uint32 sf_MovieRewind(void)
{
    sint32 r;
    if (!sf_movie_open)
        return 0x1Cu;
    sf_movie_flag_80141A29 = 1;
    sf_movie_frame_done = 1;
    sf_movie_flag_80141A2B = 0;
    sf_movie_paused = 0;
    sf_movie_unpause_request = 1;
    r = MovieStreamStart(sf_movie_file);
    if (r != 0) {
        MovieClose();
        return (uint32)r;
    }
    DecDCTReset(0);
    return 0u;
}

/* Authored name; prototype static movie.c helper has no MAP symbol. */
sint32 sf_MovieDecodeFrame(uint32 *frame, uint32 *out)
{
    if (sf_movie_ring_limit < Movie_DecDCTBufSize((uint32)(uintptr_t)frame)) {
        StFreeRing(frame);
        return 0x1F;
    }
    DecDCTvlc2(frame, out, sf_movie_vlc_table);
    return -(StFreeRing(frame) == 1) & 0x26;
}

/* Authored name; prototype static movie.c helper has no MAP symbol. */
sint32 sf_MovieStartDecode(uint32 *rle, sint32 size, sint32 mode, sint32 *index, uint32 **buffers)
{
    DecDCTReset(1);
    DecDCTin(rle, mode == 1);
    DecDCTout(buffers[*index], size);
    *index = (*index == 0);
    return 0;
}

void sf_MemCardStop(void)
{
    while (sf_movie_card_state.busy != 0)
        ;
    VSyncCallbacks(7, 0);
    _card_stop();
}

uint32 sf_MemCardCallback(uint32 callback)
{
    uint32 previous = sf_movie_card_callback.callback;
    sf_movie_card_callback.callback = callback;
    return previous;
}

/* Authored name; prototype static movie.c helper has no MAP symbol. */
sint32 sf_MovieReadFrame(void)
{
    uint32 *frame;
    sint32 size;
    sint32 r;
    r = MovieGetStreamFrame(&frame, &size);
    if (r)
        goto fail;
    if (sf_movie_flag_80141A2B)
        return 0;
    if (sf_movie_flag_80141A28) {
        r = MovieSetupDecode(size, sf_movie_word_801419E4, sf_movie_word_801419E8, sf_movie_word_801419F4, sf_movie_word_801419F8,
                             sf_movie_decode_buffer_count, sf_movie_mode_80141A30, &sf_movie_rect_80142A14, &sf_movie_rect_80142A1C,
                             sf_movie_out_buffers, &sf_movie_word_80142A10, sf_movie_frame_buffers, &sf_movie_ring_limit);
        if (r)
            goto fail;
    }
    r = MovieDecodeFrame(frame, sf_movie_frame_buffers[sf_movie_buffer_index]);
    if (r == 0)
        return 0;
fail:
    MovieClose();
    return r;
}

/* Authored name; prototype static movie.c helper has no MAP symbol. */
sint32 sf_MovieStartFrame(void)
{
    uint32 env;
    SfMovieRect r;
    sint32 res;
    EGSDeviceGraphicsGetDrawingEnvironment(&env);
    r = *SF_DRAFT_PTR(SfMovieRect, env);
    sf_movie_rect_80142A1C.x = sf_movie_rect_80142A14.x = (sint16)(r.x + sf_movie_word_801419E4);
    sf_movie_rect_80142A1C.y = sf_movie_rect_80142A14.y = (sint16)(r.y + sf_movie_word_801419E8);
    sf_movie_frame_done = 0;
    res = MovieStartDecode(sf_movie_frame_buffers[sf_movie_buffer_index], sf_movie_word_80142A10, sf_movie_mode_80141A30, (sint32 *)&sf_movie_out_index, sf_movie_out_buffers);
    if (res) {
        MovieClose();
        return res;
    }
    return 0;
}
