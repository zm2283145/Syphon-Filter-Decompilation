/* Production-only family alias; raw guest address remains numeric. */
#include "game_draft.h"
void sf_EGSMemFree(sint32 word);
void sf_hog_close_free_guest(uint32 word){sf_EGSMemFree((sint32)word);}
