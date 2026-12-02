#ifndef SF_OVERLAY_MOVIE_H
#define SF_OVERLAY_MOVIE_H
#include "sf/recovered.h"
#include "sf/upstream_reuse_context.h"

/* Minimum native-observed ordinary RAM word views, not original declarations. */
#define SF_MOVIE_STREAM_SECTOR_WORD_ADDRESS 0x80141A14u
#define SF_MOVIE_USER_INDEX_WORD_ADDRESS 0x801429ECu
#define SF_MOVIE_EVENT_ERROR_WORD_ADDRESS 0x80142B08u
#define SF_MOVIE_EVENT_ERROR_X_WORD_ADDRESS 0x80142B18u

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
#endif
#endif
