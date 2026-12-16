#ifndef SF_OVERLAY_MOVIE_H
#define SF_OVERLAY_MOVIE_H
#include "sf/recovered.h"
#include "sf/upstream_reuse_context.h"

/* Minimum native-observed ordinary RAM word views, not original declarations. */
/* The stream sector word sits at a different address in each regional MOVIE overlay. */
#if defined(SF_VERSION_NTSC_J)
#define SF_MOVIE_STREAM_SECTOR_WORD_ADDRESS 0x8014312Cu
#elif defined(SF_VERSION_PAL_E)
#define SF_MOVIE_STREAM_SECTOR_WORD_ADDRESS 0x8014259Cu
#elif defined(SF_VERSION_PAL_F)
#define SF_MOVIE_STREAM_SECTOR_WORD_ADDRESS 0x801420F4u
#elif defined(SF_VERSION_PAL_G)
#define SF_MOVIE_STREAM_SECTOR_WORD_ADDRESS 0x801421DCu
#elif defined(SF_VERSION_PAL_I)
#define SF_MOVIE_STREAM_SECTOR_WORD_ADDRESS 0x801426BCu
#elif defined(SF_VERSION_PAL_S)
#define SF_MOVIE_STREAM_SECTOR_WORD_ADDRESS 0x80142714u
#else
#define SF_MOVIE_STREAM_SECTOR_WORD_ADDRESS 0x80141A14u
#endif
#define SF_MOVIE_USER_INDEX_WORD_ADDRESS 0x801429ECu
#define SF_MOVIE_EVENT_ERROR_WORD_ADDRESS 0x80142B08u
#define SF_MOVIE_EVENT_ERROR_X_WORD_ADDRESS 0x80142B18u
#define SF_MOVIE_EVENT_IOE_WORD_ADDRESS 0x80142B04u
#define SF_MOVIE_EVENT_TIMEOUT_WORD_ADDRESS 0x80142B0Cu
#define SF_MOVIE_EVENT_NEWCARD_WORD_ADDRESS 0x80142B10u
#define SF_MOVIE_EVENT_IOEX_WORD_ADDRESS 0x80142B14u
#define SF_MOVIE_EVENT_TIMEOUTX_WORD_ADDRESS 0x80142B1Cu
#define SF_MOVIE_EVENT_NEWCARDX_WORD_ADDRESS 0x80142B20u
#define SF_MOVIE_LOOP_FLAG_BYTE_ADDRESS 0x80141A2Du
#define SF_MOVIE_DECODE_POINTER_WORD_ADDRESS 0x80141B80u

/* Authored names: the prototype MAP has no symbols for these MOVIE statics. */

#ifdef SF_PS1_MATCHING
extern sint32 sf_movie_decode_buffer_count;
extern uint8 sf_movie_open;
extern uint8 sf_movie_paused;
extern uint8 sf_movie_unpause_request;
#else
#define sf_movie_decode_buffer_count (*(volatile sint32 *)sf_draft_guest_ptr(0x801419FCu))
#define sf_movie_open (*(volatile uint8 *)sf_draft_guest_ptr(0x80141A20u))
#define sf_movie_paused (*(volatile uint8 *)sf_draft_guest_ptr(0x80141A2Cu))
#define sf_movie_unpause_request (*(volatile uint8 *)sf_draft_guest_ptr(0x80141A2Eu))
#endif

/* Authored names: MOVIE static stream words without prototype MAP symbols. */
#ifdef SF_PS1_MATCHING
extern sint32 sf_movie_file;
extern sint32 sf_movie_stream_end;
#else
#define sf_movie_file (*(volatile sint32 *)sf_draft_guest_ptr(0x801419E0u))
#define sf_movie_stream_end (*(volatile sint32 *)sf_draft_guest_ptr(0x801419ECu))
#endif

/* Call boundaries: prototype MAP / MAIN inventory names; MovieMdec*: authored names for
   libpress statics; StartCARD2/StopCARD2: authored names for BIOS B0 stubs. */
#ifdef SF_PS1_MATCHING

