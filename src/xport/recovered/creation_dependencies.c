/* Production texture-facing alias; canonical archive lookup stays real. */
#include "game_draft.h"
#ifndef SF_TEXTURE_HOG_CONTRACT_TEST
sint32 sf_texture_hog_get_block_by_name_guest(sint32 archive,sint32 name,uint32 output)
{
    return sf_EGSHogGetBlockByName(archive,name,output);
}
#endif
