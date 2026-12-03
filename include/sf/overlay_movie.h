#ifndef SF_OVERLAY_MOVIE_H
#define SF_OVERLAY_MOVIE_H
#include "sf/recovered.h"
#include "sf/upstream_reuse_context.h"

/* Minimum native-observed ordinary RAM word views, not original declarations. */
#define SF_MOVIE_STREAM_SECTOR_WORD_ADDRESS 0x80141A14u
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
extern void EGSFileStreamPause(sint32 pause);
extern void StUnSetRing(void);
extern void EGSFileClose(void *file);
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
#define DMACallback(dma, func) ((sint32)sf_movie_call3(0x800E41E4u, 2u, (uint32)(dma), (uint32)(uintptr_t)(func), 0u))
#define StopCARD2() ((void)sf_movie_call3(0x80141780u, 0u, 0u, 0u, 0u))
#define StartCARD2() ((void)sf_movie_call3(0x80141770u, 0u, 0u, 0u, 0u))
#define InitCARD(value) ((void)sf_movie_call3(0x80141690u, 1u, (uint32)(value), 0u, 0u))
#define _bu_init() ((void)sf_movie_call3(0x80102444u, 0u, 0u, 0u, 0u))
#define _ExitCard() ((void)sf_movie_call3(0x80141960u, 0u, 0u, 0u, 0u))
#define EnterCriticalSection() ((void)sf_movie_call3(0x800E3F34u, 0u, 0u, 0u, 0u))
#define ExitCriticalSection() ((void)sf_movie_call3(0x800E3F44u, 0u, 0u, 0u, 0u))
#define ChangeClearPAD(value) ((void)sf_movie_call3(0x800E4164u, 1u, (uint32)(value), 0u, 0u))
#define StSetMask(mask, start, end) ((void)sf_movie_call3(0x800F0B14u, 3u, (uint32)(mask), (uint32)(start), (uint32)(end)))
#define EGSFileStreamPause(pause) ((void)sf_movie_call3(0x800DF6ECu, 1u, (uint32)(pause), 0u, 0u))
#define StUnSetRing() ((void)sf_movie_call3(0x800F0764u, 0u, 0u, 0u, 0u))
#define EGSFileClose(file) ((void)sf_movie_call3(0x800DF3B0u, 1u, (uint32)(uintptr_t)(file), 0u, 0u))
#define MovieMdecOut(buffer, size) ((void)sf_movie_call3(0x8013EE10u, 2u, (uint32)(uintptr_t)(buffer), (uint32)(size), 0u))
#define MovieMdecInSync() ((sint32)sf_movie_call3(0x8013EE9Cu, 0u, 0u, 0u, 0u))
#define DecDCTReset(mode) ((void)sf_movie_call3(0x8013E9D0u, 1u, (uint32)(mode), 0u, 0u))
#define MovieMdecOutSync() ((sint32)sf_movie_call3(0x8013EF30u, 0u, 0u, 0u, 0u))
#define EGSFileStreamPlay(file, mode, offset) ((sint32)sf_movie_call3(0x800DF600u, 3u, (uint32)(file), (uint32)(mode), (uint32)(offset)))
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
#endif
#endif