extern sint32 DMACallback(sint32 dma, void *func);
extern void StopCARD2(void);
extern void StartCARD2(void);
extern void InitCARD(sint32 value);
extern void _bu_init(void);
extern void _ExitCard(void);
extern void EnterCriticalSection(void);
extern void ExitCriticalSection(void);
extern void ChangeClearPAD(sint32 value);
extern void StSetMask(sint32 mask, sint32 start, sint32 end);
extern sint32 EGSFileStreamPause(sint32 pause);
extern void StUnSetRing(void);
/* EGSFileClose: declared by sf/main_b.h (MAIN). */
extern void MovieMdecOut(uint32 *buffer, sint32 size);
extern sint32 MovieMdecInSync(void);
extern void DecDCTReset(sint32 mode);
extern sint32 MovieMdecOutSync(void);
extern sint32 EGSFileStreamPlay(sint32 file, sint8 mode, sint32 offset);
#else
uint32 sf_draft_call(uint32 target, uint32 argc, const uint32 *args);
static __inline uint32 sf_movie_call3(uint32 target, uint32 argc, uint32 a, uint32 b, uint32 c)
{
    uint32 words[3];
    words[0] = a;
    words[1] = b;
    words[2] = c;
    return sf_draft_call(target, argc, words);
}
#ifndef DMACallback
#define DMACallback(dma, func) ((sint32)sf_movie_call3(0x800E41E4u, 2u, (uint32)(dma), (uint32)(uintptr_t)(func), 0u))
#endif
#ifndef StopCARD2
#define StopCARD2() ((void)sf_movie_call3(0x80141780u, 0u, 0u, 0u, 0u))
#endif
#ifndef StartCARD2
#define StartCARD2() ((void)sf_movie_call3(0x80141770u, 0u, 0u, 0u, 0u))
#endif
#ifndef InitCARD
#define InitCARD(value) ((void)sf_movie_call3(0x80141690u, 1u, (uint32)(value), 0u, 0u))
#endif
#ifndef _bu_init
#define _bu_init() ((void)sf_movie_call3(0x80102444u, 0u, 0u, 0u, 0u))
#endif
#ifndef _ExitCard
#define _ExitCard() ((void)sf_movie_call3(0x80141960u, 0u, 0u, 0u, 0u))
#endif
#ifndef EnterCriticalSection
#define EnterCriticalSection() ((void)sf_movie_call3(0x800E3F34u, 0u, 0u, 0u, 0u))
#endif
#ifndef ExitCriticalSection
#define ExitCriticalSection() ((void)sf_movie_call3(0x800E3F44u, 0u, 0u, 0u, 0u))
#endif
#ifndef ChangeClearPAD
#define ChangeClearPAD(value) ((void)sf_movie_call3(0x800E4164u, 1u, (uint32)(value), 0u, 0u))
#endif
#ifndef StSetMask
#define StSetMask(mask, start, end) ((void)sf_movie_call3(0x800F0B14u, 3u, (uint32)(mask), (uint32)(start), (uint32)(end)))
#endif
#ifndef EGSFileStreamPause
#define EGSFileStreamPause(pause) ((void)sf_movie_call3(0x800DF6ECu, 1u, (uint32)(pause), 0u, 0u))
#endif
#ifndef StUnSetRing
#define StUnSetRing() ((void)sf_movie_call3(0x800F0764u, 0u, 0u, 0u, 0u))
#endif
#ifndef EGSFileClose
#define EGSFileClose(file) ((void)sf_movie_call3(0x800DF3B0u, 1u, (uint32)(uintptr_t)(file), 0u, 0u))
#endif
#ifndef MovieMdecOut
#define MovieMdecOut(buffer, size) ((void)sf_movie_call3(0x8013EE10u, 2u, (uint32)(uintptr_t)(buffer), (uint32)(size), 0u))
#endif
#ifndef MovieMdecInSync
#define MovieMdecInSync() ((sint32)sf_movie_call3(0x8013EE9Cu, 0u, 0u, 0u, 0u))
#endif
#ifndef DecDCTReset
#define DecDCTReset(mode) ((void)sf_movie_call3(0x8013E9D0u, 1u, (uint32)(mode), 0u, 0u))
#endif
#ifndef MovieMdecOutSync
#define MovieMdecOutSync() ((sint32)sf_movie_call3(0x8013EF30u, 0u, 0u, 0u, 0u))
#endif
#ifndef EGSFileStreamPlay
#define EGSFileStreamPlay(file, mode, offset) ((sint32)sf_movie_call3(0x800DF600u, 3u, (uint32)(file), (uint32)(mode), (uint32)(offset)))
#endif
#endif

