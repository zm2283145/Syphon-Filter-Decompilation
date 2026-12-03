#ifndef SF_OVERLAY_MOVIE_H
#define SF_OVERLAY_MOVIE_H
#include "sf/recovered.h"
#include "sf/upstream_reuse_context.h"

/* Minimum native-observed ordinary RAM word views, not original declarations. */
#if defined(SF_VERSION_NTSC_J) || defined(SF_VERSION_PAL_E) || defined(SF_VERSION_PAL_F) || defined(SF_VERSION_PAL_G) || defined(SF_VERSION_PAL_I) || defined(SF_VERSION_PAL_S)
/* Regional MOVIE.OVL data relocation (load address plus code/data growth),
   observed from the regional instruction references. */
#if defined(SF_VERSION_NTSC_J)
#define SF_MOVIE_DATA_DELTA 0x1718u
#define SF_MOVIE_USER_DELTA 0x1738u
#define SF_MOVIE_EVENT_DELTA 0x1768u
#elif defined(SF_VERSION_PAL_E)
#define SF_MOVIE_DATA_DELTA 0xB88u
#elif defined(SF_VERSION_PAL_F)
#define SF_MOVIE_DATA_DELTA 0x6E0u
#elif defined(SF_VERSION_PAL_G)
#define SF_MOVIE_DATA_DELTA 0x7C8u
#elif defined(SF_VERSION_PAL_I)
#define SF_MOVIE_DATA_DELTA 0xCA8u
#else
#define SF_MOVIE_DATA_DELTA 0xD00u
#endif
#ifndef SF_MOVIE_USER_DELTA
#define SF_MOVIE_USER_DELTA SF_MOVIE_DATA_DELTA
#define SF_MOVIE_EVENT_DELTA SF_MOVIE_DATA_DELTA
#endif
#define SF_MOVIE_STREAM_SECTOR_WORD_ADDRESS (0x80141A14u + SF_MOVIE_DATA_DELTA)
#define SF_MOVIE_USER_INDEX_WORD_ADDRESS (0x801429ECu + SF_MOVIE_USER_DELTA)
#define SF_MOVIE_EVENT_ERROR_WORD_ADDRESS (0x80142B08u + SF_MOVIE_EVENT_DELTA)
#define SF_MOVIE_EVENT_ERROR_X_WORD_ADDRESS (0x80142B18u + SF_MOVIE_EVENT_DELTA)
#define SF_MOVIE_EVENT_IOE_WORD_ADDRESS (0x80142B04u + SF_MOVIE_EVENT_DELTA)
#define SF_MOVIE_EVENT_TIMEOUT_WORD_ADDRESS (0x80142B0Cu + SF_MOVIE_EVENT_DELTA)
#define SF_MOVIE_EVENT_NEWCARD_WORD_ADDRESS (0x80142B10u + SF_MOVIE_EVENT_DELTA)
#define SF_MOVIE_EVENT_IOEX_WORD_ADDRESS (0x80142B14u + SF_MOVIE_EVENT_DELTA)
#define SF_MOVIE_EVENT_TIMEOUTX_WORD_ADDRESS (0x80142B1Cu + SF_MOVIE_EVENT_DELTA)
#define SF_MOVIE_EVENT_NEWCARDX_WORD_ADDRESS (0x80142B20u + SF_MOVIE_EVENT_DELTA)
#define SF_MOVIE_LOOP_FLAG_BYTE_ADDRESS (0x80141A2Du + SF_MOVIE_DATA_DELTA)
#define SF_MOVIE_DECODE_POINTER_WORD_ADDRESS (0x80141B80u + SF_MOVIE_DATA_DELTA)
#else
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
#endif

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
#endif
#endif
