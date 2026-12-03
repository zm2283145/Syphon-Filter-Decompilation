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
#endif
#endif