/* Authored names: MOVIE static state without prototype MAP symbols. */
#ifdef SF_PS1_MATCHING
extern uint8 sf_movie_flag_80141A29;
extern uint8 sf_movie_frame_done;
extern uint8 sf_movie_flag_80141A2B;
extern uint32 sf_movie_ring_limit;
extern sint32 sf_movie_vlc_table;
#else
#ifndef sf_movie_flag_80141A29
#define sf_movie_flag_80141A29 (*(volatile uint8 *)sf_draft_guest_ptr(0x80141A29u))
#endif
#ifndef sf_movie_frame_done
#define sf_movie_frame_done (*(volatile uint8 *)sf_draft_guest_ptr(0x80141A2Au))
#endif
#ifndef sf_movie_flag_80141A2B
#define sf_movie_flag_80141A2B (*(volatile uint8 *)sf_draft_guest_ptr(0x80141A2Bu))
#endif
#ifndef sf_movie_ring_limit
#define sf_movie_ring_limit (*(volatile uint32 *)sf_draft_guest_ptr(0x80142A0Cu))
#endif
#ifndef sf_movie_vlc_table
#define sf_movie_vlc_table (*(volatile sint32 *)sf_draft_guest_ptr(0x80142B44u))
#endif
#endif

/* Call boundaries: MAIN inventory / prototype SIPHON.MAP names. */
#ifdef SF_PS1_MATCHING
/* main_b.h declares EGSFileRewind(SfFileR *); the movie code passes its handle word, so bind the
 * same original symbol under a local name (no code change: same call, same argument register). */
extern sint32 SfMovieFileRewind(sint32 file) __asm__("EGSFileRewind");
#define EGSFileRewind SfMovieFileRewind
extern void StClearRing(void);
extern sint32 StFreeRing(uint32 *base);
extern void DecDCTvlc2(uint32 *bs, uint32 *buf, sint32 table);
extern void DecDCTin(uint32 *buf, sint32 mode);
#else
uint32 sf_draft_call(uint32 target, uint32 argc, const uint32 *args);
static __inline uint32 sf_movie_b5_call8(uint32 target, uint32 argc, uint32 a, uint32 b, uint32 c, uint32 d, uint32 e, uint32 f, uint32 g, uint32 h)
{
    uint32 words[8];
    words[0] = a;
    words[1] = b;
    words[2] = c;
    words[3] = d;
    words[4] = e;
    words[5] = f;
    words[6] = g;
    words[7] = h;
    return sf_draft_call(target, argc, words);
}
#ifndef EGSFileRewind
#define EGSFileRewind(file) ((sint32)sf_movie_b5_call8(0x800DF32Cu, 1u, (uint32)(file), 0u, 0u, 0u, 0u, 0u, 0u, 0u))
#endif
#ifndef StClearRing
#define StClearRing() ((void)sf_movie_b5_call8(0x800F0704u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u))
#endif
#ifndef StFreeRing
#define StFreeRing(base) ((sint32)sf_movie_b5_call8(0x800F0964u, 1u, (uint32)(uintptr_t)(base), 0u, 0u, 0u, 0u, 0u, 0u, 0u))
#endif
#ifndef DecDCTvlc2
#define DecDCTvlc2(bs, buf, table) ((void)sf_movie_b5_call8(0x8013F180u, 3u, (uint32)(uintptr_t)(bs), (uint32)(uintptr_t)(buf), (uint32)(table), 0u, 0u, 0u, 0u, 0u))
#endif
#ifndef DecDCTin
#define DecDCTin(buf, mode) ((void)sf_movie_b5_call8(0x8013EB34u, 2u, (uint32)(uintptr_t)(buf), (uint32)(mode), 0u, 0u, 0u, 0u, 0u, 0u))
#endif
#endif

/* Authored libcard state views (no prototype MAP symbols); >8-byte aggregates keep absolute addressing. */
typedef struct SfMovieCardState { volatile sint32 busy; sint32 word4; sint32 word8; sint32 channel; } SfMovieCardState;
typedef struct SfMovieCardCallback { uint32 callback; uint32 reserved[3]; } SfMovieCardCallback;
#ifdef SF_PS1_MATCHING
extern SfMovieCardState sf_movie_card_state;
extern SfMovieCardCallback sf_movie_card_callback;
#else
#define sf_movie_card_state (*(SfMovieCardState *)sf_draft_guest_ptr(0x80142A3Cu))
#define sf_movie_card_callback (*(SfMovieCardCallback *)sf_draft_guest_ptr(0x80142A7Cu))
#endif

/* Call boundaries: MAIN inventory VSyncCallbacks; prototype SIPHON.MAP _card_stop. */
#ifdef SF_PS1_MATCHING
extern sint32 VSyncCallbacks(sint32 channel, void *func);
extern void _card_stop(void);
#else
uint32 sf_draft_call(uint32 target, uint32 argc, const uint32 *args);
static __inline uint32 sf_movie_b6_call8(uint32 target, uint32 argc, uint32 a, uint32 b, uint32 c, uint32 d, uint32 e, uint32 f, uint32 g, uint32 h)
{
    uint32 words[8];
    words[0] = a;
    words[1] = b;
    words[2] = c;
    words[3] = d;
    words[4] = e;
    words[5] = f;
    words[6] = g;
    words[7] = h;
    return sf_draft_call(target, argc, words);
}
#ifndef VSyncCallbacks
#define VSyncCallbacks(channel, func) ((sint32)sf_movie_b6_call8(0x800E4248u, 2u, (uint32)(channel), (uint32)(uintptr_t)(func), 0u, 0u, 0u, 0u, 0u, 0u))
#endif
#ifndef _card_stop
#define _card_stop() ((void)sf_movie_b6_call8(0x801412ACu, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u))
#endif
#endif

/* Authored PSX RECT view (x, y, w, h). */
typedef struct SfMovieRect { sint16 x, y, w, h; } SfMovieRect;
/* Authored names: MOVIE stream/decode state (no prototype MAP symbols). */
#ifdef SF_PS1_MATCHING
extern uint8 sf_movie_flag_80141A28;
extern sint32 sf_movie_word_801419E4;
extern sint32 sf_movie_word_801419E8;
extern sint32 sf_movie_word_801419F4;
extern sint32 sf_movie_word_801419F8;
extern sint32 sf_movie_mode_80141A30;
extern sint32 sf_movie_buffer_index;
extern sint32 sf_movie_word_80142A10;
extern SfMovieRect sf_movie_rect_80142A14;
extern SfMovieRect sf_movie_rect_80142A1C;
extern uint32 * sf_movie_out_buffers[];
extern uint32 * sf_movie_frame_buffers[];
#else
#ifndef sf_movie_flag_80141A28
#define sf_movie_flag_80141A28 (*(volatile uint8 *)sf_draft_guest_ptr(0x80141A28u))
#endif
#ifndef sf_movie_word_801419E4
#define sf_movie_word_801419E4 (*(volatile sint32 *)sf_draft_guest_ptr(0x801419E4u))
#endif
#ifndef sf_movie_word_801419E8
#define sf_movie_word_801419E8 (*(volatile sint32 *)sf_draft_guest_ptr(0x801419E8u))
#endif
#ifndef sf_movie_word_801419F4
#define sf_movie_word_801419F4 (*(volatile sint32 *)sf_draft_guest_ptr(0x801419F4u))
#endif
#ifndef sf_movie_word_801419F8
#define sf_movie_word_801419F8 (*(volatile sint32 *)sf_draft_guest_ptr(0x801419F8u))
#endif
#ifndef sf_movie_mode_80141A30
#define sf_movie_mode_80141A30 (*(volatile sint32 *)sf_draft_guest_ptr(0x80141A30u))
#endif
#ifndef sf_movie_buffer_index
#define sf_movie_buffer_index (*(volatile sint32 *)sf_draft_guest_ptr(0x80141A18u))
#endif
#ifndef sf_movie_word_80142A10
#define sf_movie_word_80142A10 (*(volatile sint32 *)sf_draft_guest_ptr(0x80142A10u))
#endif
#ifndef sf_movie_rect_80142A14
#define sf_movie_rect_80142A14 (*(SfMovieRect *)sf_draft_guest_ptr(0x80142A14u))
#endif
#ifndef sf_movie_rect_80142A1C
#define sf_movie_rect_80142A1C (*(SfMovieRect *)sf_draft_guest_ptr(0x80142A1Cu))
#endif
#ifndef sf_movie_out_buffers
#define sf_movie_out_buffers ((uint32 * *)sf_draft_guest_ptr(0x80141A0Cu))
#endif
#ifndef sf_movie_frame_buffers
#define sf_movie_frame_buffers ((uint32 * *)sf_draft_guest_ptr(0x80141A04u))
#endif
#endif

/* Call boundaries: authored names for movie.c statics without MAP symbols. */
#ifdef SF_PS1_MATCHING
extern sint32 MovieGetStreamFrame(uint32 **frame, sint32 *size);
extern sint32 MovieSetupDecode(sint32 size, sint32 a, sint32 b, sint32 c, sint32 d, sint32 e, sint32 f, void *g, void *h, void *i, void *j, void *k, void *l);
#else
uint32 sf_draft_call(uint32 target, uint32 argc, const uint32 *args);
static __inline uint32 sf_movie_b7_call8(uint32 target, uint32 argc, uint32 a, uint32 b, uint32 c, uint32 d, uint32 e, uint32 f, uint32 g, uint32 h)
{
    uint32 words[8];
    words[0] = a;
    words[1] = b;
    words[2] = c;
    words[3] = d;
    words[4] = e;
    words[5] = f;
    words[6] = g;
    words[7] = h;
    return sf_draft_call(target, argc, words);
}
#ifndef MovieGetStreamFrame
#define MovieGetStreamFrame(frame, size) ((sint32)sf_movie_b7_call8(0x8013DBD0u, 2u, (uint32)(uintptr_t)(frame), (uint32)(uintptr_t)(size), 0u, 0u, 0u, 0u, 0u, 0u))
#endif
#ifndef MovieSetupDecode
static __inline sint32 sf_movie_setup_decode_host(uint32 size, uint32 a, uint32 b, uint32 c, uint32 d, uint32 e, uint32 f, uint32 g, uint32 h, uint32 i, uint32 j, uint32 k, uint32 l)
{
    uint32 words[13];
    words[0] = size; words[1] = a; words[2] = b; words[3] = c; words[4] = d; words[5] = e; words[6] = f;
    words[7] = g; words[8] = h; words[9] = i; words[10] = j; words[11] = k; words[12] = l;
    return (sint32)sf_draft_call(0x8013D8E8u, 13u, words);
}
#define MovieSetupDecode(size, a, b, c, d, e, f, g, h, i, j, k, l) sf_movie_setup_decode_host((uint32)(size), (uint32)(a), (uint32)(b), (uint32)(c), (uint32)(d), (uint32)(e), (uint32)(f), (uint32)(uintptr_t)(g), (uint32)(uintptr_t)(h), (uint32)(uintptr_t)(i), (uint32)(uintptr_t)(j), (uint32)(uintptr_t)(k), (uint32)(uintptr_t)(l))
#endif
#endif

/* Authored name: MOVIE output buffer index. */
#ifdef SF_PS1_MATCHING
extern sint32 sf_movie_out_index;
#else
#ifndef sf_movie_out_index
#define sf_movie_out_index (*(volatile sint32 *)sf_draft_guest_ptr(0x80141A1Cu))
#endif
#endif

#ifndef SF_PROTOTYPE_19981111
SF_API sint32 MovieSetStreamBufferNumSectors(sint32 sectors);
SF_API uint32 Movie_DecDCTBufSize(uint32 payload);
SF_API uint32 UserFuncComplete(void);
SF_API uint32 funcEvSpError(void);
SF_API uint32 funcEvSpErrorx(void);
SF_API sint32 sf_MovieSetStreamBufferNumSectors(sint32 sectors);
SF_API uint32 sf_Movie_DecDCTBufSize(uint32 payload);
SF_API uint32 sf_UserFuncComplete(void);
SF_API uint32 sf_funcEvSpError(void);
SF_API uint32 sf_funcEvSpErrorx(void);
SF_API uint32 funcEvSpIOE(void);
SF_API uint32 funcEvSpTimeout(void);
SF_API uint32 funcEvSpNewcard(void);
SF_API uint32 funcEvSpIOEx(void);
SF_API uint32 funcEvSpTimeoutx(void);
SF_API uint32 funcEvSpNewcardx(void);
SF_API uint32 sf_funcEvSpIOE(void);
SF_API uint32 sf_funcEvSpTimeout(void);
SF_API uint32 sf_funcEvSpNewcard(void);
SF_API uint32 sf_funcEvSpIOEx(void);
SF_API uint32 sf_funcEvSpTimeoutx(void);
SF_API uint32 sf_funcEvSpNewcardx(void);
SF_API uint32 MovieSetLoopFlag(uint8 flag);
SF_API uint32 MovieSetDoubleDecodeBuffers(uint8 enable);
SF_API uint32 MovieUnpause(void);
SF_API uint32 MovieGetDecodeWord(void);
SF_API uint32 _chk_card_event(void);
SF_API uint32 _chk_card_event_x(void);
SF_API uint32 sf_MovieSetLoopFlag(uint8 flag);
SF_API uint32 sf_MovieSetDoubleDecodeBuffers(uint8 enable);
SF_API uint32 sf_MovieUnpause(void);
SF_API uint32 sf_MovieGetDecodeWord(void);
SF_API uint32 sf__chk_card_event(void);
SF_API uint32 sf__chk_card_event_x(void);
SF_API void DecDCTout(uint32 *buffer, sint32 size);
SF_API void sf_DecDCTout(uint32 *buffer, sint32 size);
SF_API void _card_close(void);
SF_API void sf__card_close(void);
SF_API void MemCardEnd(void);
SF_API void sf_MemCardEnd(void);
SF_API sint32 DecDCTinCallback(void *func);
SF_API sint32 sf_DecDCTinCallback(void *func);
SF_API sint32 DecDCToutCallback(void *func);
SF_API sint32 sf_DecDCToutCallback(void *func);
SF_API sint32 DecDCTinSync(sint32 mode);
SF_API sint32 sf_DecDCTinSync(sint32 mode);
SF_API sint32 DecDCToutSync(sint32 mode);
SF_API sint32 sf_DecDCToutSync(sint32 mode);
SF_API void _card_open(sint32 value);
SF_API void sf__card_open(sint32 value);
SF_API void StartCARD(void);
SF_API void sf_StartCARD(void);
SF_API void StopCARD(void);
SF_API void sf_StopCARD(void);
SF_API uint32 MoviePause(void);
SF_API uint32 sf_MoviePause(void);
SF_API uint32 MovieClose(void);
SF_API uint32 sf_MovieClose(void);
SF_API uint32 MovieRestartStream(void);
SF_API uint32 sf_MovieRestartStream(void);
SF_API sint32 MovieStreamStart(sint32 file);
SF_API sint32 sf_MovieStreamStart(sint32 file);
SF_API uint32 MovieRewind(void);
SF_API uint32 sf_MovieRewind(void);
SF_API sint32 MovieDecodeFrame(uint32 *frame, uint32 *out);
SF_API sint32 sf_MovieDecodeFrame(uint32 *frame, uint32 *out);
SF_API sint32 MovieStartDecode(uint32 *rle, sint32 size, sint32 mode, sint32 *index, uint32 **buffers);
SF_API sint32 sf_MovieStartDecode(uint32 *rle, sint32 size, sint32 mode, sint32 *index, uint32 **buffers);
SF_API void MemCardStop(void);
SF_API void sf_MemCardStop(void);
SF_API uint32 MemCardCallback(uint32 callback);
SF_API uint32 sf_MemCardCallback(uint32 callback);
SF_API sint32 MovieReadFrame(void);
SF_API sint32 sf_MovieReadFrame(void);
SF_API sint32 MovieStartFrame(void);
SF_API sint32 sf_MovieStartFrame(void);
#endif
#endif
